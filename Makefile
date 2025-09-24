CFLAGS = -march=native -O3 -pipe
CFLAGS += -funroll-loops -ffast-math
# CFLAGS += -Wall -Wextra -pedantic
# CFLAGS += -g -MD

SRCS = main.c
PROGNAME = mkcd

all: clean build

build: $(SRCS)
	$(CC) $(CFLAGS) -o $(PROGNAME) $(SRCS)

clean:
	rm -f *.o */*.o **/*.o
	rm -f *.d */*.d **/*.d
	rm -f $(PROGNAME)

.PHONY: all clean build
