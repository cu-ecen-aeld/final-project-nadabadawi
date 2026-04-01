CXX ?= $(CROSS_COMPILE)g++
CXXFLAGS = -Wall -std=c++17
LDFLAGS = -lmosquitto -lsqlite3 -lpthread
LIBS += -lcurl

SRC = main.cpp gateway.cpp driver_interface.cpp mqtt_client.cpp config.cpp db_buffer.cpp http_client.cpp
OBJ = $(SRC:.cpp=.o)

TARGET = gateway

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CXX) $(OBJ) -o $(TARGET) $(LDFLAGS) $(LIBS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f *.o $(TARGET)