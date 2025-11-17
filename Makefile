CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra
SOURCES = src/main.cpp src/SerialManager.cpp src/ConfigurationManager.cpp src/InterfaceUtils.cpp
TARGET = RFIDTerminal.exe
INCLUDES = -Iinclude

$(TARGET): $(SOURCES)
	$(CXX) $(CXXFLAGS) $(INCLUDES) -o $(TARGET) $(SOURCES)

clean:
	del $(TARGET) 2>nul || true

.PHONY: clean