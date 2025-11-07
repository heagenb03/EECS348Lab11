CC = g++ # Compiler
CFLAGS = -c -Wall # Compiler flags

all: main # Build

main: main.o # Build main executable 
	$(CC) -o main main.o

main.o: main.cpp # Compile main.cpp to object file
	$(CC) $(CFLAGS) main.cpp 

clean: # Clean up build files
	rm -f main *.o

