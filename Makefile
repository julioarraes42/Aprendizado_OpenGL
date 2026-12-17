CC      = gcc
TARGET1  = opengl.exe
TARGET2 = shader.exe
SRC1     = main.c src/glad.c src/shader.c src/stb_image.c
SRC2	= shader_app.c src/glad.c src/shader.c src/stb_image.c
CFLAGS  = -Wall -Iinclude
LDFLAGS = -Llib -lglfw3dll -lopengl32 -lgdi32

all: $(TARGET1) $(TARGET2)

$(TARGET1): $(SRC1)
	$(CC) $(SRC1) -o $@ $(CFLAGS) $(LDFLAGS)

$(TARGET2): $(SRC2)
	$(CC) $(SRC2) -o $@ $(CFLAGS) $(LDFLAGS)

run: all
	./$(TARGET1)

run_shader: all
	./$(TARGET2)

clean:
	-del $(TARGET1)

clean_shader:
	-del $(TARGET2)