# Makefile untuk program Big Challenge
CC     = gcc
CFLAGS = -Wall -Wextra -g
TARGET = program

# target utama: gabungkan main.o dan data.o jadi program
$(TARGET): main.o data.o
	$(CC) $(CFLAGS) main.o data.o -o $(TARGET)

main.o: main.c data.h
	$(CC) $(CFLAGS) -c main.c

data.o: data.c data.h
	$(CC) $(CFLAGS) -c data.c

# hapus hasil kompilasi
clean:
	rm -f *.o $(TARGET) $(TARGET).exe data.bin
