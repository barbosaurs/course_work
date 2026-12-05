CC = gcc
CFLAGS = -fno-common -std=c11 -g -Wall -Werror -fsanitize=address

SRCS = main.c io.c util.c task1.c task2.c task3.c task4.c task5.c
OBJS = $(SRCS:.c=.o)
TARGET = cw

all: $(TARGET)

$(TARGET) : $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

main.o: io.h structs.h util.h task1.h task2.h task3.h task4.h task5.h
io.o: io.h structs.h util.h
util.o: util.h structs.h
task1.o: util.h structs.h task1.h
task2.o: util.h structs.h task2.h
task3.o: util.h structs.h task3.h
task4.o: util.h structs.h task1.h task4.h
task5.o: util.h structs.h task5.h

.PHONY: clean run

run: all
	./$(TARGET)

clean:
	rm -f $(OBJS) $(TARGET)