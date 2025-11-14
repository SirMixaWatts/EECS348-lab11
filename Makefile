CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -pedantic
TARGET = matrix_ops
SOURCE = matrix_ops.cpp

$(TARGET): $(SOURCE)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SOURCE)

clean:
	rm -f $(TARGET)

.PHONY: clean