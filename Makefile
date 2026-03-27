CXX = clang++
CXXFLAGS = -std=c++17 -Wall -Wextra

TARGET = cpu_sim
SRC = main.cpp #cpu_sim.cpp

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)