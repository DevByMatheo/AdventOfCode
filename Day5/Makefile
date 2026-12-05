CC      = gcc
CFLAGS  = -Wall -Wextra -Werror -pedantic -g -fsanitize=address,undefined
LDFLAGS = -pthread

TARGET  = prog

%: %.c tad.c tad.h
	$(CC) $(CFLAGS) $< tad.c -o $(TARGET) $(LDFLAGS)

clean:
	rm -f $(TARGET)

.PHONY: clean