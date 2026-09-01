// =============================================================================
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

struct Asm_mips {
	enum Mnemonic : u16 {
		M_INVALID, M_ADD, M_ADDU, M_SUB, M_SUBU, M_MULT, M_MULTU, M_DIV, M_DIVU, M_MFHI, M_MFLO, M_MTHI, 
		M_MTLO, M_AND, M_OR, M_XOR, M_NOR, M_SLT, M_SLTU, M_SLL, M_SRL, M_SRA, M_SLLV, M_SRLV, 
		M_SRAV, M_ADDI, M_ADDIU, M_SLTI, M_SLTIU, M_ANDI, M_ORI, M_XORI, M_LUI, M_BEQ, M_BNE, M_BLEZ, 
		M_BGTZ, M_BLTZ, M_BGEZ, M_BLTZAL, M_BGEZAL, M_J, M_JAL, M_JR, M_JALR, M_LB, M_LH, M_LW, 
		M_LBU, M_LHU, M_LWL, M_LWR, M_SB, M_SH, M_SW, M_SWL, M_SWR, M_SYSCALL, M_BREAK, M_NOP, 
		M_MFC0, M_MTC0, M_TLBP, M_TLBR, M_TLBWI, M_TLBWR, M_COP2, M_MFC2, M_MTC2, M_CFC2, M_CTC2, M_LWC2, 
		M_SWC2, M_RTPS, M_RTPT, M_DPCS, M_DPCT, M_INTPL, M_MVMVA, M_NCDS, M_NCDT, M_NCCS, M_NCCT, M_NCS, 
		M_NCT, M_CDP, M_CC, M_NCLIP, M_AVSZ3, M_AVSZ4, M_OP, M_GPF, M_GPL, M_SQR, M_DCPL, 

		MNEMONIC_COUNT
	};
	static String const mnemonic_strings[MNEMONIC_COUNT];

	// MIPS has no instruction prefixes; the machinery is required by the shared checker.
	enum Prefix : u8 {
		PREFIX_INVALID,
		PREFIX_COUNT
	};
	enum PrefixKind : u8 { PrefixKind_None };
	static String const prefix_strings[PREFIX_COUNT];

	static const u16 REG_CLASS_NONE = 0x0000;
	static const u16 REG_CLASS_GPR  = 0x0100; // $0..$31
	static const u16 REG_CLASS_CP0  = 0x0200; // system control coprocessor
	static const u16 REG_CLASS_CP2D = 0x0300; // GTE data registers
	static const u16 REG_CLASS_CP2C    = 0x0400; // GTE control registers
	static const u16 REG_CLASS_SPECIAL = 0x0500; // HI/LO, the multiply/divide result pair

	enum Register : u16 {
		REG_INVALID, REG_ZERO, REG_AT, REG_V0, REG_V1, REG_A0, REG_A1, REG_A2, 
		REG_A3, REG_T0, REG_T1, REG_T2, REG_T3, REG_T4, REG_T5, REG_T6, 
		REG_T7, REG_S0, REG_S1, REG_S2, REG_S3, REG_S4, REG_S5, REG_S6, 
		REG_S7, REG_T8, REG_T9, REG_K0, REG_K1, REG_GP, REG_SP, REG_FP, 
		REG_RA, REG_SP_HI, REG_SP_LO, REG_C0_INDEX, REG_C0_RANDOM, REG_C0_ENTRYLO, REG_C0_CONTEXT, REG_C0_BADVADDR, 
		REG_C0_ENTRYHI, REG_C0_SR, REG_C0_CAUSE, REG_C0_EPC, REG_C0_PRID, REG_C2D_VXY0, REG_C2D_VZ0, REG_C2D_VXY1, 
		REG_C2D_VZ1, REG_C2D_VXY2, REG_C2D_VZ2, REG_C2D_RGBC, REG_C2D_OTZ, REG_C2D_IR0, REG_C2D_IR1, REG_C2D_IR2, 
		REG_C2D_IR3, REG_C2D_SXY0, REG_C2D_SXY1, REG_C2D_SXY2, REG_C2D_SXYP, REG_C2D_SZ0, REG_C2D_SZ1, REG_C2D_SZ2, 
		REG_C2D_SZ3, REG_C2D_RGB0, REG_C2D_RGB1, REG_C2D_RGB2, REG_C2D_RES1, REG_C2D_MAC0, REG_C2D_MAC1, REG_C2D_MAC2, 
		REG_C2D_MAC3, REG_C2D_IRGB, REG_C2D_ORGB, REG_C2D_LZCS, REG_C2D_LZCR, REG_C2C_R11R12, REG_C2C_R13R21, REG_C2C_R22R23, 
		REG_C2C_R31R32, REG_C2C_R33, REG_C2C_TRX, REG_C2C_TRY, REG_C2C_TRZ, REG_C2C_L11L12, REG_C2C_L13L21, REG_C2C_L22L23, 
		REG_C2C_L31L32, REG_C2C_L33, REG_C2C_RBK, REG_C2C_GBK, REG_C2C_BBK, REG_C2C_LR1LR2, REG_C2C_LR3LG1, REG_C2C_LG2LG3, 
		REG_C2C_LB1LB2, REG_C2C_LB3, REG_C2C_RFC, REG_C2C_GFC, REG_C2C_BFC, REG_C2C_OFX, REG_C2C_OFY, REG_C2C_H, 
		REG_C2C_DQA, REG_C2C_DQB, REG_C2C_ZSF3, REG_C2C_ZSF4, REG_C2C_FLAG, 

		REG_COUNT
	};
	static u16    const register_codes  [REG_COUNT];
	static String const register_strings[REG_COUNT];

	enum OperandType : u8 {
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

	typedef u8 EncodingFlags; // a C++ bit field's layout is not portable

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

	// MIPS has no architectural condition flags: comparisons write a GPR (slt/sltu) or branch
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

	enum AliasSrc : u8 {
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

	enum PseudoMnemonic : u16 {
		PM_INVALID, PM_MOVE, PM_LI, PM_NEG, PM_NEGU, PM_NOT, PM_B, PM_BAL, PM_BEQZ, PM_BNEZ, 

		PSEUDO_MNEMONIC_COUNT
	};
	static String      const pseudo_mnemonic_strings[PSEUDO_MNEMONIC_COUNT];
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

	// ENCODE_RUNS[mnemonic] -> the contiguous run of forms belonging to it.
	struct EncodeRun {
		u32 start;
		u32 count;
	};

	static EncodeRun const encode_runs  [MNEMONIC_COUNT];
	static Encoding  const encode_forms_data [94];
	static Clobber   const clobber_forms_data[94];

	StringMap<Mnemonic>       mnemonic_map;
	StringMap<Register>       register_map;
	StringMap<PseudoMnemonic> pseudo_mnemonic_map;

	u16 XLEN;

	bool init(i64 word_size) {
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

	Mnemonic mnemonic_lookup(String const &name) {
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
};

gb_global Asm_mips g_asm_mips;

String const Asm_mips::mnemonic_strings[Asm_mips::MNEMONIC_COUNT] = {
	str_lit(""), str_lit("add"), str_lit("addu"), str_lit("sub"), str_lit("subu"), str_lit("mult"), str_lit("multu"), str_lit("div"), str_lit("divu"), str_lit("mfhi"), 
	str_lit("mflo"), str_lit("mthi"), str_lit("mtlo"), str_lit("and"), str_lit("or"), str_lit("xor"), str_lit("nor"), str_lit("slt"), str_lit("sltu"), str_lit("sll"), 
	str_lit("srl"), str_lit("sra"), str_lit("sllv"), str_lit("srlv"), str_lit("srav"), str_lit("addi"), str_lit("addiu"), str_lit("slti"), str_lit("sltiu"), str_lit("andi"), 
	str_lit("ori"), str_lit("xori"), str_lit("lui"), str_lit("beq"), str_lit("bne"), str_lit("blez"), str_lit("bgtz"), str_lit("bltz"), str_lit("bgez"), str_lit("bltzal"), 
	str_lit("bgezal"), str_lit("j"), str_lit("jal"), str_lit("jr"), str_lit("jalr"), str_lit("lb"), str_lit("lh"), str_lit("lw"), str_lit("lbu"), str_lit("lhu"), 
	str_lit("lwl"), str_lit("lwr"), str_lit("sb"), str_lit("sh"), str_lit("sw"), str_lit("swl"), str_lit("swr"), str_lit("syscall"), str_lit("break"), str_lit("nop"), 
	str_lit("mfc0"), str_lit("mtc0"), str_lit("tlbp"), str_lit("tlbr"), str_lit("tlbwi"), str_lit("tlbwr"), str_lit("cop2"), str_lit("mfc2"), str_lit("mtc2"), str_lit("cfc2"), 
	str_lit("ctc2"), str_lit("lwc2"), str_lit("swc2"), str_lit("rtps"), str_lit("rtpt"), str_lit("dpcs"), str_lit("dpct"), str_lit("intpl"), str_lit("mvmva"), str_lit("ncds"), 
	str_lit("ncdt"), str_lit("nccs"), str_lit("ncct"), str_lit("ncs"), str_lit("nct"), str_lit("cdp"), str_lit("cc"), str_lit("nclip"), str_lit("avsz3"), str_lit("avsz4"), 
	str_lit("op"), str_lit("gpf"), str_lit("gpl"), str_lit("sqr"), str_lit("dcpl"), 
};

String const Asm_mips::prefix_strings[Asm_mips::PREFIX_COUNT]{};

u16 const Asm_mips::register_codes[Asm_mips::REG_COUNT] = {
	0, Asm_mips::REG_CLASS_GPR|0, Asm_mips::REG_CLASS_GPR|1, Asm_mips::REG_CLASS_GPR|2, Asm_mips::REG_CLASS_GPR|3, Asm_mips::REG_CLASS_GPR|4, 
	Asm_mips::REG_CLASS_GPR|5, Asm_mips::REG_CLASS_GPR|6, Asm_mips::REG_CLASS_GPR|7, Asm_mips::REG_CLASS_GPR|8, Asm_mips::REG_CLASS_GPR|9, Asm_mips::REG_CLASS_GPR|10, 
	Asm_mips::REG_CLASS_GPR|11, Asm_mips::REG_CLASS_GPR|12, Asm_mips::REG_CLASS_GPR|13, Asm_mips::REG_CLASS_GPR|14, Asm_mips::REG_CLASS_GPR|15, Asm_mips::REG_CLASS_GPR|16, 
	Asm_mips::REG_CLASS_GPR|17, Asm_mips::REG_CLASS_GPR|18, Asm_mips::REG_CLASS_GPR|19, Asm_mips::REG_CLASS_GPR|20, Asm_mips::REG_CLASS_GPR|21, Asm_mips::REG_CLASS_GPR|22, 
	Asm_mips::REG_CLASS_GPR|23, Asm_mips::REG_CLASS_GPR|24, Asm_mips::REG_CLASS_GPR|25, Asm_mips::REG_CLASS_GPR|26, Asm_mips::REG_CLASS_GPR|27, Asm_mips::REG_CLASS_GPR|28, 
	Asm_mips::REG_CLASS_GPR|29, Asm_mips::REG_CLASS_GPR|30, Asm_mips::REG_CLASS_GPR|31, Asm_mips::REG_CLASS_SPECIAL|0, Asm_mips::REG_CLASS_SPECIAL|1, Asm_mips::REG_CLASS_CP0|0, 
	Asm_mips::REG_CLASS_CP0|1, Asm_mips::REG_CLASS_CP0|2, Asm_mips::REG_CLASS_CP0|4, Asm_mips::REG_CLASS_CP0|8, Asm_mips::REG_CLASS_CP0|10, Asm_mips::REG_CLASS_CP0|12, 
	Asm_mips::REG_CLASS_CP0|13, Asm_mips::REG_CLASS_CP0|14, Asm_mips::REG_CLASS_CP0|15, Asm_mips::REG_CLASS_CP2D|0, Asm_mips::REG_CLASS_CP2D|1, Asm_mips::REG_CLASS_CP2D|2, 
	Asm_mips::REG_CLASS_CP2D|3, Asm_mips::REG_CLASS_CP2D|4, Asm_mips::REG_CLASS_CP2D|5, Asm_mips::REG_CLASS_CP2D|6, Asm_mips::REG_CLASS_CP2D|7, Asm_mips::REG_CLASS_CP2D|8, 
	Asm_mips::REG_CLASS_CP2D|9, Asm_mips::REG_CLASS_CP2D|10, Asm_mips::REG_CLASS_CP2D|11, Asm_mips::REG_CLASS_CP2D|12, Asm_mips::REG_CLASS_CP2D|13, Asm_mips::REG_CLASS_CP2D|14, 
	Asm_mips::REG_CLASS_CP2D|15, Asm_mips::REG_CLASS_CP2D|16, Asm_mips::REG_CLASS_CP2D|17, Asm_mips::REG_CLASS_CP2D|18, Asm_mips::REG_CLASS_CP2D|19, Asm_mips::REG_CLASS_CP2D|20, 
	Asm_mips::REG_CLASS_CP2D|21, Asm_mips::REG_CLASS_CP2D|22, Asm_mips::REG_CLASS_CP2D|23, Asm_mips::REG_CLASS_CP2D|24, Asm_mips::REG_CLASS_CP2D|25, Asm_mips::REG_CLASS_CP2D|26, 
	Asm_mips::REG_CLASS_CP2D|27, Asm_mips::REG_CLASS_CP2D|28, Asm_mips::REG_CLASS_CP2D|29, Asm_mips::REG_CLASS_CP2D|30, Asm_mips::REG_CLASS_CP2D|31, Asm_mips::REG_CLASS_CP2C|0, 
	Asm_mips::REG_CLASS_CP2C|1, Asm_mips::REG_CLASS_CP2C|2, Asm_mips::REG_CLASS_CP2C|3, Asm_mips::REG_CLASS_CP2C|4, Asm_mips::REG_CLASS_CP2C|5, Asm_mips::REG_CLASS_CP2C|6, 
	Asm_mips::REG_CLASS_CP2C|7, Asm_mips::REG_CLASS_CP2C|8, Asm_mips::REG_CLASS_CP2C|9, Asm_mips::REG_CLASS_CP2C|10, Asm_mips::REG_CLASS_CP2C|11, Asm_mips::REG_CLASS_CP2C|12, 
	Asm_mips::REG_CLASS_CP2C|13, Asm_mips::REG_CLASS_CP2C|14, Asm_mips::REG_CLASS_CP2C|15, Asm_mips::REG_CLASS_CP2C|16, Asm_mips::REG_CLASS_CP2C|17, Asm_mips::REG_CLASS_CP2C|18, 
	Asm_mips::REG_CLASS_CP2C|19, Asm_mips::REG_CLASS_CP2C|20, Asm_mips::REG_CLASS_CP2C|21, Asm_mips::REG_CLASS_CP2C|22, Asm_mips::REG_CLASS_CP2C|23, Asm_mips::REG_CLASS_CP2C|24, 
	Asm_mips::REG_CLASS_CP2C|25, Asm_mips::REG_CLASS_CP2C|26, Asm_mips::REG_CLASS_CP2C|27, Asm_mips::REG_CLASS_CP2C|28, Asm_mips::REG_CLASS_CP2C|29, Asm_mips::REG_CLASS_CP2C|30, 
	Asm_mips::REG_CLASS_CP2C|31, 
};

String const Asm_mips::register_strings[Asm_mips::REG_COUNT] = {
	str_lit(""), str_lit("zero"), str_lit("at"), str_lit("v0"), str_lit("v1"), str_lit("a0"), str_lit("a1"), str_lit("a2"), 
	str_lit("a3"), str_lit("t0"), str_lit("t1"), str_lit("t2"), str_lit("t3"), str_lit("t4"), str_lit("t5"), str_lit("t6"), 
	str_lit("t7"), str_lit("s0"), str_lit("s1"), str_lit("s2"), str_lit("s3"), str_lit("s4"), str_lit("s5"), str_lit("s6"), 
	str_lit("s7"), str_lit("t8"), str_lit("t9"), str_lit("k0"), str_lit("k1"), str_lit("gp"), str_lit("sp"), str_lit("fp"), 
	str_lit("ra"), str_lit("hi"), str_lit("lo"), str_lit("index"), str_lit("random"), str_lit("entrylo"), str_lit("context"), str_lit("badvaddr"), 
	str_lit("entryhi"), str_lit("sr"), str_lit("cause"), str_lit("epc"), str_lit("prid"), str_lit("vxy0"), str_lit("vz0"), str_lit("vxy1"), 
	str_lit("vz1"), str_lit("vxy2"), str_lit("vz2"), str_lit("rgbc"), str_lit("otz"), str_lit("ir0"), str_lit("ir1"), str_lit("ir2"), 
	str_lit("ir3"), str_lit("sxy0"), str_lit("sxy1"), str_lit("sxy2"), str_lit("sxyp"), str_lit("sz0"), str_lit("sz1"), str_lit("sz2"), 
	str_lit("sz3"), str_lit("rgb0"), str_lit("rgb1"), str_lit("rgb2"), str_lit("res1"), str_lit("mac0"), str_lit("mac1"), str_lit("mac2"), 
	str_lit("mac3"), str_lit("irgb"), str_lit("orgb"), str_lit("lzcs"), str_lit("lzcr"), str_lit("r11r12"), str_lit("r13r21"), str_lit("r22r23"), 
	str_lit("r31r32"), str_lit("r33"), str_lit("trx"), str_lit("try"), str_lit("trz"), str_lit("l11l12"), str_lit("l13l21"), str_lit("l22l23"), 
	str_lit("l31l32"), str_lit("l33"), str_lit("rbk"), str_lit("gbk"), str_lit("bbk"), str_lit("lr1lr2"), str_lit("lr3lg1"), str_lit("lg2lg3"), 
	str_lit("lb1lb2"), str_lit("lb3"), str_lit("rfc"), str_lit("gfc"), str_lit("bfc"), str_lit("ofx"), str_lit("ofy"), str_lit("h"), 
	str_lit("dqa"), str_lit("dqb"), str_lit("zsf3"), str_lit("zsf4"), str_lit("flag"), 
};

Asm_mips::EncodeRun const Asm_mips::encode_runs[Asm_mips::MNEMONIC_COUNT] = {
	{0, 0}, // M_INVALID
	{0, 1}, // M_ADD
	{1, 1}, // M_ADDU
	{2, 1}, // M_SUB
	{3, 1}, // M_SUBU
	{4, 1}, // M_MULT
	{5, 1}, // M_MULTU
	{6, 1}, // M_DIV
	{7, 1}, // M_DIVU
	{8, 1}, // M_MFHI
	{9, 1}, // M_MFLO
	{10, 1}, // M_MTHI
	{11, 1}, // M_MTLO
	{12, 1}, // M_AND
	{13, 1}, // M_OR
	{14, 1}, // M_XOR
	{15, 1}, // M_NOR
	{16, 1}, // M_SLT
	{17, 1}, // M_SLTU
	{18, 1}, // M_SLL
	{19, 1}, // M_SRL
	{20, 1}, // M_SRA
	{21, 1}, // M_SLLV
	{22, 1}, // M_SRLV
	{23, 1}, // M_SRAV
	{24, 1}, // M_ADDI
	{25, 1}, // M_ADDIU
	{26, 1}, // M_SLTI
	{27, 1}, // M_SLTIU
	{28, 1}, // M_ANDI
	{29, 1}, // M_ORI
	{30, 1}, // M_XORI
	{31, 1}, // M_LUI
	{32, 1}, // M_BEQ
	{33, 1}, // M_BNE
	{34, 1}, // M_BLEZ
	{35, 1}, // M_BGTZ
	{36, 1}, // M_BLTZ
	{37, 1}, // M_BGEZ
	{38, 1}, // M_BLTZAL
	{39, 1}, // M_BGEZAL
	{40, 1}, // M_J
	{41, 1}, // M_JAL
	{42, 1}, // M_JR
	{43, 1}, // M_JALR
	{44, 1}, // M_LB
	{45, 1}, // M_LH
	{46, 1}, // M_LW
	{47, 1}, // M_LBU
	{48, 1}, // M_LHU
	{49, 1}, // M_LWL
	{50, 1}, // M_LWR
	{51, 1}, // M_SB
	{52, 1}, // M_SH
	{53, 1}, // M_SW
	{54, 1}, // M_SWL
	{55, 1}, // M_SWR
	{56, 1}, // M_SYSCALL
	{57, 1}, // M_BREAK
	{58, 1}, // M_NOP
	{59, 1}, // M_MFC0
	{60, 1}, // M_MTC0
	{61, 1}, // M_TLBP
	{62, 1}, // M_TLBR
	{63, 1}, // M_TLBWI
	{64, 1}, // M_TLBWR
	{65, 1}, // M_COP2
	{66, 1}, // M_MFC2
	{67, 1}, // M_MTC2
	{68, 1}, // M_CFC2
	{69, 1}, // M_CTC2
	{70, 1}, // M_LWC2
	{71, 1}, // M_SWC2
	{72, 1}, // M_RTPS
	{73, 1}, // M_RTPT
	{74, 1}, // M_DPCS
	{75, 1}, // M_DPCT
	{76, 1}, // M_INTPL
	{77, 1}, // M_MVMVA
	{78, 1}, // M_NCDS
	{79, 1}, // M_NCDT
	{80, 1}, // M_NCCS
	{81, 1}, // M_NCCT
	{82, 1}, // M_NCS
	{83, 1}, // M_NCT
	{84, 1}, // M_CDP
	{85, 1}, // M_CC
	{86, 1}, // M_NCLIP
	{87, 1}, // M_AVSZ3
	{88, 1}, // M_AVSZ4
	{89, 1}, // M_OP
	{90, 1}, // M_GPF
	{91, 1}, // M_GPL
	{92, 1}, // M_SQR
	{93, 1}, // M_DCPL
};

Asm_mips::Encoding const Asm_mips::encode_forms_data[94] = {
	{Asm_mips::M_ADD, {Asm_mips::OP_GPR, Asm_mips::OP_GPR, Asm_mips::OP_GPR, Asm_mips::OP_NONE}, {Asm_mips::ENC_RD, Asm_mips::ENC_RS, Asm_mips::ENC_RT, Asm_mips::ENC_NONE}, 0x00000020, 0xFC0007FF, Asm_mips::ENC_MIPS_I, 0x30},
	{Asm_mips::M_ADDU, {Asm_mips::OP_GPR, Asm_mips::OP_GPR, Asm_mips::OP_GPR, Asm_mips::OP_NONE}, {Asm_mips::ENC_RD, Asm_mips::ENC_RS, Asm_mips::ENC_RT, Asm_mips::ENC_NONE}, 0x00000021, 0xFC0007FF, Asm_mips::ENC_MIPS_I, 0x30},
	{Asm_mips::M_SUB, {Asm_mips::OP_GPR, Asm_mips::OP_GPR, Asm_mips::OP_GPR, Asm_mips::OP_NONE}, {Asm_mips::ENC_RD, Asm_mips::ENC_RS, Asm_mips::ENC_RT, Asm_mips::ENC_NONE}, 0x00000022, 0xFC0007FF, Asm_mips::ENC_MIPS_I, 0x30},
	{Asm_mips::M_SUBU, {Asm_mips::OP_GPR, Asm_mips::OP_GPR, Asm_mips::OP_GPR, Asm_mips::OP_NONE}, {Asm_mips::ENC_RD, Asm_mips::ENC_RS, Asm_mips::ENC_RT, Asm_mips::ENC_NONE}, 0x00000023, 0xFC0007FF, Asm_mips::ENC_MIPS_I, 0x30},
	{Asm_mips::M_MULT, {Asm_mips::OP_GPR, Asm_mips::OP_GPR, Asm_mips::OP_NONE, Asm_mips::OP_NONE}, {Asm_mips::ENC_RS, Asm_mips::ENC_RT, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE}, 0x00000018, 0xFC00FFFF, Asm_mips::ENC_MIPS_I, 0x20},
	{Asm_mips::M_MULTU, {Asm_mips::OP_GPR, Asm_mips::OP_GPR, Asm_mips::OP_NONE, Asm_mips::OP_NONE}, {Asm_mips::ENC_RS, Asm_mips::ENC_RT, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE}, 0x00000019, 0xFC00FFFF, Asm_mips::ENC_MIPS_I, 0x20},
	{Asm_mips::M_DIV, {Asm_mips::OP_GPR, Asm_mips::OP_GPR, Asm_mips::OP_NONE, Asm_mips::OP_NONE}, {Asm_mips::ENC_RS, Asm_mips::ENC_RT, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE}, 0x0000001A, 0xFC00FFFF, Asm_mips::ENC_MIPS_I, 0x20},
	{Asm_mips::M_DIVU, {Asm_mips::OP_GPR, Asm_mips::OP_GPR, Asm_mips::OP_NONE, Asm_mips::OP_NONE}, {Asm_mips::ENC_RS, Asm_mips::ENC_RT, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE}, 0x0000001B, 0xFC00FFFF, Asm_mips::ENC_MIPS_I, 0x20},
	{Asm_mips::M_MFHI, {Asm_mips::OP_GPR, Asm_mips::OP_NONE, Asm_mips::OP_NONE, Asm_mips::OP_NONE}, {Asm_mips::ENC_RD, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE}, 0x00000010, 0xFFFF07FF, Asm_mips::ENC_MIPS_I, 0x10},
	{Asm_mips::M_MFLO, {Asm_mips::OP_GPR, Asm_mips::OP_NONE, Asm_mips::OP_NONE, Asm_mips::OP_NONE}, {Asm_mips::ENC_RD, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE}, 0x00000012, 0xFFFF07FF, Asm_mips::ENC_MIPS_I, 0x10},
	{Asm_mips::M_MTHI, {Asm_mips::OP_GPR, Asm_mips::OP_NONE, Asm_mips::OP_NONE, Asm_mips::OP_NONE}, {Asm_mips::ENC_RS, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE}, 0x00000011, 0xFC1FFFFF, Asm_mips::ENC_MIPS_I, 0x10},
	{Asm_mips::M_MTLO, {Asm_mips::OP_GPR, Asm_mips::OP_NONE, Asm_mips::OP_NONE, Asm_mips::OP_NONE}, {Asm_mips::ENC_RS, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE}, 0x00000013, 0xFC1FFFFF, Asm_mips::ENC_MIPS_I, 0x10},
	{Asm_mips::M_AND, {Asm_mips::OP_GPR, Asm_mips::OP_GPR, Asm_mips::OP_GPR, Asm_mips::OP_NONE}, {Asm_mips::ENC_RD, Asm_mips::ENC_RS, Asm_mips::ENC_RT, Asm_mips::ENC_NONE}, 0x00000024, 0xFC0007FF, Asm_mips::ENC_MIPS_I, 0x30},
	{Asm_mips::M_OR, {Asm_mips::OP_GPR, Asm_mips::OP_GPR, Asm_mips::OP_GPR, Asm_mips::OP_NONE}, {Asm_mips::ENC_RD, Asm_mips::ENC_RS, Asm_mips::ENC_RT, Asm_mips::ENC_NONE}, 0x00000025, 0xFC0007FF, Asm_mips::ENC_MIPS_I, 0x30},
	{Asm_mips::M_XOR, {Asm_mips::OP_GPR, Asm_mips::OP_GPR, Asm_mips::OP_GPR, Asm_mips::OP_NONE}, {Asm_mips::ENC_RD, Asm_mips::ENC_RS, Asm_mips::ENC_RT, Asm_mips::ENC_NONE}, 0x00000026, 0xFC0007FF, Asm_mips::ENC_MIPS_I, 0x30},
	{Asm_mips::M_NOR, {Asm_mips::OP_GPR, Asm_mips::OP_GPR, Asm_mips::OP_GPR, Asm_mips::OP_NONE}, {Asm_mips::ENC_RD, Asm_mips::ENC_RS, Asm_mips::ENC_RT, Asm_mips::ENC_NONE}, 0x00000027, 0xFC0007FF, Asm_mips::ENC_MIPS_I, 0x30},
	{Asm_mips::M_SLT, {Asm_mips::OP_GPR, Asm_mips::OP_GPR, Asm_mips::OP_GPR, Asm_mips::OP_NONE}, {Asm_mips::ENC_RD, Asm_mips::ENC_RS, Asm_mips::ENC_RT, Asm_mips::ENC_NONE}, 0x0000002A, 0xFC0007FF, Asm_mips::ENC_MIPS_I, 0x30},
	{Asm_mips::M_SLTU, {Asm_mips::OP_GPR, Asm_mips::OP_GPR, Asm_mips::OP_GPR, Asm_mips::OP_NONE}, {Asm_mips::ENC_RD, Asm_mips::ENC_RS, Asm_mips::ENC_RT, Asm_mips::ENC_NONE}, 0x0000002B, 0xFC0007FF, Asm_mips::ENC_MIPS_I, 0x30},
	{Asm_mips::M_SLL, {Asm_mips::OP_GPR, Asm_mips::OP_GPR, Asm_mips::OP_IMM5, Asm_mips::OP_NONE}, {Asm_mips::ENC_RD, Asm_mips::ENC_RT, Asm_mips::ENC_IMM_5, Asm_mips::ENC_NONE}, 0x00000000, 0xFFE0003F, Asm_mips::ENC_MIPS_I, 0x30},
	{Asm_mips::M_SRL, {Asm_mips::OP_GPR, Asm_mips::OP_GPR, Asm_mips::OP_IMM5, Asm_mips::OP_NONE}, {Asm_mips::ENC_RD, Asm_mips::ENC_RT, Asm_mips::ENC_IMM_5, Asm_mips::ENC_NONE}, 0x00000002, 0xFFE0003F, Asm_mips::ENC_MIPS_I, 0x30},
	{Asm_mips::M_SRA, {Asm_mips::OP_GPR, Asm_mips::OP_GPR, Asm_mips::OP_IMM5, Asm_mips::OP_NONE}, {Asm_mips::ENC_RD, Asm_mips::ENC_RT, Asm_mips::ENC_IMM_5, Asm_mips::ENC_NONE}, 0x00000003, 0xFFE0003F, Asm_mips::ENC_MIPS_I, 0x30},
	{Asm_mips::M_SLLV, {Asm_mips::OP_GPR, Asm_mips::OP_GPR, Asm_mips::OP_GPR, Asm_mips::OP_NONE}, {Asm_mips::ENC_RD, Asm_mips::ENC_RT, Asm_mips::ENC_RS, Asm_mips::ENC_NONE}, 0x00000004, 0xFC0007FF, Asm_mips::ENC_MIPS_I, 0x30},
	{Asm_mips::M_SRLV, {Asm_mips::OP_GPR, Asm_mips::OP_GPR, Asm_mips::OP_GPR, Asm_mips::OP_NONE}, {Asm_mips::ENC_RD, Asm_mips::ENC_RT, Asm_mips::ENC_RS, Asm_mips::ENC_NONE}, 0x00000006, 0xFC0007FF, Asm_mips::ENC_MIPS_I, 0x30},
	{Asm_mips::M_SRAV, {Asm_mips::OP_GPR, Asm_mips::OP_GPR, Asm_mips::OP_GPR, Asm_mips::OP_NONE}, {Asm_mips::ENC_RD, Asm_mips::ENC_RT, Asm_mips::ENC_RS, Asm_mips::ENC_NONE}, 0x00000007, 0xFC0007FF, Asm_mips::ENC_MIPS_I, 0x30},
	{Asm_mips::M_ADDI, {Asm_mips::OP_GPR, Asm_mips::OP_GPR, Asm_mips::OP_IMM16S, Asm_mips::OP_NONE}, {Asm_mips::ENC_RT, Asm_mips::ENC_RS, Asm_mips::ENC_IMM_16, Asm_mips::ENC_NONE}, 0x20000000, 0xFC000000, Asm_mips::ENC_MIPS_I, 0x30},
	{Asm_mips::M_ADDIU, {Asm_mips::OP_GPR, Asm_mips::OP_GPR, Asm_mips::OP_IMM16S, Asm_mips::OP_NONE}, {Asm_mips::ENC_RT, Asm_mips::ENC_RS, Asm_mips::ENC_IMM_16, Asm_mips::ENC_NONE}, 0x24000000, 0xFC000000, Asm_mips::ENC_MIPS_I, 0x30},
	{Asm_mips::M_SLTI, {Asm_mips::OP_GPR, Asm_mips::OP_GPR, Asm_mips::OP_IMM16S, Asm_mips::OP_NONE}, {Asm_mips::ENC_RT, Asm_mips::ENC_RS, Asm_mips::ENC_IMM_16, Asm_mips::ENC_NONE}, 0x28000000, 0xFC000000, Asm_mips::ENC_MIPS_I, 0x30},
	{Asm_mips::M_SLTIU, {Asm_mips::OP_GPR, Asm_mips::OP_GPR, Asm_mips::OP_IMM16S, Asm_mips::OP_NONE}, {Asm_mips::ENC_RT, Asm_mips::ENC_RS, Asm_mips::ENC_IMM_16, Asm_mips::ENC_NONE}, 0x2C000000, 0xFC000000, Asm_mips::ENC_MIPS_I, 0x30},
	{Asm_mips::M_ANDI, {Asm_mips::OP_GPR, Asm_mips::OP_GPR, Asm_mips::OP_IMM16U, Asm_mips::OP_NONE}, {Asm_mips::ENC_RT, Asm_mips::ENC_RS, Asm_mips::ENC_IMM_16, Asm_mips::ENC_NONE}, 0x30000000, 0xFC000000, Asm_mips::ENC_MIPS_I, 0x30},
	{Asm_mips::M_ORI, {Asm_mips::OP_GPR, Asm_mips::OP_GPR, Asm_mips::OP_IMM16U, Asm_mips::OP_NONE}, {Asm_mips::ENC_RT, Asm_mips::ENC_RS, Asm_mips::ENC_IMM_16, Asm_mips::ENC_NONE}, 0x34000000, 0xFC000000, Asm_mips::ENC_MIPS_I, 0x30},
	{Asm_mips::M_XORI, {Asm_mips::OP_GPR, Asm_mips::OP_GPR, Asm_mips::OP_IMM16U, Asm_mips::OP_NONE}, {Asm_mips::ENC_RT, Asm_mips::ENC_RS, Asm_mips::ENC_IMM_16, Asm_mips::ENC_NONE}, 0x38000000, 0xFC000000, Asm_mips::ENC_MIPS_I, 0x30},
	{Asm_mips::M_LUI, {Asm_mips::OP_GPR, Asm_mips::OP_IMM16U, Asm_mips::OP_NONE, Asm_mips::OP_NONE}, {Asm_mips::ENC_RT, Asm_mips::ENC_IMM_16, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE}, 0x3C000000, 0xFFE00000, Asm_mips::ENC_MIPS_I, 0x20},
	{Asm_mips::M_BEQ, {Asm_mips::OP_GPR, Asm_mips::OP_GPR, Asm_mips::OP_REL16, Asm_mips::OP_NONE}, {Asm_mips::ENC_RS, Asm_mips::ENC_RT, Asm_mips::ENC_BRANCH_16, Asm_mips::ENC_NONE}, 0x10000000, 0xFC000000, Asm_mips::ENC_MIPS_I, 0x30},
	{Asm_mips::M_BNE, {Asm_mips::OP_GPR, Asm_mips::OP_GPR, Asm_mips::OP_REL16, Asm_mips::OP_NONE}, {Asm_mips::ENC_RS, Asm_mips::ENC_RT, Asm_mips::ENC_BRANCH_16, Asm_mips::ENC_NONE}, 0x14000000, 0xFC000000, Asm_mips::ENC_MIPS_I, 0x30},
	{Asm_mips::M_BLEZ, {Asm_mips::OP_GPR, Asm_mips::OP_REL16, Asm_mips::OP_NONE, Asm_mips::OP_NONE}, {Asm_mips::ENC_RS, Asm_mips::ENC_BRANCH_16, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE}, 0x18000000, 0xFC1F0000, Asm_mips::ENC_MIPS_I, 0x20},
	{Asm_mips::M_BGTZ, {Asm_mips::OP_GPR, Asm_mips::OP_REL16, Asm_mips::OP_NONE, Asm_mips::OP_NONE}, {Asm_mips::ENC_RS, Asm_mips::ENC_BRANCH_16, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE}, 0x1C000000, 0xFC1F0000, Asm_mips::ENC_MIPS_I, 0x20},
	{Asm_mips::M_BLTZ, {Asm_mips::OP_GPR, Asm_mips::OP_REL16, Asm_mips::OP_NONE, Asm_mips::OP_NONE}, {Asm_mips::ENC_RS, Asm_mips::ENC_BRANCH_16, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE}, 0x04000000, 0xFC1F0000, Asm_mips::ENC_MIPS_I, 0x20},
	{Asm_mips::M_BGEZ, {Asm_mips::OP_GPR, Asm_mips::OP_REL16, Asm_mips::OP_NONE, Asm_mips::OP_NONE}, {Asm_mips::ENC_RS, Asm_mips::ENC_BRANCH_16, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE}, 0x04010000, 0xFC1F0000, Asm_mips::ENC_MIPS_I, 0x20},
	{Asm_mips::M_BLTZAL, {Asm_mips::OP_GPR, Asm_mips::OP_REL16, Asm_mips::OP_NONE, Asm_mips::OP_NONE}, {Asm_mips::ENC_RS, Asm_mips::ENC_BRANCH_16, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE}, 0x04100000, 0xFC1F0000, Asm_mips::ENC_MIPS_I, 0x20},
	{Asm_mips::M_BGEZAL, {Asm_mips::OP_GPR, Asm_mips::OP_REL16, Asm_mips::OP_NONE, Asm_mips::OP_NONE}, {Asm_mips::ENC_RS, Asm_mips::ENC_BRANCH_16, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE}, 0x04110000, 0xFC1F0000, Asm_mips::ENC_MIPS_I, 0x20},
	{Asm_mips::M_J, {Asm_mips::OP_REL_J26, Asm_mips::OP_NONE, Asm_mips::OP_NONE, Asm_mips::OP_NONE}, {Asm_mips::ENC_IMM_26, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE}, 0x08000000, 0xFC000000, Asm_mips::ENC_MIPS_I, 0x10},
	{Asm_mips::M_JAL, {Asm_mips::OP_REL_J26, Asm_mips::OP_NONE, Asm_mips::OP_NONE, Asm_mips::OP_NONE}, {Asm_mips::ENC_IMM_26, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE}, 0x0C000000, 0xFC000000, Asm_mips::ENC_MIPS_I, 0x10},
	{Asm_mips::M_JR, {Asm_mips::OP_GPR, Asm_mips::OP_NONE, Asm_mips::OP_NONE, Asm_mips::OP_NONE}, {Asm_mips::ENC_RS, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE}, 0x00000008, 0xFC1FFFFF, Asm_mips::ENC_MIPS_I, 0x10},
	{Asm_mips::M_JALR, {Asm_mips::OP_GPR, Asm_mips::OP_GPR, Asm_mips::OP_NONE, Asm_mips::OP_NONE}, {Asm_mips::ENC_RD, Asm_mips::ENC_RS, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE}, 0x00000009, 0xFC1F07FF, Asm_mips::ENC_MIPS_I, 0x20},
	{Asm_mips::M_LB, {Asm_mips::OP_GPR, Asm_mips::OP_MEM, Asm_mips::OP_NONE, Asm_mips::OP_NONE}, {Asm_mips::ENC_RT, Asm_mips::ENC_OFFSET_BASE, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE}, 0x80000000, 0xFC000000, Asm_mips::ENC_MIPS_I, 0x20},
	{Asm_mips::M_LH, {Asm_mips::OP_GPR, Asm_mips::OP_MEM, Asm_mips::OP_NONE, Asm_mips::OP_NONE}, {Asm_mips::ENC_RT, Asm_mips::ENC_OFFSET_BASE, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE}, 0x84000000, 0xFC000000, Asm_mips::ENC_MIPS_I, 0x20},
	{Asm_mips::M_LW, {Asm_mips::OP_GPR, Asm_mips::OP_MEM, Asm_mips::OP_NONE, Asm_mips::OP_NONE}, {Asm_mips::ENC_RT, Asm_mips::ENC_OFFSET_BASE, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE}, 0x8C000000, 0xFC000000, Asm_mips::ENC_MIPS_I, 0x20},
	{Asm_mips::M_LBU, {Asm_mips::OP_GPR, Asm_mips::OP_MEM, Asm_mips::OP_NONE, Asm_mips::OP_NONE}, {Asm_mips::ENC_RT, Asm_mips::ENC_OFFSET_BASE, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE}, 0x90000000, 0xFC000000, Asm_mips::ENC_MIPS_I, 0x20},
	{Asm_mips::M_LHU, {Asm_mips::OP_GPR, Asm_mips::OP_MEM, Asm_mips::OP_NONE, Asm_mips::OP_NONE}, {Asm_mips::ENC_RT, Asm_mips::ENC_OFFSET_BASE, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE}, 0x94000000, 0xFC000000, Asm_mips::ENC_MIPS_I, 0x20},
	{Asm_mips::M_LWL, {Asm_mips::OP_GPR, Asm_mips::OP_MEM, Asm_mips::OP_NONE, Asm_mips::OP_NONE}, {Asm_mips::ENC_RT, Asm_mips::ENC_OFFSET_BASE, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE}, 0x88000000, 0xFC000000, Asm_mips::ENC_MIPS_I, 0x20},
	{Asm_mips::M_LWR, {Asm_mips::OP_GPR, Asm_mips::OP_MEM, Asm_mips::OP_NONE, Asm_mips::OP_NONE}, {Asm_mips::ENC_RT, Asm_mips::ENC_OFFSET_BASE, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE}, 0x98000000, 0xFC000000, Asm_mips::ENC_MIPS_I, 0x20},
	{Asm_mips::M_SB, {Asm_mips::OP_GPR, Asm_mips::OP_MEM, Asm_mips::OP_NONE, Asm_mips::OP_NONE}, {Asm_mips::ENC_RT, Asm_mips::ENC_OFFSET_BASE, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE}, 0xA0000000, 0xFC000000, Asm_mips::ENC_MIPS_I, 0x20},
	{Asm_mips::M_SH, {Asm_mips::OP_GPR, Asm_mips::OP_MEM, Asm_mips::OP_NONE, Asm_mips::OP_NONE}, {Asm_mips::ENC_RT, Asm_mips::ENC_OFFSET_BASE, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE}, 0xA4000000, 0xFC000000, Asm_mips::ENC_MIPS_I, 0x20},
	{Asm_mips::M_SW, {Asm_mips::OP_GPR, Asm_mips::OP_MEM, Asm_mips::OP_NONE, Asm_mips::OP_NONE}, {Asm_mips::ENC_RT, Asm_mips::ENC_OFFSET_BASE, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE}, 0xAC000000, 0xFC000000, Asm_mips::ENC_MIPS_I, 0x20},
	{Asm_mips::M_SWL, {Asm_mips::OP_GPR, Asm_mips::OP_MEM, Asm_mips::OP_NONE, Asm_mips::OP_NONE}, {Asm_mips::ENC_RT, Asm_mips::ENC_OFFSET_BASE, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE}, 0xA8000000, 0xFC000000, Asm_mips::ENC_MIPS_I, 0x20},
	{Asm_mips::M_SWR, {Asm_mips::OP_GPR, Asm_mips::OP_MEM, Asm_mips::OP_NONE, Asm_mips::OP_NONE}, {Asm_mips::ENC_RT, Asm_mips::ENC_OFFSET_BASE, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE}, 0xB8000000, 0xFC000000, Asm_mips::ENC_MIPS_I, 0x20},
	{Asm_mips::M_SYSCALL, {Asm_mips::OP_IMM20, Asm_mips::OP_NONE, Asm_mips::OP_NONE, Asm_mips::OP_NONE}, {Asm_mips::ENC_IMM_20, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE}, 0x0000000C, 0xFC00003F, Asm_mips::ENC_MIPS_I, 0x10},
	{Asm_mips::M_BREAK, {Asm_mips::OP_IMM20, Asm_mips::OP_NONE, Asm_mips::OP_NONE, Asm_mips::OP_NONE}, {Asm_mips::ENC_IMM_20, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE}, 0x0000000D, 0xFC00003F, Asm_mips::ENC_MIPS_I, 0x10},
	{Asm_mips::M_NOP, {Asm_mips::OP_NONE, Asm_mips::OP_NONE, Asm_mips::OP_NONE, Asm_mips::OP_NONE}, {Asm_mips::ENC_NONE, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE}, 0x00000000, 0xFFFFFFFF, Asm_mips::ENC_MIPS_I, 0x00},
	{Asm_mips::M_MFC0, {Asm_mips::OP_GPR, Asm_mips::OP_CP0_REG, Asm_mips::OP_SEL, Asm_mips::OP_NONE}, {Asm_mips::ENC_RT, Asm_mips::ENC_RD, Asm_mips::ENC_SEL, Asm_mips::ENC_NONE}, 0x40000000, 0xFFE007F8, Asm_mips::ENC_COP0, 0x30},
	{Asm_mips::M_MTC0, {Asm_mips::OP_GPR, Asm_mips::OP_CP0_REG, Asm_mips::OP_SEL, Asm_mips::OP_NONE}, {Asm_mips::ENC_RT, Asm_mips::ENC_RD, Asm_mips::ENC_SEL, Asm_mips::ENC_NONE}, 0x40800000, 0xFFE007F8, Asm_mips::ENC_COP0, 0x30},
	{Asm_mips::M_TLBP, {Asm_mips::OP_NONE, Asm_mips::OP_NONE, Asm_mips::OP_NONE, Asm_mips::OP_NONE}, {Asm_mips::ENC_NONE, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE}, 0x42000008, 0xFFFFFFFF, Asm_mips::ENC_COP0, 0x00},
	{Asm_mips::M_TLBR, {Asm_mips::OP_NONE, Asm_mips::OP_NONE, Asm_mips::OP_NONE, Asm_mips::OP_NONE}, {Asm_mips::ENC_NONE, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE}, 0x42000001, 0xFFFFFFFF, Asm_mips::ENC_COP0, 0x00},
	{Asm_mips::M_TLBWI, {Asm_mips::OP_NONE, Asm_mips::OP_NONE, Asm_mips::OP_NONE, Asm_mips::OP_NONE}, {Asm_mips::ENC_NONE, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE}, 0x42000002, 0xFFFFFFFF, Asm_mips::ENC_COP0, 0x00},
	{Asm_mips::M_TLBWR, {Asm_mips::OP_NONE, Asm_mips::OP_NONE, Asm_mips::OP_NONE, Asm_mips::OP_NONE}, {Asm_mips::ENC_NONE, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE}, 0x42000006, 0xFFFFFFFF, Asm_mips::ENC_COP0, 0x00},
	{Asm_mips::M_COP2, {Asm_mips::OP_IMM25, Asm_mips::OP_NONE, Asm_mips::OP_NONE, Asm_mips::OP_NONE}, {Asm_mips::ENC_COFUN_25, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE}, 0x4A000000, 0xFE000000, Asm_mips::ENC_GTE_PS1, 0x10},
	{Asm_mips::M_MFC2, {Asm_mips::OP_GPR, Asm_mips::OP_CP2_REG, Asm_mips::OP_NONE, Asm_mips::OP_NONE}, {Asm_mips::ENC_RT, Asm_mips::ENC_RD, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE}, 0x48000000, 0xFFE007FF, Asm_mips::ENC_GTE_PS1, 0x20},
	{Asm_mips::M_MTC2, {Asm_mips::OP_GPR, Asm_mips::OP_CP2_REG, Asm_mips::OP_NONE, Asm_mips::OP_NONE}, {Asm_mips::ENC_RT, Asm_mips::ENC_RD, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE}, 0x48800000, 0xFFE007FF, Asm_mips::ENC_GTE_PS1, 0x20},
	{Asm_mips::M_CFC2, {Asm_mips::OP_GPR, Asm_mips::OP_CP2_CTRL, Asm_mips::OP_NONE, Asm_mips::OP_NONE}, {Asm_mips::ENC_RT, Asm_mips::ENC_RD, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE}, 0x48400000, 0xFFE007FF, Asm_mips::ENC_GTE_PS1, 0x20},
	{Asm_mips::M_CTC2, {Asm_mips::OP_GPR, Asm_mips::OP_CP2_CTRL, Asm_mips::OP_NONE, Asm_mips::OP_NONE}, {Asm_mips::ENC_RT, Asm_mips::ENC_RD, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE}, 0x48C00000, 0xFFE007FF, Asm_mips::ENC_GTE_PS1, 0x20},
	{Asm_mips::M_LWC2, {Asm_mips::OP_CP2_REG, Asm_mips::OP_MEM, Asm_mips::OP_NONE, Asm_mips::OP_NONE}, {Asm_mips::ENC_RT, Asm_mips::ENC_OFFSET_BASE, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE}, 0xC8000000, 0xFC000000, Asm_mips::ENC_GTE_PS1, 0x20},
	{Asm_mips::M_SWC2, {Asm_mips::OP_CP2_REG, Asm_mips::OP_MEM, Asm_mips::OP_NONE, Asm_mips::OP_NONE}, {Asm_mips::ENC_RT, Asm_mips::ENC_OFFSET_BASE, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE}, 0xE8000000, 0xFC000000, Asm_mips::ENC_GTE_PS1, 0x20},
	{Asm_mips::M_RTPS, {Asm_mips::OP_NONE, Asm_mips::OP_NONE, Asm_mips::OP_NONE, Asm_mips::OP_NONE}, {Asm_mips::ENC_NONE, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE}, 0x4A000001, 0xFE00003F, Asm_mips::ENC_GTE_PS1, 0x00},
	{Asm_mips::M_RTPT, {Asm_mips::OP_NONE, Asm_mips::OP_NONE, Asm_mips::OP_NONE, Asm_mips::OP_NONE}, {Asm_mips::ENC_NONE, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE}, 0x4A000030, 0xFE00003F, Asm_mips::ENC_GTE_PS1, 0x00},
	{Asm_mips::M_DPCS, {Asm_mips::OP_NONE, Asm_mips::OP_NONE, Asm_mips::OP_NONE, Asm_mips::OP_NONE}, {Asm_mips::ENC_NONE, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE}, 0x4A000010, 0xFE00003F, Asm_mips::ENC_GTE_PS1, 0x00},
	{Asm_mips::M_DPCT, {Asm_mips::OP_NONE, Asm_mips::OP_NONE, Asm_mips::OP_NONE, Asm_mips::OP_NONE}, {Asm_mips::ENC_NONE, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE}, 0x4A00002A, 0xFE00003F, Asm_mips::ENC_GTE_PS1, 0x00},
	{Asm_mips::M_INTPL, {Asm_mips::OP_NONE, Asm_mips::OP_NONE, Asm_mips::OP_NONE, Asm_mips::OP_NONE}, {Asm_mips::ENC_NONE, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE}, 0x4A000011, 0xFE00003F, Asm_mips::ENC_GTE_PS1, 0x00},
	{Asm_mips::M_MVMVA, {Asm_mips::OP_NONE, Asm_mips::OP_NONE, Asm_mips::OP_NONE, Asm_mips::OP_NONE}, {Asm_mips::ENC_NONE, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE}, 0x4A000012, 0xFE00003F, Asm_mips::ENC_GTE_PS1, 0x00},
	{Asm_mips::M_NCDS, {Asm_mips::OP_NONE, Asm_mips::OP_NONE, Asm_mips::OP_NONE, Asm_mips::OP_NONE}, {Asm_mips::ENC_NONE, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE}, 0x4A000013, 0xFE00003F, Asm_mips::ENC_GTE_PS1, 0x00},
	{Asm_mips::M_NCDT, {Asm_mips::OP_NONE, Asm_mips::OP_NONE, Asm_mips::OP_NONE, Asm_mips::OP_NONE}, {Asm_mips::ENC_NONE, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE}, 0x4A000016, 0xFE00003F, Asm_mips::ENC_GTE_PS1, 0x00},
	{Asm_mips::M_NCCS, {Asm_mips::OP_NONE, Asm_mips::OP_NONE, Asm_mips::OP_NONE, Asm_mips::OP_NONE}, {Asm_mips::ENC_NONE, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE}, 0x4A00001B, 0xFE00003F, Asm_mips::ENC_GTE_PS1, 0x00},
	{Asm_mips::M_NCCT, {Asm_mips::OP_NONE, Asm_mips::OP_NONE, Asm_mips::OP_NONE, Asm_mips::OP_NONE}, {Asm_mips::ENC_NONE, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE}, 0x4A00003F, 0xFE00003F, Asm_mips::ENC_GTE_PS1, 0x00},
	{Asm_mips::M_NCS, {Asm_mips::OP_NONE, Asm_mips::OP_NONE, Asm_mips::OP_NONE, Asm_mips::OP_NONE}, {Asm_mips::ENC_NONE, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE}, 0x4A00001E, 0xFE00003F, Asm_mips::ENC_GTE_PS1, 0x00},
	{Asm_mips::M_NCT, {Asm_mips::OP_NONE, Asm_mips::OP_NONE, Asm_mips::OP_NONE, Asm_mips::OP_NONE}, {Asm_mips::ENC_NONE, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE}, 0x4A000020, 0xFE00003F, Asm_mips::ENC_GTE_PS1, 0x00},
	{Asm_mips::M_CDP, {Asm_mips::OP_NONE, Asm_mips::OP_NONE, Asm_mips::OP_NONE, Asm_mips::OP_NONE}, {Asm_mips::ENC_NONE, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE}, 0x4A000014, 0xFE00003F, Asm_mips::ENC_GTE_PS1, 0x00},
	{Asm_mips::M_CC, {Asm_mips::OP_NONE, Asm_mips::OP_NONE, Asm_mips::OP_NONE, Asm_mips::OP_NONE}, {Asm_mips::ENC_NONE, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE}, 0x4A00001C, 0xFE00003F, Asm_mips::ENC_GTE_PS1, 0x00},
	{Asm_mips::M_NCLIP, {Asm_mips::OP_NONE, Asm_mips::OP_NONE, Asm_mips::OP_NONE, Asm_mips::OP_NONE}, {Asm_mips::ENC_NONE, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE}, 0x4A000006, 0xFE00003F, Asm_mips::ENC_GTE_PS1, 0x00},
	{Asm_mips::M_AVSZ3, {Asm_mips::OP_NONE, Asm_mips::OP_NONE, Asm_mips::OP_NONE, Asm_mips::OP_NONE}, {Asm_mips::ENC_NONE, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE}, 0x4A00002D, 0xFE00003F, Asm_mips::ENC_GTE_PS1, 0x00},
	{Asm_mips::M_AVSZ4, {Asm_mips::OP_NONE, Asm_mips::OP_NONE, Asm_mips::OP_NONE, Asm_mips::OP_NONE}, {Asm_mips::ENC_NONE, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE}, 0x4A00002E, 0xFE00003F, Asm_mips::ENC_GTE_PS1, 0x00},
	{Asm_mips::M_OP, {Asm_mips::OP_NONE, Asm_mips::OP_NONE, Asm_mips::OP_NONE, Asm_mips::OP_NONE}, {Asm_mips::ENC_NONE, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE}, 0x4A00000C, 0xFE00003F, Asm_mips::ENC_GTE_PS1, 0x00},
	{Asm_mips::M_GPF, {Asm_mips::OP_NONE, Asm_mips::OP_NONE, Asm_mips::OP_NONE, Asm_mips::OP_NONE}, {Asm_mips::ENC_NONE, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE}, 0x4A00003D, 0xFE00003F, Asm_mips::ENC_GTE_PS1, 0x00},
	{Asm_mips::M_GPL, {Asm_mips::OP_NONE, Asm_mips::OP_NONE, Asm_mips::OP_NONE, Asm_mips::OP_NONE}, {Asm_mips::ENC_NONE, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE}, 0x4A00003E, 0xFE00003F, Asm_mips::ENC_GTE_PS1, 0x00},
	{Asm_mips::M_SQR, {Asm_mips::OP_NONE, Asm_mips::OP_NONE, Asm_mips::OP_NONE, Asm_mips::OP_NONE}, {Asm_mips::ENC_NONE, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE}, 0x4A000028, 0xFE00003F, Asm_mips::ENC_GTE_PS1, 0x00},
	{Asm_mips::M_DCPL, {Asm_mips::OP_NONE, Asm_mips::OP_NONE, Asm_mips::OP_NONE, Asm_mips::OP_NONE}, {Asm_mips::ENC_NONE, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE, Asm_mips::ENC_NONE}, 0x4A000029, 0xFE00003F, Asm_mips::ENC_GTE_PS1, 0x00},
};

Asm_mips::Clobber const Asm_mips::clobber_forms_data[94] = {
	{cast(Asm_mips::OperandSet)0x1, cast(Asm_mips::OperandSet)0x6, cast(Asm_mips::ClobberRegs)0x0, cast(Asm_mips::ClobberRegs)0x0, false, false, cast(Asm_mips::SideEffectFlags)0x0}, // add
	{cast(Asm_mips::OperandSet)0x1, cast(Asm_mips::OperandSet)0x6, cast(Asm_mips::ClobberRegs)0x0, cast(Asm_mips::ClobberRegs)0x0, false, false, cast(Asm_mips::SideEffectFlags)0x0}, // addu
	{cast(Asm_mips::OperandSet)0x1, cast(Asm_mips::OperandSet)0x6, cast(Asm_mips::ClobberRegs)0x0, cast(Asm_mips::ClobberRegs)0x0, false, false, cast(Asm_mips::SideEffectFlags)0x0}, // sub
	{cast(Asm_mips::OperandSet)0x1, cast(Asm_mips::OperandSet)0x6, cast(Asm_mips::ClobberRegs)0x0, cast(Asm_mips::ClobberRegs)0x0, false, false, cast(Asm_mips::SideEffectFlags)0x0}, // subu
	{cast(Asm_mips::OperandSet)0x0, cast(Asm_mips::OperandSet)0x3, cast(Asm_mips::ClobberRegs)0x6, cast(Asm_mips::ClobberRegs)0x0, false, false, cast(Asm_mips::SideEffectFlags)0x0}, // mult
	{cast(Asm_mips::OperandSet)0x0, cast(Asm_mips::OperandSet)0x3, cast(Asm_mips::ClobberRegs)0x6, cast(Asm_mips::ClobberRegs)0x0, false, false, cast(Asm_mips::SideEffectFlags)0x0}, // multu
	{cast(Asm_mips::OperandSet)0x0, cast(Asm_mips::OperandSet)0x3, cast(Asm_mips::ClobberRegs)0x6, cast(Asm_mips::ClobberRegs)0x0, false, false, cast(Asm_mips::SideEffectFlags)0x0}, // div
	{cast(Asm_mips::OperandSet)0x0, cast(Asm_mips::OperandSet)0x3, cast(Asm_mips::ClobberRegs)0x6, cast(Asm_mips::ClobberRegs)0x0, false, false, cast(Asm_mips::SideEffectFlags)0x0}, // divu
	{cast(Asm_mips::OperandSet)0x1, cast(Asm_mips::OperandSet)0x0, cast(Asm_mips::ClobberRegs)0x0, cast(Asm_mips::ClobberRegs)0x2, false, false, cast(Asm_mips::SideEffectFlags)0x0}, // mfhi
	{cast(Asm_mips::OperandSet)0x1, cast(Asm_mips::OperandSet)0x0, cast(Asm_mips::ClobberRegs)0x0, cast(Asm_mips::ClobberRegs)0x4, false, false, cast(Asm_mips::SideEffectFlags)0x0}, // mflo
	{cast(Asm_mips::OperandSet)0x0, cast(Asm_mips::OperandSet)0x1, cast(Asm_mips::ClobberRegs)0x2, cast(Asm_mips::ClobberRegs)0x0, false, false, cast(Asm_mips::SideEffectFlags)0x0}, // mthi
	{cast(Asm_mips::OperandSet)0x0, cast(Asm_mips::OperandSet)0x1, cast(Asm_mips::ClobberRegs)0x4, cast(Asm_mips::ClobberRegs)0x0, false, false, cast(Asm_mips::SideEffectFlags)0x0}, // mtlo
	{cast(Asm_mips::OperandSet)0x1, cast(Asm_mips::OperandSet)0x6, cast(Asm_mips::ClobberRegs)0x0, cast(Asm_mips::ClobberRegs)0x0, false, false, cast(Asm_mips::SideEffectFlags)0x0}, // and
	{cast(Asm_mips::OperandSet)0x1, cast(Asm_mips::OperandSet)0x6, cast(Asm_mips::ClobberRegs)0x0, cast(Asm_mips::ClobberRegs)0x0, false, false, cast(Asm_mips::SideEffectFlags)0x0}, // or
	{cast(Asm_mips::OperandSet)0x1, cast(Asm_mips::OperandSet)0x6, cast(Asm_mips::ClobberRegs)0x0, cast(Asm_mips::ClobberRegs)0x0, false, false, cast(Asm_mips::SideEffectFlags)0x0}, // xor
	{cast(Asm_mips::OperandSet)0x1, cast(Asm_mips::OperandSet)0x6, cast(Asm_mips::ClobberRegs)0x0, cast(Asm_mips::ClobberRegs)0x0, false, false, cast(Asm_mips::SideEffectFlags)0x0}, // nor
	{cast(Asm_mips::OperandSet)0x1, cast(Asm_mips::OperandSet)0x6, cast(Asm_mips::ClobberRegs)0x0, cast(Asm_mips::ClobberRegs)0x0, false, false, cast(Asm_mips::SideEffectFlags)0x0}, // slt
	{cast(Asm_mips::OperandSet)0x1, cast(Asm_mips::OperandSet)0x6, cast(Asm_mips::ClobberRegs)0x0, cast(Asm_mips::ClobberRegs)0x0, false, false, cast(Asm_mips::SideEffectFlags)0x0}, // sltu
	{cast(Asm_mips::OperandSet)0x1, cast(Asm_mips::OperandSet)0x2, cast(Asm_mips::ClobberRegs)0x0, cast(Asm_mips::ClobberRegs)0x0, false, false, cast(Asm_mips::SideEffectFlags)0x0}, // sll
	{cast(Asm_mips::OperandSet)0x1, cast(Asm_mips::OperandSet)0x2, cast(Asm_mips::ClobberRegs)0x0, cast(Asm_mips::ClobberRegs)0x0, false, false, cast(Asm_mips::SideEffectFlags)0x0}, // srl
	{cast(Asm_mips::OperandSet)0x1, cast(Asm_mips::OperandSet)0x2, cast(Asm_mips::ClobberRegs)0x0, cast(Asm_mips::ClobberRegs)0x0, false, false, cast(Asm_mips::SideEffectFlags)0x0}, // sra
	{cast(Asm_mips::OperandSet)0x1, cast(Asm_mips::OperandSet)0x6, cast(Asm_mips::ClobberRegs)0x0, cast(Asm_mips::ClobberRegs)0x0, false, false, cast(Asm_mips::SideEffectFlags)0x0}, // sllv
	{cast(Asm_mips::OperandSet)0x1, cast(Asm_mips::OperandSet)0x6, cast(Asm_mips::ClobberRegs)0x0, cast(Asm_mips::ClobberRegs)0x0, false, false, cast(Asm_mips::SideEffectFlags)0x0}, // srlv
	{cast(Asm_mips::OperandSet)0x1, cast(Asm_mips::OperandSet)0x6, cast(Asm_mips::ClobberRegs)0x0, cast(Asm_mips::ClobberRegs)0x0, false, false, cast(Asm_mips::SideEffectFlags)0x0}, // srav
	{cast(Asm_mips::OperandSet)0x1, cast(Asm_mips::OperandSet)0x2, cast(Asm_mips::ClobberRegs)0x0, cast(Asm_mips::ClobberRegs)0x0, false, false, cast(Asm_mips::SideEffectFlags)0x0}, // addi
	{cast(Asm_mips::OperandSet)0x1, cast(Asm_mips::OperandSet)0x2, cast(Asm_mips::ClobberRegs)0x0, cast(Asm_mips::ClobberRegs)0x0, false, false, cast(Asm_mips::SideEffectFlags)0x0}, // addiu
	{cast(Asm_mips::OperandSet)0x1, cast(Asm_mips::OperandSet)0x2, cast(Asm_mips::ClobberRegs)0x0, cast(Asm_mips::ClobberRegs)0x0, false, false, cast(Asm_mips::SideEffectFlags)0x0}, // slti
	{cast(Asm_mips::OperandSet)0x1, cast(Asm_mips::OperandSet)0x2, cast(Asm_mips::ClobberRegs)0x0, cast(Asm_mips::ClobberRegs)0x0, false, false, cast(Asm_mips::SideEffectFlags)0x0}, // sltiu
	{cast(Asm_mips::OperandSet)0x1, cast(Asm_mips::OperandSet)0x2, cast(Asm_mips::ClobberRegs)0x0, cast(Asm_mips::ClobberRegs)0x0, false, false, cast(Asm_mips::SideEffectFlags)0x0}, // andi
	{cast(Asm_mips::OperandSet)0x1, cast(Asm_mips::OperandSet)0x2, cast(Asm_mips::ClobberRegs)0x0, cast(Asm_mips::ClobberRegs)0x0, false, false, cast(Asm_mips::SideEffectFlags)0x0}, // ori
	{cast(Asm_mips::OperandSet)0x1, cast(Asm_mips::OperandSet)0x2, cast(Asm_mips::ClobberRegs)0x0, cast(Asm_mips::ClobberRegs)0x0, false, false, cast(Asm_mips::SideEffectFlags)0x0}, // xori
	{cast(Asm_mips::OperandSet)0x1, cast(Asm_mips::OperandSet)0x0, cast(Asm_mips::ClobberRegs)0x0, cast(Asm_mips::ClobberRegs)0x0, false, false, cast(Asm_mips::SideEffectFlags)0x0}, // lui
	{cast(Asm_mips::OperandSet)0x0, cast(Asm_mips::OperandSet)0x3, cast(Asm_mips::ClobberRegs)0x0, cast(Asm_mips::ClobberRegs)0x0, false, false, cast(Asm_mips::SideEffectFlags)0x1}, // beq
	{cast(Asm_mips::OperandSet)0x0, cast(Asm_mips::OperandSet)0x3, cast(Asm_mips::ClobberRegs)0x0, cast(Asm_mips::ClobberRegs)0x0, false, false, cast(Asm_mips::SideEffectFlags)0x1}, // bne
	{cast(Asm_mips::OperandSet)0x0, cast(Asm_mips::OperandSet)0x1, cast(Asm_mips::ClobberRegs)0x0, cast(Asm_mips::ClobberRegs)0x0, false, false, cast(Asm_mips::SideEffectFlags)0x1}, // blez
	{cast(Asm_mips::OperandSet)0x0, cast(Asm_mips::OperandSet)0x1, cast(Asm_mips::ClobberRegs)0x0, cast(Asm_mips::ClobberRegs)0x0, false, false, cast(Asm_mips::SideEffectFlags)0x1}, // bgtz
	{cast(Asm_mips::OperandSet)0x0, cast(Asm_mips::OperandSet)0x1, cast(Asm_mips::ClobberRegs)0x0, cast(Asm_mips::ClobberRegs)0x0, false, false, cast(Asm_mips::SideEffectFlags)0x1}, // bltz
	{cast(Asm_mips::OperandSet)0x0, cast(Asm_mips::OperandSet)0x1, cast(Asm_mips::ClobberRegs)0x0, cast(Asm_mips::ClobberRegs)0x0, false, false, cast(Asm_mips::SideEffectFlags)0x1}, // bgez
	{cast(Asm_mips::OperandSet)0x0, cast(Asm_mips::OperandSet)0x1, cast(Asm_mips::ClobberRegs)0x1, cast(Asm_mips::ClobberRegs)0x0, false, false, cast(Asm_mips::SideEffectFlags)0x1}, // bltzal
	{cast(Asm_mips::OperandSet)0x0, cast(Asm_mips::OperandSet)0x1, cast(Asm_mips::ClobberRegs)0x1, cast(Asm_mips::ClobberRegs)0x0, false, false, cast(Asm_mips::SideEffectFlags)0x1}, // bgezal
	{cast(Asm_mips::OperandSet)0x0, cast(Asm_mips::OperandSet)0x0, cast(Asm_mips::ClobberRegs)0x0, cast(Asm_mips::ClobberRegs)0x0, false, false, cast(Asm_mips::SideEffectFlags)0x1}, // j
	{cast(Asm_mips::OperandSet)0x0, cast(Asm_mips::OperandSet)0x0, cast(Asm_mips::ClobberRegs)0x1, cast(Asm_mips::ClobberRegs)0x0, false, false, cast(Asm_mips::SideEffectFlags)0x1}, // jal
	{cast(Asm_mips::OperandSet)0x0, cast(Asm_mips::OperandSet)0x1, cast(Asm_mips::ClobberRegs)0x0, cast(Asm_mips::ClobberRegs)0x0, false, false, cast(Asm_mips::SideEffectFlags)0x1}, // jr
	{cast(Asm_mips::OperandSet)0x1, cast(Asm_mips::OperandSet)0x2, cast(Asm_mips::ClobberRegs)0x1, cast(Asm_mips::ClobberRegs)0x0, false, false, cast(Asm_mips::SideEffectFlags)0x1}, // jalr
	{cast(Asm_mips::OperandSet)0x1, cast(Asm_mips::OperandSet)0x2, cast(Asm_mips::ClobberRegs)0x0, cast(Asm_mips::ClobberRegs)0x0, false, true , cast(Asm_mips::SideEffectFlags)0x0}, // lb
	{cast(Asm_mips::OperandSet)0x1, cast(Asm_mips::OperandSet)0x2, cast(Asm_mips::ClobberRegs)0x0, cast(Asm_mips::ClobberRegs)0x0, false, true , cast(Asm_mips::SideEffectFlags)0x0}, // lh
	{cast(Asm_mips::OperandSet)0x1, cast(Asm_mips::OperandSet)0x2, cast(Asm_mips::ClobberRegs)0x0, cast(Asm_mips::ClobberRegs)0x0, false, true , cast(Asm_mips::SideEffectFlags)0x0}, // lw
	{cast(Asm_mips::OperandSet)0x1, cast(Asm_mips::OperandSet)0x2, cast(Asm_mips::ClobberRegs)0x0, cast(Asm_mips::ClobberRegs)0x0, false, true , cast(Asm_mips::SideEffectFlags)0x0}, // lbu
	{cast(Asm_mips::OperandSet)0x1, cast(Asm_mips::OperandSet)0x2, cast(Asm_mips::ClobberRegs)0x0, cast(Asm_mips::ClobberRegs)0x0, false, true , cast(Asm_mips::SideEffectFlags)0x0}, // lhu
	{cast(Asm_mips::OperandSet)0x1, cast(Asm_mips::OperandSet)0x2, cast(Asm_mips::ClobberRegs)0x0, cast(Asm_mips::ClobberRegs)0x0, false, true , cast(Asm_mips::SideEffectFlags)0x0}, // lwl
	{cast(Asm_mips::OperandSet)0x1, cast(Asm_mips::OperandSet)0x2, cast(Asm_mips::ClobberRegs)0x0, cast(Asm_mips::ClobberRegs)0x0, false, true , cast(Asm_mips::SideEffectFlags)0x0}, // lwr
	{cast(Asm_mips::OperandSet)0x0, cast(Asm_mips::OperandSet)0x3, cast(Asm_mips::ClobberRegs)0x0, cast(Asm_mips::ClobberRegs)0x0, true , false, cast(Asm_mips::SideEffectFlags)0x0}, // sb
	{cast(Asm_mips::OperandSet)0x0, cast(Asm_mips::OperandSet)0x3, cast(Asm_mips::ClobberRegs)0x0, cast(Asm_mips::ClobberRegs)0x0, true , false, cast(Asm_mips::SideEffectFlags)0x0}, // sh
	{cast(Asm_mips::OperandSet)0x0, cast(Asm_mips::OperandSet)0x3, cast(Asm_mips::ClobberRegs)0x0, cast(Asm_mips::ClobberRegs)0x0, true , false, cast(Asm_mips::SideEffectFlags)0x0}, // sw
	{cast(Asm_mips::OperandSet)0x0, cast(Asm_mips::OperandSet)0x3, cast(Asm_mips::ClobberRegs)0x0, cast(Asm_mips::ClobberRegs)0x0, true , false, cast(Asm_mips::SideEffectFlags)0x0}, // swl
	{cast(Asm_mips::OperandSet)0x0, cast(Asm_mips::OperandSet)0x3, cast(Asm_mips::ClobberRegs)0x0, cast(Asm_mips::ClobberRegs)0x0, true , false, cast(Asm_mips::SideEffectFlags)0x0}, // swr
	{cast(Asm_mips::OperandSet)0x0, cast(Asm_mips::OperandSet)0x0, cast(Asm_mips::ClobberRegs)0x0, cast(Asm_mips::ClobberRegs)0x0, false, false, cast(Asm_mips::SideEffectFlags)0x2}, // syscall
	{cast(Asm_mips::OperandSet)0x0, cast(Asm_mips::OperandSet)0x0, cast(Asm_mips::ClobberRegs)0x0, cast(Asm_mips::ClobberRegs)0x0, false, false, cast(Asm_mips::SideEffectFlags)0x2}, // break
	{cast(Asm_mips::OperandSet)0x0, cast(Asm_mips::OperandSet)0x0, cast(Asm_mips::ClobberRegs)0x0, cast(Asm_mips::ClobberRegs)0x0, false, false, cast(Asm_mips::SideEffectFlags)0x0}, // nop
	{cast(Asm_mips::OperandSet)0x1, cast(Asm_mips::OperandSet)0x2, cast(Asm_mips::ClobberRegs)0x0, cast(Asm_mips::ClobberRegs)0x0, false, false, cast(Asm_mips::SideEffectFlags)0x4}, // mfc0
	{cast(Asm_mips::OperandSet)0x2, cast(Asm_mips::OperandSet)0x1, cast(Asm_mips::ClobberRegs)0x0, cast(Asm_mips::ClobberRegs)0x0, false, false, cast(Asm_mips::SideEffectFlags)0x4}, // mtc0
	{cast(Asm_mips::OperandSet)0x0, cast(Asm_mips::OperandSet)0x0, cast(Asm_mips::ClobberRegs)0x0, cast(Asm_mips::ClobberRegs)0x0, false, false, cast(Asm_mips::SideEffectFlags)0x4}, // tlbp
	{cast(Asm_mips::OperandSet)0x0, cast(Asm_mips::OperandSet)0x0, cast(Asm_mips::ClobberRegs)0x0, cast(Asm_mips::ClobberRegs)0x0, false, false, cast(Asm_mips::SideEffectFlags)0x4}, // tlbr
	{cast(Asm_mips::OperandSet)0x0, cast(Asm_mips::OperandSet)0x0, cast(Asm_mips::ClobberRegs)0x0, cast(Asm_mips::ClobberRegs)0x0, false, false, cast(Asm_mips::SideEffectFlags)0x4}, // tlbwi
	{cast(Asm_mips::OperandSet)0x0, cast(Asm_mips::OperandSet)0x0, cast(Asm_mips::ClobberRegs)0x0, cast(Asm_mips::ClobberRegs)0x0, false, false, cast(Asm_mips::SideEffectFlags)0x4}, // tlbwr
	{cast(Asm_mips::OperandSet)0x0, cast(Asm_mips::OperandSet)0x0, cast(Asm_mips::ClobberRegs)0x0, cast(Asm_mips::ClobberRegs)0x0, false, false, cast(Asm_mips::SideEffectFlags)0x8}, // cop2
	{cast(Asm_mips::OperandSet)0x1, cast(Asm_mips::OperandSet)0x2, cast(Asm_mips::ClobberRegs)0x0, cast(Asm_mips::ClobberRegs)0x0, false, false, cast(Asm_mips::SideEffectFlags)0x0}, // mfc2
	{cast(Asm_mips::OperandSet)0x2, cast(Asm_mips::OperandSet)0x1, cast(Asm_mips::ClobberRegs)0x0, cast(Asm_mips::ClobberRegs)0x0, false, false, cast(Asm_mips::SideEffectFlags)0x0}, // mtc2
	{cast(Asm_mips::OperandSet)0x1, cast(Asm_mips::OperandSet)0x2, cast(Asm_mips::ClobberRegs)0x0, cast(Asm_mips::ClobberRegs)0x0, false, false, cast(Asm_mips::SideEffectFlags)0x0}, // cfc2
	{cast(Asm_mips::OperandSet)0x2, cast(Asm_mips::OperandSet)0x1, cast(Asm_mips::ClobberRegs)0x0, cast(Asm_mips::ClobberRegs)0x0, false, false, cast(Asm_mips::SideEffectFlags)0x0}, // ctc2
	{cast(Asm_mips::OperandSet)0x1, cast(Asm_mips::OperandSet)0x2, cast(Asm_mips::ClobberRegs)0x0, cast(Asm_mips::ClobberRegs)0x0, false, true , cast(Asm_mips::SideEffectFlags)0x0}, // lwc2
	{cast(Asm_mips::OperandSet)0x0, cast(Asm_mips::OperandSet)0x3, cast(Asm_mips::ClobberRegs)0x0, cast(Asm_mips::ClobberRegs)0x0, true , false, cast(Asm_mips::SideEffectFlags)0x0}, // swc2
	{cast(Asm_mips::OperandSet)0x0, cast(Asm_mips::OperandSet)0x0, cast(Asm_mips::ClobberRegs)0x0, cast(Asm_mips::ClobberRegs)0x0, false, false, cast(Asm_mips::SideEffectFlags)0x8}, // rtps
	{cast(Asm_mips::OperandSet)0x0, cast(Asm_mips::OperandSet)0x0, cast(Asm_mips::ClobberRegs)0x0, cast(Asm_mips::ClobberRegs)0x0, false, false, cast(Asm_mips::SideEffectFlags)0x8}, // rtpt
	{cast(Asm_mips::OperandSet)0x0, cast(Asm_mips::OperandSet)0x0, cast(Asm_mips::ClobberRegs)0x0, cast(Asm_mips::ClobberRegs)0x0, false, false, cast(Asm_mips::SideEffectFlags)0x8}, // dpcs
	{cast(Asm_mips::OperandSet)0x0, cast(Asm_mips::OperandSet)0x0, cast(Asm_mips::ClobberRegs)0x0, cast(Asm_mips::ClobberRegs)0x0, false, false, cast(Asm_mips::SideEffectFlags)0x8}, // dpct
	{cast(Asm_mips::OperandSet)0x0, cast(Asm_mips::OperandSet)0x0, cast(Asm_mips::ClobberRegs)0x0, cast(Asm_mips::ClobberRegs)0x0, false, false, cast(Asm_mips::SideEffectFlags)0x8}, // intpl
	{cast(Asm_mips::OperandSet)0x0, cast(Asm_mips::OperandSet)0x0, cast(Asm_mips::ClobberRegs)0x0, cast(Asm_mips::ClobberRegs)0x0, false, false, cast(Asm_mips::SideEffectFlags)0x8}, // mvmva
	{cast(Asm_mips::OperandSet)0x0, cast(Asm_mips::OperandSet)0x0, cast(Asm_mips::ClobberRegs)0x0, cast(Asm_mips::ClobberRegs)0x0, false, false, cast(Asm_mips::SideEffectFlags)0x8}, // ncds
	{cast(Asm_mips::OperandSet)0x0, cast(Asm_mips::OperandSet)0x0, cast(Asm_mips::ClobberRegs)0x0, cast(Asm_mips::ClobberRegs)0x0, false, false, cast(Asm_mips::SideEffectFlags)0x8}, // ncdt
	{cast(Asm_mips::OperandSet)0x0, cast(Asm_mips::OperandSet)0x0, cast(Asm_mips::ClobberRegs)0x0, cast(Asm_mips::ClobberRegs)0x0, false, false, cast(Asm_mips::SideEffectFlags)0x8}, // nccs
	{cast(Asm_mips::OperandSet)0x0, cast(Asm_mips::OperandSet)0x0, cast(Asm_mips::ClobberRegs)0x0, cast(Asm_mips::ClobberRegs)0x0, false, false, cast(Asm_mips::SideEffectFlags)0x8}, // ncct
	{cast(Asm_mips::OperandSet)0x0, cast(Asm_mips::OperandSet)0x0, cast(Asm_mips::ClobberRegs)0x0, cast(Asm_mips::ClobberRegs)0x0, false, false, cast(Asm_mips::SideEffectFlags)0x8}, // ncs
	{cast(Asm_mips::OperandSet)0x0, cast(Asm_mips::OperandSet)0x0, cast(Asm_mips::ClobberRegs)0x0, cast(Asm_mips::ClobberRegs)0x0, false, false, cast(Asm_mips::SideEffectFlags)0x8}, // nct
	{cast(Asm_mips::OperandSet)0x0, cast(Asm_mips::OperandSet)0x0, cast(Asm_mips::ClobberRegs)0x0, cast(Asm_mips::ClobberRegs)0x0, false, false, cast(Asm_mips::SideEffectFlags)0x8}, // cdp
	{cast(Asm_mips::OperandSet)0x0, cast(Asm_mips::OperandSet)0x0, cast(Asm_mips::ClobberRegs)0x0, cast(Asm_mips::ClobberRegs)0x0, false, false, cast(Asm_mips::SideEffectFlags)0x8}, // cc
	{cast(Asm_mips::OperandSet)0x0, cast(Asm_mips::OperandSet)0x0, cast(Asm_mips::ClobberRegs)0x0, cast(Asm_mips::ClobberRegs)0x0, false, false, cast(Asm_mips::SideEffectFlags)0x8}, // nclip
	{cast(Asm_mips::OperandSet)0x0, cast(Asm_mips::OperandSet)0x0, cast(Asm_mips::ClobberRegs)0x0, cast(Asm_mips::ClobberRegs)0x0, false, false, cast(Asm_mips::SideEffectFlags)0x8}, // avsz3
	{cast(Asm_mips::OperandSet)0x0, cast(Asm_mips::OperandSet)0x0, cast(Asm_mips::ClobberRegs)0x0, cast(Asm_mips::ClobberRegs)0x0, false, false, cast(Asm_mips::SideEffectFlags)0x8}, // avsz4
	{cast(Asm_mips::OperandSet)0x0, cast(Asm_mips::OperandSet)0x0, cast(Asm_mips::ClobberRegs)0x0, cast(Asm_mips::ClobberRegs)0x0, false, false, cast(Asm_mips::SideEffectFlags)0x8}, // op
	{cast(Asm_mips::OperandSet)0x0, cast(Asm_mips::OperandSet)0x0, cast(Asm_mips::ClobberRegs)0x0, cast(Asm_mips::ClobberRegs)0x0, false, false, cast(Asm_mips::SideEffectFlags)0x8}, // gpf
	{cast(Asm_mips::OperandSet)0x0, cast(Asm_mips::OperandSet)0x0, cast(Asm_mips::ClobberRegs)0x0, cast(Asm_mips::ClobberRegs)0x0, false, false, cast(Asm_mips::SideEffectFlags)0x8}, // gpl
	{cast(Asm_mips::OperandSet)0x0, cast(Asm_mips::OperandSet)0x0, cast(Asm_mips::ClobberRegs)0x0, cast(Asm_mips::ClobberRegs)0x0, false, false, cast(Asm_mips::SideEffectFlags)0x8}, // sqr
	{cast(Asm_mips::OperandSet)0x0, cast(Asm_mips::OperandSet)0x0, cast(Asm_mips::ClobberRegs)0x0, cast(Asm_mips::ClobberRegs)0x0, false, false, cast(Asm_mips::SideEffectFlags)0x8}, // dcpl
};

String const Asm_mips::pseudo_mnemonic_strings[Asm_mips::PSEUDO_MNEMONIC_COUNT] = {
	str_lit(""), str_lit("move"), str_lit("li"), str_lit("neg"), str_lit("negu"), str_lit("not"), str_lit("b"), str_lit("bal"), str_lit("beqz"), str_lit("bnez"), 
};

Asm_mips::PseudoAlias const Asm_mips::pseudo_aliases[Asm_mips::PSEUDO_MNEMONIC_COUNT] = {
	{}, // PM_INVALID
	{Asm_mips::M_ADDU, {Asm_mips::AliasSrc_ARG0, Asm_mips::AliasSrc_ARG1, Asm_mips::AliasSrc_ZERO, Asm_mips::AliasSrc_NONE}, 0, 2}, // move
	{Asm_mips::M_ADDIU, {Asm_mips::AliasSrc_ARG0, Asm_mips::AliasSrc_ZERO, Asm_mips::AliasSrc_ARG1, Asm_mips::AliasSrc_NONE}, 0, 2}, // li
	{Asm_mips::M_SUB, {Asm_mips::AliasSrc_ARG0, Asm_mips::AliasSrc_ZERO, Asm_mips::AliasSrc_ARG1, Asm_mips::AliasSrc_NONE}, 0, 2}, // neg
	{Asm_mips::M_SUBU, {Asm_mips::AliasSrc_ARG0, Asm_mips::AliasSrc_ZERO, Asm_mips::AliasSrc_ARG1, Asm_mips::AliasSrc_NONE}, 0, 2}, // negu
	{Asm_mips::M_NOR, {Asm_mips::AliasSrc_ARG0, Asm_mips::AliasSrc_ARG1, Asm_mips::AliasSrc_ZERO, Asm_mips::AliasSrc_NONE}, 0, 2}, // not
	{Asm_mips::M_BEQ, {Asm_mips::AliasSrc_ZERO, Asm_mips::AliasSrc_ZERO, Asm_mips::AliasSrc_ARG0, Asm_mips::AliasSrc_NONE}, 0, 1}, // b
	{Asm_mips::M_BGEZAL, {Asm_mips::AliasSrc_ZERO, Asm_mips::AliasSrc_ARG0, Asm_mips::AliasSrc_NONE, Asm_mips::AliasSrc_NONE}, 0, 1}, // bal
	{Asm_mips::M_BEQ, {Asm_mips::AliasSrc_ARG0, Asm_mips::AliasSrc_ZERO, Asm_mips::AliasSrc_ARG1, Asm_mips::AliasSrc_NONE}, 0, 2}, // beqz
	{Asm_mips::M_BNE, {Asm_mips::AliasSrc_ARG0, Asm_mips::AliasSrc_ZERO, Asm_mips::AliasSrc_ARG1, Asm_mips::AliasSrc_NONE}, 0, 2}, // bnez
};
