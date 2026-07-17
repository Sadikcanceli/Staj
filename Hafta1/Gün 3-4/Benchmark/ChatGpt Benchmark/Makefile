CXX ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -pedantic -Iinclude
TARGET := rpg_manager
SOURCES := \
	src/Character.cpp \
	src/CharacterFactory.cpp \
	src/CharacterSerializer.cpp \
	src/ConsoleApp.cpp \
	src/Equipment.cpp \
	src/Inventory.cpp \
	src/Item.cpp \
	src/SimpleJson.cpp \
	src/Stats.cpp \
	src/main.cpp

all: $(TARGET)

$(TARGET): $(SOURCES)
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $(TARGET)

clean:
	rm -f $(TARGET) rpg_manager.exe

.PHONY: all clean
