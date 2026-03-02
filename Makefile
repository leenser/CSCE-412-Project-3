CXX = g++
CXXFLAGS = -std=c++17 -Wall -Werror

SRC = src/main.cpp \
      src/WebServer.cpp \
      src/RequestQueue.cpp \
      src/Firewall.cpp \
      src/LoadBalancer.cpp

OBJ = $(SRC:.cpp=.o)

TARGET = loadbalancer

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CXX) $(CXXFLAGS) -Iinclude -o $(TARGET) $(OBJ)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -Iinclude -c $< -o $@

clean:
	rm -f $(TARGET) $(OBJ)