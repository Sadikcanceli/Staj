CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Iinclude

SRCDIR = src
INCDIR = include
OBJDIR = obj
BINDIR = .

SOURCES := $(wildcard $(SRCDIR)/*.cpp)
OBJECTS := $(patsubst $(SRCDIR)/%.cpp,$(OBJDIR)/%.o,$(SOURCES))
EXECUTABLE = $(BINDIR)/rpg_manager

ifeq ($(OS),Windows_NT)
    EXECUTABLE := rpg_manager.exe
    RM = del /Q /F
    DIR_CHECK = if not exist $(OBJDIR) mkdir $(OBJDIR)
else
    RM = rm -f
    DIR_CHECK = mkdir -p $(OBJDIR)
endif

all: $(EXECUTABLE)

$(EXECUTABLE): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $@ $^

$(OBJDIR)/%.o: $(SRCDIR)/%.cpp | $(OBJDIR)
	$(CXX) $(CXXFLAGS) -c -o $@ $<

$(OBJDIR):
	$(DIR_CHECK)

clean:
ifeq ($(OS),Windows_NT)
	if exist $(OBJDIR) rmdir /S /Q $(OBJDIR)
	if exist $(EXECUTABLE) del /Q /F $(EXECUTABLE)
else
	$(RM) -r $(OBJDIR) $(EXECUTABLE)
endif

.PHONY: all clean
