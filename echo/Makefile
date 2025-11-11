TARGET = echo_client

SOURCES = echo_client.cpp

CXX = g++

CXXFLAGS = -Wall -std=c++11

all: $(TARGET)

$(TARGET): $(SOURCES)
	$(CXX) $(SOURCES) $(CXXFLAGS) -o $(TARGET)

clean:
	rm -f $(TARGET) *.o
