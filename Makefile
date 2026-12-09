CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic
SOURCES = main.cpp trajectory.cpp sensors.cpp fusion.cpp kalman.cpp analysis.cpp display.cpp experiments.cpp tests.cpp
TARGET = sensor_fusion

all: $(TARGET)

$(TARGET): $(SOURCES)
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all clean
