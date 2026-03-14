CXX = g++
CXXFLAGS = -std=c++17 -Wall -g
LDFLAGS = -lmosquitto -lsqlite3 -lpthread

SRC = main.cpp gateway.cpp driver_interface.cpp mqtt_client.cpp config.cpp db_buffer.cpp
OBJ = $(SRC:.cpp=.o)

gateway: $(OBJ)
	$(CXX) $(OBJ) -o gateway $(LDFLAGS)

clean:
	rm -f *.o gateway