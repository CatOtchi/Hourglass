SHELL= bash
CFLAGS ?= -O2 -std=c11
LDLIBS += -lcurses

.PHONY: all run preprocess clean clobber
all: prog
prog: prog.c
	$(CC) $(CPPFLAGS) $(CFLAGS) $(LDFLAGS) -o $@ $< $(LDLIBS)
preprocess: prog.c
	$(CPP) $(CPPFLAGS) $<
run: prog
	./prog
clean:
	rm -f prog.o
clobber: clean
	rm -f prog
