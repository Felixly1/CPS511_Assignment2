CXX = g++
CXXFLAGS = -std=c++11 -Wall -w -DGLEW_STATIC

INCLUDES = -I./extern/glm-0.9.5.1 \
           -I./extern/freeglut-2.8.1/include \
           -I./extern/glew-1.10.0/include \
			-I./extern/SOIL/src \
			-I./inc

LIBS = -framework OpenGL -framework GLUT

# Source and target
SOURCES = src/CarnivalGame.cpp src/QuadMesh.cpp src/CubeMesh.cpp src/DuckTarget.cpp src/SineWaveStrip.cpp src/Gun.cpp src/Bullet.cpp src/ShaderUtils.cpp src/Scoreboard.cpp extern/glew-1.10.0/src/glew.c
TARGET = main

# Default build
all: $(TARGET)

$(TARGET): $(SOURCES)
	$(CXX) $(CXXFLAGS) $(INCLUDES) $(SOURCES) $(LIBS) -o $(TARGET)

clean:
	rm -f $(TARGET)

run: $(TARGET)
	./$(TARGET)

.PHONY: all clean run

