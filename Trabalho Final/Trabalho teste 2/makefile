CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra

SRCS = main.cpp EntidadeFazenda.cpp Evento.cpp Relatorio.cpp Fazenda.cpp
OBJS = $(SRCS:.cpp=.o)
TARGET = fazendinha

# Compila o executavel final
all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) $(OBJS) -o $(TARGET)

# Compila cada arquivo .cpp em .o
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Compila e executa o simulador
run: $(TARGET)
	./$(TARGET)

# Remove arquivos objeto e o executavel gerado
clean:
	rm -f $(OBJS) $(TARGET) $(TARGET).exe

.PHONY: all run clean