CC = gcc
CFLAGS = -Wall -O2
TARGET = spi_bmp180_test

all: $(TARGET)

$(TARGET): spi_bmp180_test.c spi_bmp180.h
	$(CC) $(CFLAGS) -o $(TARGET) spi_bmp180_test.c

clean:
	rm -f $(TARGET)
