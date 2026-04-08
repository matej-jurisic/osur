/*! Startup function - initialize kernel subsystem */
#define _K_STARTUP_C_

#include <arch/processor.h>
#include <api/stdio.h>
#include <api/prog_info.h>
#include <types/io.h>
#include <kernel/errno.h>

/*! kernel stack */
extern uint8 system_stack[];

char system_info[] = OS_NAME ": " NAME_MAJOR ":" NAME_MINOR ", "
							 "Version: " VERSION " (" ARCH ")";

/*!
 * First kernel function (after boot loader loads it to memory)
 */
void k_startup()
{
	extern console_t K_INITIAL_STDOUT, K_STDOUT;
	extern console_t *k_stdout; /* console for kernel messages */

	/* set initial stdout */
	k_stdout = &K_INITIAL_STDOUT;
	k_stdout->init(0);

	/*! start with regular initialization */

	/* switch to default 'stdout' for kernel */
	k_stdout = &K_STDOUT;
	k_stdout->init(0);

	kprintf("%s\n", system_info);

	stdio_init(); /* initialize standard output devices */

	extern uint8 p1[], p2[];
	int i;
	for (i = 0; i < P1SIZE; i++)
		p1[i] = 0xab;
	for (i = 0; i < P2SIZE; i++)
		p2[i] = 0xab;

	int local_var = 42;
	kprintf("--- Adrese ---\n");
	kprintf("Funkcija k_startup:     %p\n", k_startup);
	kprintf("Globalna varijabla:     %p\n", &system_info);
	kprintf("Lokalna var (stog):     %p\n", &local_var);
	kprintf("system_stack (dno):     %p\n", system_stack);
	kprintf("p1 (adresa):            %p\n", p1);
	kprintf("p2 (adresa):            %p\n", p2);
	kprintf("--------------\n");

	/* start desired program(s) */
	hello_world();
	debug();

	kprintf("\nSystem halted!\n");
	halt();
}
