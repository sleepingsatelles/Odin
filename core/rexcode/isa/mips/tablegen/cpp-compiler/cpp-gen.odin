package cpp_gen

// Stage C: turn the rexcode MIPS tables into the C++ table the Odin compiler's inline assembler
// uses, `src/asm_tables_mips.cpp`.
//
//   odin run tablegen              # Stage A: ENCODING_TABLE -> generated/
//   odin run tablegen/generated    # Stage B: typed Odin literals -> tables/*.bin
//   odin run tablegen/cpp-compiler # Stage C: this file -> src/asm_tables_mips.cpp
//
// Unlike the riscv and arm64 generators this one emits typed C++ literals rather than a raw byte
// image. The target is `psx_mips32le`, so the table is filtered to FEATURES_PS1 -- 94 forms, small
// enough that a readable table is worth more than a compact one, and small enough to check by eye
// against the console's manual.
//
// Clobbers are derived here rather than read from rexcode. riscv hand-authors a Clobber beside every
// form; MIPS has no such column, and adding one across all 1030 forms to serve 94 would be a poor
// trade. MIPS is regular enough that the operand-encoding slots plus a short list of exceptions
// determine the answer, and DEST_IS_SLOT1 / NO_DEST below carry the exceptions explicitly.

import "core:fmt"
import "core:os"
import "core:reflect"
import "core:strings"
import mips "core:rexcode/isa/mips"

ISA_NAME :: "mips"

// -----------------------------------------------------------------------------
// Clobber classification
// -----------------------------------------------------------------------------

// Instructions whose first operand is a source, not a destination, and whose destination (if any)
// is the second slot: the coprocessor writes. `mtc0 rt, cp0reg` moves GPR -> coprocessor.
DEST_IS_SLOT1 :: []mips.Mnemonic{.MTC0, .MTC2, .CTC2}

// Instructions with no register destination at all: the first slot is read.
NO_DEST :: []mips.Mnemonic{
	.MULT, .MULTU, .DIV, .DIVU,          // write HI:LO, not a GPR
	.MTHI, .MTLO,                        // write HI/LO
	.BEQ, .BNE, .BLEZ, .BGTZ,            // branches read their comparands
	.BLTZ, .BGEZ, .BLTZAL, .BGEZAL,
	.J, .JAL, .JR,                       // jumps
	.SB, .SH, .SW, .SWL, .SWR, .SWC2,    // stores read the value
	.SYSCALL, .BREAK,
	.NOP, .TLBP, .TLBR, .TLBWI, .TLBWR,
}

// Writes the link register implicitly.
WRITES_RA :: []mips.Mnemonic{.JAL, .JALR, .BLTZAL, .BGEZAL}

// Transfers control.
CONTROL :: []mips.Mnemonic{
	.BEQ, .BNE, .BLEZ, .BGTZ, .BLTZ, .BGEZ, .BLTZAL, .BGEZAL,
	.J, .JAL, .JR, .JALR,
}

TRAPS :: []mips.Mnemonic{.SYSCALL, .BREAK}

LOADS  :: []mips.Mnemonic{.LB, .LH, .LW, .LBU, .LHU, .LWL, .LWR, .LWC2}
STORES :: []mips.Mnemonic{.SB, .SH, .SW, .SWL, .SWR, .SWC2}

// COP0 state access: privileged, and invisible to the register dataflow the checker models.
COP0_OPS :: []mips.Mnemonic{.MFC0, .MTC0, .TLBP, .TLBR, .TLBWI, .TLBWR}

is_register_operand :: proc(t: mips.Operand_Type) -> bool {
	#partial switch t {
	case .GPR, .CP0_REG, .CP2_REG, .CP2_CTRL:
		return true
	}
	return false
}

has :: proc(set: []mips.Mnemonic, m: mips.Mnemonic) -> bool {
	for x in set { if x == m { return true } }
	return false
}

// A GTE op reads and writes the COP2 register file, which no GPR-level model can see. They carry a
// COP2 side effect so nothing treats them as dead or reorderable.
is_gte_op :: proc(m: mips.Mnemonic, f: ^mips.Encoding) -> bool {
	return f.feature == .GTE_PS1 && !has(LOADS, m) && !has(STORES, m) &&
	       m != .MFC2 && m != .MTC2 && m != .CFC2 && m != .CTC2
}

Clobber_Info :: struct {
	written:      u8,  // OperandSet bitmask
	read:         u8,
	implicit_wr:  u8,  // ClobberRegs
	implicit_rd:  u8,
	writes_mem:   bool,
	reads_mem:    bool,
	side_effects: u8,
}

CLOBBER_REG_RA :: u8(1 << 0)
CLOBBER_REG_HI :: u8(1 << 1)
CLOBBER_REG_LO :: u8(1 << 2)

SE_CONTROL :: u8(1 << 0)
SE_TRAP    :: u8(1 << 1)
SE_COP0    :: u8(1 << 2)
SE_COP2    :: u8(1 << 3)

derive_clobber :: proc(m: mips.Mnemonic, f: ^mips.Encoding) -> Clobber_Info {
	c: Clobber_Info

	// Which explicit slots exist at all.
	nslots := 0
	for t in f.ops {
		if t == .NONE { break }
		nslots += 1
	}

	dest_slot := -1
	switch {
	case has(NO_DEST, m):      dest_slot = -1
	case has(DEST_IS_SLOT1, m): dest_slot = 1
	case nslots > 0:            dest_slot = 0
	}

	// Only slots that name a register take part: an immediate, a label or a cofun field is neither
	// read from nor written to as far as the register dataflow is concerned.
	for i in 0..<nslots {
		if !is_register_operand(f.ops[i]) { continue }
		bit := u8(1) << u8(i)
		if i == dest_slot {
			c.written |= bit
		} else {
			c.read |= bit
		}
	}

	// A memory operand's base register is always read, including in the store forms where the
	// other slot holds the value being written out.
	for t, i in f.ops {
		if t == .MEM {
			c.read |= u8(1) << u8(i)
		}
	}

	if f.flags.writes_hilo {
		c.implicit_wr |= CLOBBER_REG_HI | CLOBBER_REG_LO
	}
	if m == .MFHI || m == .MTHI { c.implicit_rd |= CLOBBER_REG_HI }
	if m == .MFLO || m == .MTLO { c.implicit_rd |= CLOBBER_REG_LO }
	if m == .MTHI { c.implicit_wr |= CLOBBER_REG_HI; c.implicit_rd &= ~CLOBBER_REG_HI }
	if m == .MTLO { c.implicit_wr |= CLOBBER_REG_LO; c.implicit_rd &= ~CLOBBER_REG_LO }

	if has(WRITES_RA, m) { c.implicit_wr |= CLOBBER_REG_RA }
	if has(CONTROL, m)   { c.side_effects |= SE_CONTROL }
	if has(TRAPS, m)     { c.side_effects |= SE_TRAP }
	if has(COP0_OPS, m)  { c.side_effects |= SE_COP0 }
	if is_gte_op(m, f) || m == .COP2 { c.side_effects |= SE_COP2 }

	if has(LOADS, m)  { c.reads_mem = true }
	if has(STORES, m) { c.writes_mem = true }

	return c
}

// -----------------------------------------------------------------------------
// Registers
// -----------------------------------------------------------------------------

Reg :: struct {
	name:  string,
	class: string, // C++ REG_CLASS_* name
	code:  u16,
}

GPR_NAMES :: []string{
	"zero", "at", "v0", "v1", "a0", "a1", "a2", "a3",
	"t0", "t1", "t2", "t3", "t4", "t5", "t6", "t7",
	"s0", "s1", "s2", "s3", "s4", "s5", "s6", "s7",
	"t8", "t9", "k0", "k1", "gp", "sp", "fp", "ra",
}

// COP0 registers the console actually implements. The R3000A has no TLB, but the registers the BIOS
// and exception handlers touch (SR/CAUSE/EPC/PRID) are here under their architectural numbers.
CP0_NAMES :: []struct{name: string, num: u16}{
	{"index", 0}, {"random", 1}, {"entrylo", 2}, {"context", 4},
	{"badvaddr", 8}, {"entryhi", 10}, {"sr", 12}, {"cause", 13},
	{"epc", 14}, {"prid", 15},
}

// GTE data registers (COP2 data), by their canonical names.
CP2D_NAMES :: []string{
	"vxy0", "vz0", "vxy1", "vz1", "vxy2", "vz2", "rgbc", "otz",
	"ir0", "ir1", "ir2", "ir3", "sxy0", "sxy1", "sxy2", "sxyp",
	"sz0", "sz1", "sz2", "sz3", "rgb0", "rgb1", "rgb2", "res1",
	"mac0", "mac1", "mac2", "mac3", "irgb", "orgb", "lzcs", "lzcr",
}

// GTE control registers (COP2 control).
CP2C_NAMES :: []string{
	"r11r12", "r13r21", "r22r23", "r31r32", "r33", "trx", "try", "trz",
	"l11l12", "l13l21", "l22l23", "l31l32", "l33", "rbk", "gbk", "bbk",
	"lr1lr2", "lr3lg1", "lg2lg3", "lb1lb2", "lb3", "rfc", "gfc", "bfc",
	"ofx", "ofy", "h", "dqa", "dqb", "zsf3", "zsf4", "flag",
}

build_registers :: proc() -> [dynamic]Reg {
	regs: [dynamic]Reg
	for n, i in GPR_NAMES {
		append(&regs, Reg{n, "REG_CLASS_GPR", u16(i)})
	}
	// HI and LO fill no operand slot -- mult/div write them implicitly and mfhi/mflo read them --
	// but they are nameable, so `#clobber %hi` around a multiply has to resolve.
	append(&regs, Reg{"hi", "REG_CLASS_SPECIAL", 0})
	append(&regs, Reg{"lo", "REG_CLASS_SPECIAL", 1})
	for c in CP0_NAMES {
		append(&regs, Reg{c.name, "REG_CLASS_CP0", c.num})
	}
	for n, i in CP2D_NAMES {
		append(&regs, Reg{n, "REG_CLASS_CP2D", u16(i)})
	}
	for n, i in CP2C_NAMES {
		append(&regs, Reg{n, "REG_CLASS_CP2C", u16(i)})
	}
	return regs
}

reg_enum_name :: proc(r: Reg, allocator := context.temp_allocator) -> string {
	prefix := ""
	switch r.class {
	case "REG_CLASS_GPR":  prefix = "REG_"
	case "REG_CLASS_CP0":  prefix = "REG_C0_"
	case "REG_CLASS_CP2D": prefix = "REG_C2D_"
	case "REG_CLASS_CP2C": prefix = "REG_C2C_"
	case "REG_CLASS_SPECIAL": prefix = "REG_SP_"
	}
	return fmt.aprintf("%s%s", prefix, strings.to_upper(r.name, allocator), allocator = allocator)
}

// -----------------------------------------------------------------------------
// Pseudo-instructions
// -----------------------------------------------------------------------------
//
// One-to-one aliases only: each expands to exactly one real instruction with its operand slots
// filled from the user's arguments, a hardwired zero, or a literal. `la` and a full-range `li` need
// a two-instruction lui/ori expansion, which this table cannot express and which the checker's
// macro path does not implement for MIPS -- `li` here is the addiu form and therefore carries the
// signed 16-bit range of that instruction. A wider constant is rejected by the immediate range
// check rather than silently truncated.

Pseudo :: struct {
	name:   string,
	target: mips.Mnemonic,
	src:    [4]string, // AliasSrc_* suffix
	lit:    i16,
	nargs:  u8,
}

PSEUDOS :: []Pseudo{
	{"move",  .ADDU,   {"ARG0", "ARG1", "ZERO", "NONE"}, 0, 2},
	{"li",    .ADDIU,  {"ARG0", "ZERO", "ARG1", "NONE"}, 0, 2},
	{"neg",   .SUB,    {"ARG0", "ZERO", "ARG1", "NONE"}, 0, 2},
	{"negu",  .SUBU,   {"ARG0", "ZERO", "ARG1", "NONE"}, 0, 2},
	{"not",   .NOR,    {"ARG0", "ARG1", "ZERO", "NONE"}, 0, 2},
	{"b",     .BEQ,    {"ZERO", "ZERO", "ARG0", "NONE"}, 0, 1},
	{"bal",   .BGEZAL, {"ZERO", "ARG0", "NONE", "NONE"}, 0, 1},
	{"beqz",  .BEQ,    {"ARG0", "ZERO", "ARG1", "NONE"}, 0, 2},
	{"bnez",  .BNE,    {"ARG0", "ZERO", "ARG1", "NONE"}, 0, 2},
}

// -----------------------------------------------------------------------------
// Operand type / encoding mapping
// -----------------------------------------------------------------------------

// Only the operand types and encodings FEATURES_PS1 actually uses reach the C++ side; emitting the
// full MIPS set would leave dead switch arms the compiler cannot reach.
op_type_cpp :: proc(t: mips.Operand_Type) -> string {
	#partial switch t {
	case .NONE:     return "OP_NONE"
	case .GPR:      return "OP_GPR"
	case .CP0_REG:  return "OP_CP0_REG"
	case .CP2_REG:  return "OP_CP2_REG"
	case .CP2_CTRL: return "OP_CP2_CTRL"
	case .IMM5:     return "OP_IMM5"
	case .IMM16S:   return "OP_IMM16S"
	case .IMM16U:   return "OP_IMM16U"
	case .IMM20:    return "OP_IMM20"
	case .IMM25:    return "OP_IMM25"
	case .IMM26:    return "OP_IMM26"
	case .SEL:      return "OP_SEL"
	case .REL16:    return "OP_REL16"
	case .REL_J26:  return "OP_REL_J26"
	case .MEM:      return "OP_MEM"
	}
	fmt.eprintfln("cpp-gen: unmapped operand type %v", t)
	os.exit(1)
}

op_enc_cpp :: proc(e: mips.Operand_Encoding) -> string {
	#partial switch e {
	case .NONE:        return "ENC_NONE"
	case .RS:          return "ENC_RS"
	case .RT:          return "ENC_RT"
	case .RD:          return "ENC_RD"
	case .SHAMT:       return "ENC_SHAMT"
	case .IMM_16:      return "ENC_IMM_16"
	case .IMM_5:       return "ENC_IMM_5"
	case .IMM_20:      return "ENC_IMM_20"
	case .IMM_26:      return "ENC_IMM_26"
	case .COFUN_25:    return "ENC_COFUN_25"
	case .OFFSET_BASE: return "ENC_OFFSET_BASE"
	case .BRANCH_16:   return "ENC_BRANCH_16"
	case .SEL:         return "ENC_SEL"
	}
	fmt.eprintfln("cpp-gen: unmapped operand encoding %v", e)
	os.exit(1)
}

feature_cpp :: proc(f: mips.Feature) -> string {
	#partial switch f {
	case .MIPS_I:  return "ENC_MIPS_I"
	case .COP0:    return "ENC_COP0"
	case .GTE_PS1: return "ENC_GTE_PS1"
	}
	fmt.eprintfln("cpp-gen: unmapped feature %v", f)
	os.exit(1)
}

// -----------------------------------------------------------------------------

Form :: struct {
	m:   mips.Mnemonic,
	enc: mips.Encoding,
}

main :: proc() {
	// Collect the PS1 subset, preserving mnemonic order.
	forms:     [dynamic]Form
	mnemonics: [dynamic]mips.Mnemonic
	for m in mips.Mnemonic {
		r := mips.ENCODE_RUNS[u16(m)]
		found := false
		for &f in mips.ENCODE_FORMS[r.start:][:r.count] {
			if f.feature not_in mips.FEATURES_PS1 { continue }
			if f.flags.only_64 { continue }  // DMFC0/DMTC0: 64-bit, not on a 32-bit core
			append(&forms, Form{m, f})
			found = true
		}
		if found { append(&mnemonics, m) }
	}

	regs := build_registers()

	sb := strings.builder_make()
	w  := &sb

	emit_header(w)
	fmt.sbprintln(w, "struct Asm_mips {")
	emit_mnemonic_enum(w, mnemonics[:])
	emit_prefix(w)
	emit_register_enum(w, regs[:])
	emit_operand_enums(w)
	emit_encoding_struct(w)
	emit_clobber_types(w)
	emit_pseudo(w)
	emit_tables_decl(w, forms[:], regs[:])
	emit_init(w)
	emit_accessors(w)
	fmt.sbprintln(w, "};")
	fmt.sbprintln(w, "")
	fmt.sbprintln(w, "gb_global Asm_mips g_asm_mips;")
	fmt.sbprintln(w, "")
	emit_static_data(w, forms[:], regs[:], mnemonics[:])

	path := fmt.tprintf("%s/src/asm_tables_%s.cpp", ODIN_ROOT, ISA_NAME)
	if err := os.write_entire_file(path, transmute([]u8)strings.to_string(sb)); err != nil {
		fmt.eprintfln("cpp-gen: failed to write %s: %v", path, err)
		os.exit(1)
	}
	fmt.printfln("mips cpp-gen: %d mnemonics, %d forms, %d registers -> %s",
		len(mnemonics), len(forms), len(regs), path)
}

emit_header :: proc(w: ^strings.Builder) {
	fmt.sbprint(w, `// =============================================================================
// GENERATED FILE - DO NOT EDIT
// =============================================================================
//
// The MIPS table for the compiler's inline assembler, produced from core:rexcode
//   odin run tablegen              # Stage A: ENCODING_TABLE -> generated/
//   odin run tablegen/generated    # Stage B: typed Odin literals -> tables/*.bin
//   odin run tablegen/cpp-compiler # Stage C: this file
//
// Scoped to FEATURES_PS1 -- MIPS I, COP0, and the GTE -- because psx_mips32le is the only
// mips target the compiler has. Anything from MIPS II upward (ll/sc, teq, the branch-likely
// forms) is deliberately absent: the CW33300 in the console takes a Reserved Instruction
// exception on those, so refusing them at compile time is the correct behaviour.

`)
}

emit_mnemonic_enum :: proc(w: ^strings.Builder, ms: []mips.Mnemonic) {
	fmt.sbprintln(w, "\tenum Mnemonic : u16 {")
	fmt.sbprint(w, "\t\tM_INVALID, ")
	n := 1
	for m in ms {
		fmt.sbprintf(w, "M_%s, ", reflect.enum_string(m))
		n += 1
		if n % 12 == 0 { fmt.sbprint(w, "\n\t\t") }
	}
	fmt.sbprintln(w, "\n")
	fmt.sbprintln(w, "\t\tMNEMONIC_COUNT")
	fmt.sbprintln(w, "\t};")
	fmt.sbprintln(w, "\tstatic String const mnemonic_strings[MNEMONIC_COUNT];")
	fmt.sbprintln(w, "")
}

emit_prefix :: proc(w: ^strings.Builder) {
	fmt.sbprint(w, `	// MIPS has no instruction prefixes; the machinery is required by the shared checker.
	enum Prefix : u8 {
		PREFIX_INVALID,
		PREFIX_COUNT
	};
	enum PrefixKind : u8 { PrefixKind_None };
	static String const prefix_strings[PREFIX_COUNT];

`)
}

emit_register_enum :: proc(w: ^strings.Builder, regs: []Reg) {
	fmt.sbprint(w, `	static const u16 REG_CLASS_NONE = 0x0000;
	static const u16 REG_CLASS_GPR  = 0x0100; // $0..$31
	static const u16 REG_CLASS_CP0  = 0x0200; // system control coprocessor
	static const u16 REG_CLASS_CP2D = 0x0300; // GTE data registers
	static const u16 REG_CLASS_CP2C    = 0x0400; // GTE control registers
	static const u16 REG_CLASS_SPECIAL = 0x0500; // HI/LO, the multiply/divide result pair

`)
	fmt.sbprintln(w, "\tenum Register : u16 {")
	fmt.sbprint(w, "\t\tREG_INVALID, ")
	n := 1
	for r in regs {
		fmt.sbprintf(w, "%s, ", reg_enum_name(r))
		n += 1
		if n % 8 == 0 { fmt.sbprint(w, "\n\t\t") }
	}
	fmt.sbprintln(w, "\n")
	fmt.sbprintln(w, "\t\tREG_COUNT")
	fmt.sbprintln(w, "\t};")
	fmt.sbprintln(w, "\tstatic u16    const register_codes  [REG_COUNT];")
	fmt.sbprintln(w, "\tstatic String const register_strings[REG_COUNT];")
	fmt.sbprintln(w, "")
}

emit_operand_enums :: proc(w: ^strings.Builder) {
	fmt.sbprint(w, `	enum OperandType : u8 {
		OP_NONE,
		OP_GPR,
		OP_CP0_REG,
		OP_CP2_REG,
		OP_CP2_CTRL,
		OP_IMM5,
		OP_IMM16S,
		OP_IMM16U,
		OP_IMM20,
		OP_IMM25,
		OP_IMM26,
		OP_SEL,
		OP_REL16,
		OP_REL_J26,
		OP_MEM,
	};

	enum OperandEncoding : u8 {
		ENC_NONE,
		ENC_RS,
		ENC_RT,
		ENC_RD,
		ENC_SHAMT,
		ENC_IMM_16,
		ENC_IMM_5,
		ENC_IMM_20,
		ENC_IMM_26,
		ENC_COFUN_25,
		ENC_OFFSET_BASE,
		ENC_BRANCH_16,
		ENC_SEL,
	};

	enum Feature : u16 {
		ENC_MIPS_I,
		ENC_COP0,
		ENC_GTE_PS1,
	};

`)
}

emit_encoding_struct :: proc(w: ^strings.Builder) {
	fmt.sbprint(w, `	typedef u8 EncodingFlags; // a C++ bit field's layout is not portable

	#pragma pack(push, 1)
	struct Encoding {
		Mnemonic        mnemonic;
		OperandType     ops[4];
		OperandEncoding enc[4];
		u32             bits;
		u32             mask;
		Feature         feature;
		EncodingFlags   flags;

		bool has_implicit  () const { return ((flags>>7u)&1) != 0; }
		u8   explicit_count() const { return cast(u8)((flags>>4u)&((1u<<3)-1)); }
	};
	#pragma pack(pop)
	GB_STATIC_ASSERT(gb_size_of(Encoding) == 21);

`)
}

emit_clobber_types :: proc(w: ^strings.Builder) {
	fmt.sbprint(w, `	// MIPS has no architectural condition flags: comparisons write a GPR (slt/sltu) or branch
	// directly (beq/bne), so nothing consumes status implicitly and the flag machinery below is
	// inert. It exists because the shared checker calls into it.
	enum ClobberFlags : u8 {
		ClobberFlag_NONE = 0,
	};

	char const *clobber_flag_bit_name(u16 bit) {
		gb_unused(bit);
		return "?";
	}

	u16 flag_from_name(String const &name) {
		gb_unused(name);
		return 0;
	}
	u16 flags_from_name(String const &name) {
		gb_unused(name);
		return 0;
	}
	i32 flag_bit_from_name(String const &name, i32 *width_) {
		gb_unused(name);
		gb_unused(width_);
		return -1;
	}

	// HI and LO are the multiply/divide result pair: architectural registers that no operand slot
	// names, written by mult/div and read by mfhi/mflo.
	enum ClobberRegs : u8 {
		ClobberReg_RA = 1<<0, // $31, the link register
		ClobberReg_HI = 1<<1,
		ClobberReg_LO = 1<<2,
	};

	static u8 const CLOBBER_REGS_NAMED = ClobberReg_RA|ClobberReg_HI|ClobberReg_LO;

	enum SideEffectFlags : u8 {
		SideEffectFlag_CONTROL = 1<<0, // writes pc: branches and jumps
		SideEffectFlag_TRAP    = 1<<1, // syscall / break
		SideEffectFlag_COP0    = 1<<2, // system control coprocessor access
		SideEffectFlag_COP2    = 1<<3, // GTE: reads and writes a register file this model cannot see
	};

	enum OperandSet : u8 {
		OperandSet_OP0 = 1<<0,
		OperandSet_OP1 = 1<<1,
		OperandSet_OP2 = 1<<2,
		OperandSet_OP3 = 1<<3,
	};

	u16 clobber_bit_for_reg_name(String const &pin) {
		static const struct { String name; u16 bit; } table[] = {
			{str_lit("ra"),  ClobberReg_RA},
			{str_lit("hi"),  ClobberReg_HI},
			{str_lit("lo"),  ClobberReg_LO},
		};
		for (auto const &t : table) {
			if (pin == t.name) {
				return t.bit;
			}
		}
		return 0;
	}

	char const *clobber_reg_bit_name(u16 bit) {
		switch (bit) {
		case ClobberReg_RA: return "ra";
		case ClobberReg_HI: return "hi";
		case ClobberReg_LO: return "lo";
		}
		return "?";
	}

	struct Clobber {
		OperandSet      written;
		OperandSet      read;
		ClobberRegs     implicit_wr;
		ClobberRegs     implicit_rd;
		bool            writes_mem;
		bool            reads_mem;
		SideEffectFlags side_effects;

		ClobberFlags flags_rd_call() const { return ClobberFlag_NONE; }
		ClobberFlags flags_wr_call() const { return ClobberFlag_NONE; }

		bool implies_clobber_flags() const {
			return false;
		}
		bool implies_clobber_memory() const {
			return writes_mem || reads_mem;
		}
		bool implies_side_effects() const {
			return side_effects != 0;
		}
		u8 is_call_or_mem() const {
			return (cast(u16)side_effects & SideEffectFlag_CONTROL) != 0;
		}
		bool has_control() const {
			return (cast(u16)side_effects & SideEffectFlag_CONTROL) != 0;
		}
		bool has_halt() const {
			return (cast(u16)side_effects & SideEffectFlag_TRAP) != 0;
		}
		bool is_conditional(struct Encoding const &valid_form) const {
			gb_unused(valid_form);
			return has_control();
		}
		bool is_nondeterministic() const {
			return false;
		}
		bool has_implicit_mem() const {
			return false;
		}
		bool is_status_snapshot() const {
			// No architectural flags exist to snapshot, so the read-before-write check over them
			// is vacuous, exactly as on RISC-V.
			return true;
		}
	};

	void clobber_implicit_regs(StringSet *clobber_registers_set, u16 implicit_regs) {
		u8 regs = cast(u8)implicit_regs;
		for (u8 bit = 1; bit != 0; bit <<= 1) {
			if ((regs & bit) == 0) {
				continue;
			}
			char const *rname = clobber_reg_bit_name(bit);
			string_set_update(clobber_registers_set, make_string_c(rname));
		}
	}

`)
}

emit_pseudo :: proc(w: ^strings.Builder) {
	fmt.sbprint(w, `	enum AliasSrc : u8 {
		AliasSrc_NONE, // slot unused
		AliasSrc_ARG0, // user's 1st operand
		AliasSrc_ARG1, // user's 2nd operand
		AliasSrc_ARG2, // user's 3rd operand
		AliasSrc_ZERO, // hardwired zero ($0)
		AliasSrc_LINK, // link register ($31)
		AliasSrc_LIT,  // the lit field below
	};

	struct PseudoAlias {
		Mnemonic target;
		AliasSrc src[4];
		i16      lit;
		u8       nargs;

		bool is_nondeterministic() const { return false; }
	};

`)
	fmt.sbprintln(w, "\tenum PseudoMnemonic : u16 {")
	fmt.sbprint(w, "\t\tPM_INVALID, ")
	for p in PSEUDOS {
		fmt.sbprintf(w, "PM_%s, ", strings.to_upper(p.name, context.temp_allocator))
	}
	fmt.sbprintln(w, "\n")
	fmt.sbprintln(w, "\t\tPSEUDO_MNEMONIC_COUNT")
	fmt.sbprintln(w, "\t};")
	fmt.sbprint(w, `	static String      const pseudo_mnemonic_strings[PSEUDO_MNEMONIC_COUNT];
	static PseudoAlias const pseudo_aliases          [PSEUDO_MNEMONIC_COUNT];

	PseudoMnemonic pseudo_mnemonic_lookup(String const &name) {
		PseudoMnemonic *found = string_map_get(&pseudo_mnemonic_map, name);
		return found ? *found : PM_INVALID;
	}
	PseudoAlias pseudo_alias(u16 pm) {
		return pseudo_aliases[pm];
	}

	// A wide-constant li, and la, need a two-instruction lui/ori expansion, which this table
	// cannot express; nothing here is a multi-instruction macro.
	enum PseudoMacroMnemonic : u8 {
		PseudoMacroMnemonic_INVALID,
		PseudoMacroMnemonic_COUNT
	};
	PseudoMacroMnemonic pseudo_macro_mnemonic_lookup(String const &name) {
		gb_unused(name);
		return PseudoMacroMnemonic_INVALID;
	}

`)
}

emit_tables_decl :: proc(w: ^strings.Builder, forms: []Form, regs: []Reg) {
	fmt.sbprint(w, `	// ENCODE_RUNS[mnemonic] -> the contiguous run of forms belonging to it.
	struct EncodeRun {
		u32 start;
		u32 count;
	};

`)
	fmt.sbprintfln(w, "\tstatic EncodeRun const encode_runs  [MNEMONIC_COUNT];")
	fmt.sbprintfln(w, "\tstatic Encoding  const encode_forms_data [%d];", len(forms))
	fmt.sbprintfln(w, "\tstatic Clobber   const clobber_forms_data[%d];", len(forms))
	fmt.sbprintln(w, "")
	fmt.sbprint(w, `	StringMap<Mnemonic>       mnemonic_map;
	StringMap<Register>       register_map;
	StringMap<PseudoMnemonic> pseudo_mnemonic_map;

	u16 XLEN;

`)
}

emit_init :: proc(w: ^strings.Builder) {
	fmt.sbprint(w, `	bool init(i64 word_size) {
		XLEN = cast(u16)word_size;

		string_map_init(&mnemonic_map, MNEMONIC_COUNT*2);
		for (u16 m = M_INVALID+1; m < MNEMONIC_COUNT; m++) {
			string_map_set(&mnemonic_map, mnemonic_strings[m], cast(Mnemonic)m);
		}

		string_map_init(&pseudo_mnemonic_map, PSEUDO_MNEMONIC_COUNT*2);
		for (u16 m = PM_INVALID+1; m < PSEUDO_MNEMONIC_COUNT; m++) {
			string_map_set(&pseudo_mnemonic_map, pseudo_mnemonic_strings[m], cast(PseudoMnemonic)m);
		}

		string_map_init(&register_map, REG_COUNT*2);
		for (u16 r = REG_INVALID+1; r < REG_COUNT; r++) {
			string_map_set(&register_map, register_strings[r], cast(Register)r);
		}
		return true;
	}

`)
}

emit_accessors :: proc(w: ^strings.Builder) {
	fmt.sbprint(w, `	Mnemonic mnemonic_lookup(String const &name) {
		Mnemonic *found = string_map_get(&mnemonic_map, name);
		return found ? *found : M_INVALID;
	}

	// No mnemonic carries a suffix the assembler has to strip (RISC-V's .aq/.rl have no analogue).
	Mnemonic mnemonic_lookup_ordered(String const &name, u8 *suffixes_) {
		gb_unused(name);
		gb_unused(suffixes_);
		return M_INVALID;
	}

	Prefix prefix_lookup(String const &name) {
		gb_unused(name);
		return PREFIX_INVALID;
	}

	Register register_lookup(String const &name) {
		Register *found = string_map_get(&register_map, name);
		return found ? *found : REG_INVALID;
	}

	Slice<Encoding> encoding_forms(/*Mnemonic*/ u16 m) const {
		EncodeRun r = encode_runs[m];
		return Slice<Encoding>{cast(Encoding *)encode_forms_data+r.start, r.count};
	}
	Slice<Clobber> clobber_forms(/*Mnemonic*/ u16 m) const {
		EncodeRun r = encode_runs[m];
		return Slice<Clobber>{cast(Clobber *)clobber_forms_data+r.start, r.count};
	}

	u16 reg_class(/*Register*/ u16 r) const {
		return 0xFF00 & r;
	}
	u16 reg_size(Register r) const {
		gb_unused(r);
		// Every register the assembler can name on this target is 32 bits: the GPRs, and the GTE
		// data and control registers, which are read and written a word at a time through
		// mfc2/mtc2 whatever the field widths inside them are.
		return XLEN;
	}
	bool reg_is_segment(/*Register*/ u16 r) {
		gb_unused(r);
		return false;
	}
	bool integer_reg_width_is_exact() const {
		return false;
	}
	bool float_reg_width_is_exact() const {
		return false;
	}
	// disp(base) is the only memory form MIPS has.
	bool supports_memory_index_not_just_disp() const {
		return false;
	}

	AsmOperandKind kind_from_operand_type(OperandType type) const {
		switch (type) {
		case OP_NONE:
			return AsmOperand_Invalid;

		case OP_GPR:
		case OP_CP0_REG:
		case OP_CP2_REG:
		case OP_CP2_CTRL:
			return AsmOperand_Register;

		case OP_IMM5:
		case OP_IMM16S:
		case OP_IMM16U:
		case OP_IMM20:
		case OP_IMM25:
		case OP_IMM26:
		case OP_SEL:
			return AsmOperand_Immediate;

		case OP_REL16:
		case OP_REL_J26:
			return AsmOperand_Label;

		case OP_MEM:
			return AsmOperand_Memory;
		}
		return AsmOperand_Invalid;
	}

	AsmRegClass reg_class_from_operand_type(OperandType type) const {
		switch (type) {
		case OP_GPR:
			return AsmRegClass_Integer;
		// The coprocessor files are not general-purpose and no allocator may pick from them; they
		// are named directly and constrained by operand_type_named_reg_class below.
		case OP_CP0_REG:
		case OP_CP2_REG:
		case OP_CP2_CTRL:
			return AsmRegClass_Unknown;
		default:
			return AsmRegClass_Unknown;
		}
	}

	bool operand_type_is_implicit(OperandType t) const {
		gb_unused(t);
		return false;
	}

	AsmRegClass operand_type_reg_class(OperandType t) const {
		return reg_class_from_operand_type(t);
	}

	// A coprocessor slot can only be filled by a register from that one file.
	u16 operand_type_named_reg_class(OperandType t) const {
		switch (t) {
		case OP_CP0_REG:  return REG_CLASS_CP0;
		case OP_CP2_REG:  return REG_CLASS_CP2D;
		case OP_CP2_CTRL: return REG_CLASS_CP2C;
		default:          return REG_CLASS_NONE;
		}
	}

	String named_reg_class_string(u16 reg_class) const {
		switch (reg_class) {
		case REG_CLASS_CP0:  return str_lit("cop0");
		case REG_CLASS_CP2D: return str_lit("GTE data");
		case REG_CLASS_CP2C: return str_lit("GTE control");
		case REG_CLASS_SPECIAL: return str_lit("hi/lo");
		}
		return str_lit("hardware");
	}

	u16 operand_type_bit_width(OperandType t) const {
		switch (t) {
		case OP_NONE:
			return 0;

		case OP_GPR:
		case OP_CP0_REG:
		case OP_CP2_REG:
		case OP_CP2_CTRL:
			return XLEN;

		// The access width of a load or store comes from the opcode, not the operand.
		case OP_MEM:
			return 0;

		case OP_IMM5:   return 5;
		case OP_SEL:    return 3;
		case OP_IMM16S:
		case OP_IMM16U: return 16;
		case OP_IMM20:  return 20;
		case OP_IMM25:  return 25;
		case OP_IMM26:  return 26;

		case OP_REL16:   return 16;
		case OP_REL_J26: return 26;
		}
		return 0;
	}

	bool target_has_feature(u64 enabled_features, u32 f) const {
		gb_unused(enabled_features);
		gb_unused(f);
		return true;
	}
	char const *feature_name(u32 f) const {
		switch (f) {
		case ENC_MIPS_I:  return "mips1";
		case ENC_COP0:    return "cop0";
		case ENC_GTE_PS1: return "gte";
		}
		return "";
	}
	// No form on this target is gated. psx_mips32le is one fixed console part: MIPS I, COP0 and
	// the GTE are all always present, so there is no feature for the user to enable and nothing
	// here should ask them to.
	String feature_name_from_form(Encoding const &form) const {
		gb_unused(form);
		return {};
	}

	u16 operand_type_transfer_bytes(OperandType t) const {
		gb_unused(t);
		return 0;
	}
	bool operand_type_is_lane(OperandType t) const {
		gb_unused(t);
		return false;
	}

	int form_explicit_slot(Encoding const &form, int explicit_index) const {
		int seen = 0;
		for (int j = 0; j < gb_count_of(form.ops); j++) {
			auto t = form.ops[j];
			if (!t) {
				break;
			}
			if (operand_type_is_implicit(t)) {
				continue;
			}
			if (seen == explicit_index) {
				return j;
			}
			seen += 1;
		}
		return -1;
	}

	u16 form_transfer_bytes(Encoding const &form) const {
		u16 widest = 0;
		for (int j = 0; j < gb_count_of(form.ops); j++) {
			auto t = form.ops[j];
			if (!t) {
				break;
			}
			AsmOperandKind k = kind_from_operand_type(t);
			if (k == AsmOperand_Register) {
				u16 w = operand_type_bit_width(t);
				if (w > widest) {
					widest = w;
				}
			}
		}
		return cast(u16)(widest / 8);
	}

	bool prefix_kind_okay(u8 prefix, Encoding const &form, bool *requires_memory_dest_) const {
		gb_unused(prefix);
		gb_unused(form);
		gb_unused(requires_memory_dest_);
		return false;
	}

	AsmOperandConstraint operand_value_constraint(u16 m, int op) const {
		switch (m) {
		case M_SLL: case M_SRL: case M_SRA:
			// The shift amount is a 5-bit field; a wider value is a silent truncation otherwise.
			if (op == 2) return {AsmOperandConstraint_ShiftCount, /*XLEN*/-1};
			break;
		case M_DIV: case M_DIVU:
			// MIPS I leaves division by zero UNPREDICTABLE rather than trapping, so a literal
			// zero divisor is always a mistake.
			if (op == 1) return {AsmOperandConstraint_NonZeroDivisor, -1};
			break;
		}
		return {AsmOperandConstraint_None, -1};
	}

	// LLVM's MIPS assembler will not accept the COP2 control moves or any GTE operation: ctc2 and
	// cfc2 sit behind a CPU feature it has no way to enable, and the GTE mnemonics are not in its
	// table at all. Those are assembled here instead and emitted as a .word, which means every
	// operand has to be known at compile time -- a named coprocessor register, an immediate, or a
	// GPR the template pinned. The data moves (mfc2/mtc2/lwc2/swc2) LLVM does assemble, so they
	// take the normal path and keep their register allocation.
	bool needs_manual_encoding(u16 m) const {
		auto forms = encoding_forms(m);
		if (forms.count == 0) {
			return false;
		}
		if (forms[0].feature != ENC_GTE_PS1) {
			return false;
		}
		switch (m) {
		case M_MFC2: case M_MTC2: case M_LWC2: case M_SWC2:
			return false;
		}
		return true;
	}

	// Where an operand's bits land in the instruction word.
	u32 encode_operand_field(OperandEncoding enc, u32 value) const {
		switch (enc) {
		case ENC_RS:          return (value & 0x1F) << 21;
		case ENC_RT:          return (value & 0x1F) << 16;
		case ENC_RD:          return (value & 0x1F) << 11;
		case ENC_SHAMT:
		case ENC_IMM_5:       return (value & 0x1F) << 6;
		case ENC_SEL:         return  value & 0x7;
		case ENC_IMM_16:      return  value & 0xFFFF;
		case ENC_IMM_20:      return (value & 0xFFFFF) << 6;
		case ENC_COFUN_25:    return  value & 0x1FFFFFF;
		case ENC_IMM_26:      return  value & 0x3FFFFFF;
		}
		return 0;
	}

	// The hardware number of a register, stripped of its class tag.
	u16 register_number(Register r) const {
		return register_codes[r] & 0x00FF;
	}

	// xor rd, rs, rs and friends: the destination is zero whatever the source held.
	bool is_self_zeroing_idiom(u16 m) const {
		switch (m) {
		case M_XOR:
		case M_SUB:
		case M_SUBU:
		case M_SLT:
		case M_SLTU:
			return true;
		}
		return false;
	}
`)
}

// -----------------------------------------------------------------------------
// Static data
// -----------------------------------------------------------------------------

emit_static_data :: proc(w: ^strings.Builder, forms: []Form, regs: []Reg, ms: []mips.Mnemonic) {
	// mnemonic strings
	fmt.sbprintln(w, "String const Asm_mips::mnemonic_strings[Asm_mips::MNEMONIC_COUNT] = {")
	fmt.sbprint(w, "\tstr_lit(\"\"), ")
	n := 1
	for m in ms {
		fmt.sbprintf(w, "str_lit(%q), ", strings.to_lower(reflect.enum_string(m), context.temp_allocator))
		n += 1
		if n % 10 == 0 { fmt.sbprint(w, "\n\t") }
	}
	fmt.sbprintln(w, "\n};")
	fmt.sbprintln(w, "")

	fmt.sbprintln(w, "String const Asm_mips::prefix_strings[Asm_mips::PREFIX_COUNT]{};")
	fmt.sbprintln(w, "")

	// register codes + strings
	fmt.sbprintln(w, "u16 const Asm_mips::register_codes[Asm_mips::REG_COUNT] = {")
	fmt.sbprint(w, "\t0, ")
	n = 1
	for r in regs {
		fmt.sbprintf(w, "Asm_mips::%s|%d, ", r.class, r.code)
		n += 1
		if n % 6 == 0 { fmt.sbprint(w, "\n\t") }
	}
	fmt.sbprintln(w, "\n};")
	fmt.sbprintln(w, "")

	fmt.sbprintln(w, "String const Asm_mips::register_strings[Asm_mips::REG_COUNT] = {")
	fmt.sbprint(w, "\tstr_lit(\"\"), ")
	n = 1
	for r in regs {
		fmt.sbprintf(w, "str_lit(%q), ", r.name)
		n += 1
		if n % 8 == 0 { fmt.sbprint(w, "\n\t") }
	}
	fmt.sbprintln(w, "\n};")
	fmt.sbprintln(w, "")

	// encode runs
	runs := make(map[mips.Mnemonic][2]int)
	defer delete(runs)
	for f, i in forms {
		if r, ok := runs[f.m]; ok {
			runs[f.m] = [2]int{r[0], r[1] + 1}
		} else {
			runs[f.m] = [2]int{i, 1}
		}
	}
	fmt.sbprintln(w, "Asm_mips::EncodeRun const Asm_mips::encode_runs[Asm_mips::MNEMONIC_COUNT] = {")
	fmt.sbprintln(w, "\t{0, 0}, // M_INVALID")
	for m in ms {
		r := runs[m]
		fmt.sbprintfln(w, "\t{{%d, %d}}, // M_%s", r[0], r[1], reflect.enum_string(m))
	}
	fmt.sbprintln(w, "};")
	fmt.sbprintln(w, "")

	// encode forms
	fmt.sbprintfln(w, "Asm_mips::Encoding const Asm_mips::encode_forms_data[%d] = {{", len(forms))
	for f in forms {
		e := f.enc
		explicit_count := u8(0)
		for t in e.ops {
			if t == .NONE { break }
			explicit_count += 1
		}
		flags := (explicit_count & 0x7) << 4
		fmt.sbprintfln(w,
			"\t{{Asm_mips::M_%s, {{Asm_mips::%s, Asm_mips::%s, Asm_mips::%s, Asm_mips::%s}}, {{Asm_mips::%s, Asm_mips::%s, Asm_mips::%s, Asm_mips::%s}}, 0x%08X, 0x%08X, Asm_mips::%s, 0x%02X}},",
			reflect.enum_string(f.m),
			op_type_cpp(e.ops[0]), op_type_cpp(e.ops[1]), op_type_cpp(e.ops[2]), op_type_cpp(e.ops[3]),
			op_enc_cpp(e.enc[0]), op_enc_cpp(e.enc[1]), op_enc_cpp(e.enc[2]), op_enc_cpp(e.enc[3]),
			e.bits, e.mask, feature_cpp(e.feature), flags)
	}
	fmt.sbprintln(w, "};")
	fmt.sbprintln(w, "")

	// clobber forms
	fmt.sbprintfln(w, "Asm_mips::Clobber const Asm_mips::clobber_forms_data[%d] = {{", len(forms))
	for f in forms {
		enc := f.enc
		c := derive_clobber(f.m, &enc)
		fmt.sbprintfln(w,
			"\t{{cast(Asm_mips::OperandSet)0x%X, cast(Asm_mips::OperandSet)0x%X, cast(Asm_mips::ClobberRegs)0x%X, cast(Asm_mips::ClobberRegs)0x%X, %s, %s, cast(Asm_mips::SideEffectFlags)0x%X}}, // %s",
			c.written, c.read, c.implicit_wr, c.implicit_rd,
			c.writes_mem ? "true " : "false", c.reads_mem ? "true " : "false",
			c.side_effects, strings.to_lower(reflect.enum_string(f.m), context.temp_allocator))
	}
	fmt.sbprintln(w, "};")
	fmt.sbprintln(w, "")

	// pseudo mnemonics
	fmt.sbprintln(w, "String const Asm_mips::pseudo_mnemonic_strings[Asm_mips::PSEUDO_MNEMONIC_COUNT] = {")
	fmt.sbprint(w, "\tstr_lit(\"\"), ")
	for p in PSEUDOS {
		fmt.sbprintf(w, "str_lit(%q), ", p.name)
	}
	fmt.sbprintln(w, "\n};")
	fmt.sbprintln(w, "")

	fmt.sbprintln(w, "Asm_mips::PseudoAlias const Asm_mips::pseudo_aliases[Asm_mips::PSEUDO_MNEMONIC_COUNT] = {")
	fmt.sbprintln(w, "\t{}, // PM_INVALID")
	for p in PSEUDOS {
		fmt.sbprintfln(w, "\t{{Asm_mips::M_%s, {{Asm_mips::AliasSrc_%s, Asm_mips::AliasSrc_%s, Asm_mips::AliasSrc_%s, Asm_mips::AliasSrc_%s}}, %d, %d}}, // %s",
			reflect.enum_string(p.target),
			p.src[0], p.src[1], p.src[2], p.src[3], p.lit, p.nargs, p.name)
	}
	fmt.sbprintln(w, "};")
}
