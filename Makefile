.PHONY: clean test

CFLAGS := -O3 -std=c11 -D_POSIX_C_SOURCE=200112L -D_XOPEN_SOURCE=500 -D_GNU_SOURCE
CFLAGS += -Wall -Wmissing-prototypes -Wstrict-prototypes -Werror=implicit-function-declaration -Werror=format -Wshadow -Wswitch -pthread

OBJS := main.o mmio.o

all: mmio

clean:
	rm -f $(OBJS) mmio

mmio: $(OBJS)
	$(CC) -o $@ $^

test: all
	./mmio

.c.o:
	$(CC) $(CFLAGS) -c -o $@ $<
