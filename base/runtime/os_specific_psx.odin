#+build psx
#+private
package runtime

_HAS_RAND_BYTES :: false

// Writes go to the BIOS kernel TTY (A-table function 3Ch), which emulators
// surface in their log window, so panic and assert messages are visible.
_stderr_write :: proc "contextless" (data: []byte) -> (int, _OS_Errno) {
	for i in 0 ..< len(data) {
		asm(u32, u32) #side_effects {
			"move $$t2, $0\n\tmove $$a0, $1\n\tli $$t1, 0x3C\n\tjalr $$t2\n\tnop",
			"r,r,~{$1},~{$2},~{$3},~{$4},~{$5},~{$6},~{$7},~{$8},~{$9},~{$10},~{$11},~{$12},~{$13},~{$14},~{$15},~{$24},~{$25},~{$31},~{memory}",
		}(u32(0xA0), u32(data[i]))
	}
	return len(data), 0
}

_exit :: proc "contextless" (code: int) -> ! {
	trap()
}
