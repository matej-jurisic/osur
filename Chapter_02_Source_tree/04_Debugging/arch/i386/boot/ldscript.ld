/*! linker script for memory layout */

/* Its parsed as C before used in linking! */

ENTRY(arch_startup)

SECTIONS {
	.code LOAD_ADDR :
	{
		kernel_code_addr = .;

		/* instructions */
		*?/boot/startup.asm.o ( .text* )

		*( .text* )
	}

	_code_end = .;

	.data ADDR_DATA : AT(_code_end)
	{
		kernel_data_addr = .;
		_data_start = .;

		/* read only data (constants), initialized global variables */
		* ( .rodata* .data* )

		_data_end = .;
	}

	.bss :
	{
		_bss_start = .;

		*( .bss* COMMON* )

		_bss_end = .;

		. = ALIGN (4096);
	}

	system_stack = 0x800000 - STACK_SIZE;

	p1 = P1ADDR;
	p2 = P2ADDR;

	/DISCARD/ : { *(.eh_frame) }

	/*
	 * what with other sections generated with gcc (various versions)?
	 * if optimizing for size discard them with: /DISCARD/ : { *(*) }
	 * if debugging with qemu/gdb they must be included
	 * - they can be included implicitly, without declaring them here
	 * - but they will be put behind "kernel_end_addr" so its best to use
	 *   multiboot loader (QEMU is that)
	 */

#ifndef DEBUG
	/DISCARD/ : { *(*) }
#endif
	kernel_end_addr = .;
}
