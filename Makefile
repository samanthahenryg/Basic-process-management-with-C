CC = gcc
CFLAGS = -Wall -g

TARGET = procman

all: $(TARGET)

$(TARGET): procman.c procman.h
	$(CC) $(CFLAGS) -o $(TARGET) procman.c

clean:
	rm -f $(TARGET)

test: $(TARGET)
	./test_scripts/test1.sh
	./test_scripts/test2.sh
	./test_scripts/test3.sh

valgrind: $(TARGET)
	valgrind --leak-check=full ./$(TARGET)

strace: $(TARGET)
	strace -f -e trace=fork,execve,wait4,kill ./$(TARGET)
