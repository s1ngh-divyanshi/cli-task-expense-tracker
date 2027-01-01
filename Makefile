CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Iinclude -g
SRC = src/main.cpp src/Item.cpp src/Tracker.cpp
TARGET = bin/tracker

all: $(TARGET)

$(TARGET): $(SRC)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET)

clean:
	rm -rf bin/ tracker_data.csv tracker_data.csv.tmpCXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Iinclude -g
COMMON_SRC = src/Item.cpp src/Tracker.cpp
CLI_TARGET = bin/tracker
WEB_TARGET = bin/tracker_server

all: $(CLI_TARGET) $(WEB_TARGET)

$(CLI_TARGET): src/main.cpp $(COMMON_SRC)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) src/main.cpp $(COMMON_SRC) -o $(CLI_TARGET)

$(WEB_TARGET): src/server.cpp $(COMMON_SRC)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) src/server.cpp $(COMMON_SRC) -pthread -o $(WEB_TARGET)

clean:
	rm -rf bin/ tracker_data.csv.tmp