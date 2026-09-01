#+build psx
#+private
package runtime

_HAS_RAND_BYTES :: false

// The BIOS exposes its call tables by jumping to 0xA0/0xB0/0xC0 with the function number in $t1
// and arguments in $a0..$a3 per the O32 ABI.
//
// A(3Ch) std_out_putchar writes one character to the kernel TTY, which emulators surface in their
// log window, so panic and assert messages are visible. The BIOS preserves $s0-$s7 but nothing
// else, hence the clobber list.
@(private="file")
bios_putchar :: asm(ch: u32) [
	arg: u32 = %a0, fn: u32 = %t1, tgt: u32 = %t2,
	#volatile,
	#clobber %at, #clobber %v0, #clobber %v1,
	#clobber %a1, #clobber %a2, #clobber %a3,
	#clobber %t0, #clobber %t3, #clobber %t4, #clobber %t5,
	#clobber %t6, #clobber %t7, #clobber %t8, #clobber %t9,
	#clobber %ra,
] {
	move arg, ch;
	li fn, 0x3C;
	li tgt, 0xA0;
	jalr %ra, tgt;
	nop;
}

_stderr_write :: proc "contextless" (data: []byte) -> (int, _OS_Errno) {
	for i in 0 ..< len(data) {
		bios_putchar(u32(data[i]))
	}
	return len(data), 0
}

_exit :: proc "contextless" (code: int) -> ! {
	trap()
}
