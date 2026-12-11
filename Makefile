CC      = gcc
TARGET  = teste.exe
SRC     = main.c src/glad.c src/shader.c src/stb_image.c
CFLAGS  = -Wall -Iinclude
LDFLAGS = -Llib -lglfw3dll -lopengl32 -lgdi32

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(SRC) -o $@ $(CFLAGS) $(LDFLAGS)

run: all
	./$(TARGET)

clean:
	-del $(TARGET)