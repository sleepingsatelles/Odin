#+build psx
#+private
package runtime

_HAS_RAND_BYTES :: false

// Writes go to the BIOS kernel TTY (A-table function 3Ch), which emulators
// surface in their log window, so panic and assert messages are visible.
//
// The call needs the function number in $t1 and a jump to 0xA0, which the
// structured assembler has no MIPS tables to express. The stub is assembled
// by the psx toolchain instead and resolved at link time.
@(default_calling_convention="c")
foreign {
	__odin_psx_tty_putchar :: proc(c: u32) ---
}

_stderr_write :: proc "contextless" (data: []byte) -> (int, _OS_Errno) {
	for i in 0 ..< len(data) {
		__odin_psx_tty_putchar(u32(data[i]))
	}
	return len(data), 0
}

_exit :: proc "contextless" (code: int) -> ! {
	trap()
}
