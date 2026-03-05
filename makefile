#Define the compiler
CC = gcc

#Define the flags
CFLAGS = -Wall
LDFLAGS =
#Define the target executable name
TARGET=myshell

#Find all of the .c files
SRCS = $(wildcard *.c)

#Turn all .c files into .o files
OBJS = $(SRCS:.c=.o)

#Default rule
all: $(TARGET)

#Link everything together
$(TARGET): $(OBJS)
		$(CC) $(OBJS) -o $(TARGET) $(LDFLAGS)

#Rule to complie
%.o: %.c
		$(CC) $(CFLAGS) -c $< -o $@