# ============================================================
#  RPG Manager — Makefile
#  Desteklenen: g++ (MinGW/GCC/Clang), C++17
# ============================================================

CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -Wpedantic -O2 -Iinclude
LDFLAGS  :=

# Kaynak dosyaları — src/ içindeki tüm .cpp
SRCS := $(wildcard src/*.cpp)
OBJS := $(patsubst src/%.cpp, build/%.o, $(SRCS))

# Platform tespiti
ifeq ($(OS), Windows_NT)
    TARGET  := rpg_manager.exe
    MKDIR   := if not exist build mkdir build
    RMDIR   := if exist build rmdir /s /q build
    DATADIR := if not exist data mkdir data
else
    TARGET  := rpg_manager
    MKDIR   := mkdir -p build
    RMDIR   := rm -rf build
    DATADIR := mkdir -p data
    # Linux/macOS için std::filesystem link
    LDFLAGS += -lstdc++fs 2>/dev/null || true
endif

# ============================================================
# Hedefler
# ============================================================

.PHONY: all clean run help

all: prep $(TARGET)
	@echo.
	@echo Build tamamlandi: $(TARGET)

prep:
	@$(MKDIR)
	@$(DATADIR)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)

build/%.o: src/%.cpp
	$(CXX) $(CXXFLAGS) -c -o $@ $<

run: all
	./$(TARGET)

clean:
	$(RMDIR)
	@echo Temizlendi.

help:
	@echo.
	@echo  Kullanim:
	@echo    make          - Projeyi derle
	@echo    make run      - Derle ve calistir
	@echo    make clean    - Build dosyalarini sil
	@echo.
	@echo  Manuel derleme (Windows):
	@echo    g++ -std=c++17 src/*.cpp -Iinclude -o rpg_manager.exe
	@echo.
	@echo  Manuel derleme (Linux/macOS):
	@echo    g++ -std=c++17 src/*.cpp -Iinclude -o rpg_manager
	@echo.
