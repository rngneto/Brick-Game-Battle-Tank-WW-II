# Define explicitamente o compilador (permite sobrescrever via linha de comando se necessário)
CXX ?= g++
WINDRES ?= windres
CXXFLAGS = -std=c++17 -Wall -O3 -Wno-narrowing -Wno-unused-but-set-variable -I./include -I./src

# Configurações de Linker para Windows Puro (UCRT64) com suporte a som MCI
LIBS = -Wl,-subsystem,console -lmingw32 -lfreeglut -lglew32 -lopengl32 -lglu32 -lwinmm -lgdi32

# Pastas e Arquivos 
SRC_FILES = src/main.cpp src/glm.cpp src/stb_image_impl.cpp
OBJ_FILES = $(SRC_FILES:.cpp=.o) src/recursos.o
TARGET = BrickGame.exe

# Regra padrão de compilação
all: $(TARGET)

$(TARGET): $(OBJ_FILES)
	$(CXX) -o $@ $^ $(LIBS)

# Compilação do recurso direto dentro da pasta src/
src/recursos.o: recursos.rc brick.ico
	$(WINDRES) recursos.rc -O coff -o $@

src/%.o: src/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Limpeza compatível tanto com o prompt do Windows (CMD) quanto com o shell Unix (MSYS2)
.PHONY: all clean run

clean:
	@del /q /f src\*.o $(TARGET) 2>nul || rm -f src/*.o $(TARGET) 2>/dev/null || true

run: $(TARGET)
	./$(TARGET)