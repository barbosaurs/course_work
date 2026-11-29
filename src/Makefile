CC = gcc
CFLAGS = -Wall -Wextra -g

SRCS = main.c io.c text_processing.c
OBJS = $(SRCS:.c=.o)
TARGET = cw

all: $(TARGET)

$(TARGET) : $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

main.o: io.h structs.h
io.o: io.h structs.h

.PHONY: clean

clean:
	rm -f $(OBJS) $(TARGET)