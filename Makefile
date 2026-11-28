# Compilador
CC = gcc

# Opcoes de compilacao
CFLAGS = -Wall -Wextra

# Opcoes de preprocessamento e dependencias
CPPFLAGS = -I. -Ibibliotecas -MMD -MP

# Bibliotecas
LDLIBS = -lGL -lGLU -lglut -lm

# Nome do executavel
TARGET = vila

# Arquivos de codigo-fonte
SRCS = $(wildcard *.c) $(wildcard objetos/*.c)

# Arquivos objeto
OBJS = $(SRCS:.c=.o)

# Arquivos de dependencias
DEPS = $(OBJS:.o=.d)

# Alvo principal
all: $(TARGET)

# Geracao do executavel
$(TARGET): $(OBJS)
	$(CC) $(LDFLAGS) $(OBJS) -o $(TARGET) $(LDLIBS)

# Compilacao dos arquivos objeto
%.o: %.c
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

# Executar o programa
run: $(TARGET)
	MESA_GL_VERSION_OVERRIDE=2.1 MESA_GLSL_VERSION_OVERRIDE=120 ./$(TARGET)

# Remover arquivos gerados
clean:
	rm -f $(OBJS) $(DEPS) $(TARGET)

# Incluir dependencias automaticamente
-include $(DEPS)

# Alvos especiais
.PHONY: all run clean
