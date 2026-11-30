#ifndef __MMIO_H__
#define __MMIO_H__

#include <stdint.h>
#include <stdbool.h>

typedef void (peripheral_init_function_t)(void *base_addr, const char *peripheral_name);
typedef void (peripheral_dump_function_t)(void *base_addr, const char *peripheral_name);

/*************** AUTO GENERATED SECTION FOLLOWS ***************/
void mmio_dump(void);
bool mmio_register(uint32_t base_address, unsigned int page_count, const char *peripheral_name, peripheral_init_function_t *init_fnc, peripheral_dump_function_t *dump_fnc);
void mmio_init(void);
/***************  AUTO GENERATED SECTION ENDS   ***************/

#endif
