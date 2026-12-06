CC ?= gcc
CFLAGS ?= -O2 -Wall -Wextra -std=c11

.PHONY: all gpio clean
all: on off

on: on.c led_command.c led_command.h
	$(CC) $(CFLAGS) -o $@ on.c led_command.c

off: off.c led_command.c led_command.h
	$(CC) $(CFLAGS) -o $@ off.c led_command.c

gpio: gpio_agent

gpio_agent: gpio_agent.c
	$(CC) $(CFLAGS) -o $@ gpio_agent.c

clean:
	rm -f on off gpio_agent
