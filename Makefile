TARGET = bin/db-view
SRC = $(wildcard src/*.c)
OBJ = $(patsubst src/%.c, obj/%.o, $(SRC))

build: clean default

run:
	./$(TARGET) -f ./file.db -n
	./$(TARGET) -f file.db -a "Bob Smith,123 Roger st.,1234"
	./$(TARGET) -f file.db -a "John Doe,34 Bank st.,35"
	./$(TARGET) -f file.db -a "Timmy H.,789 Sheshire ln.,566"
	./$(TARGET) -f file.db -a "Alice Rogers,1 Wall st.,999999"
	./$(TARGET) -f file.db -a "Aaron Judge,Yankees Stadium; Bronx,1000000"
	./$(TARGET) -f file.db -l

debug:
	raddbg ./$(TARGET) -f file.db -l
# 	./$(TARGET) -f file.db -n
# 	raddbg ./$(TARGET) -f file.db -a "Bob Smith,123 Roger st.,1234"

default: $(TARGET)

clean:
	rm -f obj/*.o
	rm -f bin/*
	rm -f *.db

$(TARGET): $(OBJ)
	gcc -g -O0 -o $@ $?

obj/%.o : src/%.c
	gcc -c $< -g -O0 -o $@ -Include
