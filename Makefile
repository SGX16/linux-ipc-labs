CC ?= cc
CFLAGS ?= -O2 -Wall -Wextra -std=gnu11
PROGRAMS = fork init prod cons msg_a msg_b

.PHONY: all demo
all: $(PROGRAMS)

init prod cons: %: %.o mailbox.o sem.o
	$(CC) $(LDFLAGS) $^ -o $@

mailbox.o sem.o init.o prod.o cons.o: mailbox.h
msg_a msg_b: msgq.h

demo: all
	unshare --user --map-root-user --ipc sh -ec './fork; ./init; ./cons & c=$$!; ./prod; wait $$c; ./msg_b & b=$$!; ./msg_a; wait $$b'

