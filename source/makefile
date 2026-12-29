.PHONY: clean all
CXXFLAGS = -O2 -std=c++17 -static # -fsanitize=undefined
targets = ../play
sources = game_data.cpp game.cpp account.cpp endless.cpp poker.cpp main.cpp rule.cpp
objects = game_data.o game.o account.o endless.o poker.o main.o rule.o

all: $(targets)
	@echo "\033[35m\033[1mCompile finished.\033[0m"

$(targets): $(objects)
	g++ $(CXXFLAGS) $(objects) -o $@

%.o: %.cpp
	g++ $(CXXFLAGS) -c $< -o $@

clean:
	@rm -f *.o