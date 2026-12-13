

CC = gcc
CFLAGS = -Wall -Wextra

SRC = main.c contact.c file.c validation.c
HEADERS = contact.h file.h validation.h
TARGET = address_book

$(TARGET): $(SRC) $(HEADERS)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

clean:
	rm -f $(TARGET)
