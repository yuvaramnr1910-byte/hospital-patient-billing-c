CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -Iinclude
TARGET = hospital_app
SRCS = src/main.c src/hospital.c src/config.c

all:
	$(CC) $(CFLAGS) $(SRCS) -o $(TARGET)

clean:
	rm -f $(TARGET)
