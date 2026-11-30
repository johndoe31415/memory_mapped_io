#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <errno.h>
#include <string.h>
#include <sys/mman.h>
#include "mmio.h"

#define MAX_PERIPHERAL_COUNT 16

struct registered_peripheral_t {
	void *base_address;
	const char *peripheral_name;
	peripheral_dump_function_t *dump_fnc;
};

static struct registered_peripheral_t registered_peripherals[MAX_PERIPHERAL_COUNT];

void mmio_dump(void) {
	for (int i = 0; i < MAX_PERIPHERAL_COUNT; i++) {
		if (registered_peripherals[i].peripheral_name) {
			printf("Status of %s:\n", registered_peripherals[i].peripheral_name);
			registered_peripherals[i].dump_fnc(registered_peripherals[i].base_address, registered_peripherals[i].peripheral_name);
			printf("\n");
			printf("~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n");
			printf("\n");
		}
	}
}

static void mmio_gpio_init(void *base_addr, const char *peripheral_name) {
}

static void mmio_gpio_dump(void *base_addr, const char *peripheral_name) {
	uint32_t *mode_reg = (uint32_t*)(base_addr + 0x3c);
	for (int i = 0; i < 8; i++) {
		unsigned int mode = ((*mode_reg) >> (4 * i)) & 0xf;
		unsigned int ovalue = (mode >> 3) & 1;
		unsigned int omode = mode & 7;
		printf("   %s Pin %d: ", peripheral_name, i);
		if (omode == 3) {
			printf("INPUT");
		} else if (omode == 5) {
			printf("OUTPUT value %s", ovalue ? "HIGH" : "LOW");
		} else {
			printf("UNDEFINED");
		}
		printf("\n");
	}
}

static void mmio_uart_init(void *base_addr, const char *peripheral_name) {
}

static void mmio_uart_dump(void *base_addr, const char *peripheral_name) {
	uint32_t *ctrl_reg = (uint32_t*)(base_addr + 0x78);
	uint32_t *data_reg = (uint32_t*)(base_addr + 0x1ac);
	uint32_t ctrl = *ctrl_reg;
	printf("Status: ");
	if ((ctrl >> 31) & 1) {
		printf("ACTIVE");
		printf("   ");
		if ((ctrl >> 0) & 1) {
			printf("Currently busy with sending ");
			printf("0x%x", *data_reg & 0xff);
		} else if ((ctrl >> 8) & 1) {
			printf("Currently triggered sending ");
			printf("0x%x", *data_reg & 0xff);
		} else {
			printf("Currently not busy/triggered");
		}
	} else {
		printf("INACTIVE");
	}
	printf("\n");
}

static int mmio_free_peripheral_slot(void) {
	for (unsigned int i = 0; i < MAX_PERIPHERAL_COUNT; i++) {
		if (registered_peripherals[i].peripheral_name == NULL) {
			return i;
		}
	}
	return -1;
}

bool mmio_register(uint32_t base_address, unsigned int page_count, const char *peripheral_name, peripheral_init_function_t *init_fnc, peripheral_dump_function_t *dump_fnc) {
	if (page_count == 0) {
		fprintf(stderr, "Must have at least a single page.\n");
		return false;
	}

	if ((base_address & 0xfff) != 0) {
		fprintf(stderr, "Unable to initialize non-page-aligned address: 0x%x\n", base_address);
		return false;
	}

	int index = mmio_free_peripheral_slot();
	if (index == -1) {
		fprintf(stderr, "No more peripheral slots available.\n");
		return false;
	}

	void *start_mem = (void*)(intptr_t)base_address;
	void *result = mmap(start_mem, 4096 * page_count, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0);
	if (result != start_mem) {
		fprintf(stderr, "mmap(2) at %p failed: %s (returned %p)\n", start_mem, strerror(errno), result);
		return false;
	}

	init_fnc(start_mem, peripheral_name);
	registered_peripherals[index].base_address = (void*)(intptr_t)base_address;
	registered_peripherals[index].peripheral_name = peripheral_name;
	registered_peripherals[index].dump_fnc = dump_fnc;


	return true;
}

void mmio_init(void) {
	mmio_register(0x5000a000, 1, "GPIOA", mmio_gpio_init, mmio_gpio_dump);
	mmio_register(0x5000b000, 1, "GPIOB", mmio_gpio_init, mmio_gpio_dump);
	mmio_register(0x5000c000, 1, "GPIOC", mmio_gpio_init, mmio_gpio_dump);
	mmio_register(0x6a003000, 1, "UART1", mmio_uart_init, mmio_uart_dump);
	mmio_register(0x6a004000, 1, "UART2", mmio_uart_init, mmio_uart_dump);
}
