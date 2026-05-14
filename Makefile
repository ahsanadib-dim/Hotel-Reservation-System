CC = gcc
CFLAGS = -Wall -Wextra
TARGET = hotel_system
SOURCES = main.c auth.c guest.c admin.c utils.c file_ops.c
OBJECTS = $(SOURCES:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJECTS)

clean:
	rm -f $(OBJECTS) $(TARGET)

run: $(TARGET)
	./$(TARGET)