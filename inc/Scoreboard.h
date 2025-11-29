#pragma once
#include <GL/glew.h>
#include <GL/freeglut.h>

class Scoreboard {
public:
    Scoreboard();
    void draw(int score);

    // Material properties for drawing
    float number_ambient[4]  = { 1.0f, 0.0f, 0.0f, 1.0f };
    float number_diffuse[4]  = { 1.0f, 0.0f, 0.0f, 1.0f };
    float number_specular[4] = { 1.0f, 0.2f, 0.2f, 1.0f };
    float number_shininess[1] = { 40.0f };

    float board_ambient[4]  = { 0.0f, 0.0f, 0.0f, 1.0f };
    float board_diffuse[4]  = { 0.0f, 0.0f, 0.0f, 1.0f };
    float board_specular[4] = { 0.0f, 0.2f, 0.2f, 1.0f };
    float board_shininess[1] = { 40.0f };

    float black_amb[4] = {1.0f, 0.5f, 0.5f, 1.0f};
    float black_diff[4] = {1.1f, 0.1f, 0.1f, 1.0f};
    float black_spec[4] = {1.5f, 0.5f, 0.5f, 1.0f};
    float black_shine[1] = {50.0f};

private:
    void drawDigit(int number, float x, float y, float z);
    void drawSegment(int segmentIndex);
    
    // Dimensions
    float width = 4.0f;
    float height = 2.0f;
    float depth = 1.0f;
};