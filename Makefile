CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra

SOURCES = main.cpp Module.cpp LinearLayer.cpp ReLUActivation.cpp Block.cpp NeuralNetwork.cpp
OBJECTS = $(SOURCES:.cpp=.o)

TARGET = neuralnetwork

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) $(OBJECTS) -o $(TARGET)

# rebuild objects when any header changes
%.o: %.cpp $(wildcard *.h)
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(TARGET) $(OBJECTS)
