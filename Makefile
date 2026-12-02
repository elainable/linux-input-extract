CFLAGS = -Wall -Wextra -g -O2

SRC = $(wildcard src/*.c)
HDR = $(wildcard src/*.h)

keys: $(SRC) $(HDR)
	$(CC) $(CFLAGS) $(SRC) -o $@

.PHONY: run clean
run: keys
	@trap 'rm -f keys' EXIT; trap : INT; sudo ./keys

clean:
	rm -f keys
