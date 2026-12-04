CC      = gcc
CFLAGS  = -Wall -Wextra -Werror -pedantic -g -fsanitize=address,undefined
LDFLAGS = -pthread

TARGET  = prog

%: %.c
	$(CC) $(CFLAGS) $< -o $(TARGET) $(LDFLAGS)

clean:
	rm -f $(TARGET)