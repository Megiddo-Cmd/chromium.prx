CC ?= cc
CFLAGS ?= -std=c99 -Wall -Wextra -I../include

.PHONY: test clean

test: test_text
	./test_text

text.o: ../src/chromium/chromium_text.c
	$(CC) $(CFLAGS) -c $< -o $@

test_text.o: test_text.c
	$(CC) $(CFLAGS) -c $< -o $@

test_text: text.o test_text.o
	$(CC) $^ -o $@

clean:
	rm -f text.o test_text.o test_text
