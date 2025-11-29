#include "Scoreboard.h"
#include <iostream>
#include <vector>

Scoreboard::Scoreboard() {}

void Scoreboard::drawSegment(int segmentIndex) {
    // Segments are drawn relative to the digit center
    // 0: Top, 1: TopRight, 2: BottomRight, 3: Bottom, 4: BottomLeft, 5: TopLeft, 6: Middle
    
    float w = 0.1f; // Segment thickness
    float l = 0.25f; // Segment length
    
    glPushMatrix();
    switch (segmentIndex) {
        case 0: glTranslatef(0, l, 0); glScalef(l*2, w, w); break; // Top
        case 1: glTranslatef(l, l/2, 0); glScalef(w, l, w); break; // Top Right
        case 2: glTranslatef(l, -l/2, 0); glScalef(w, l, w); break; // Bottom Right
        case 3: glTranslatef(0, -l, 0); glScalef(l*2, w, w); break; // Bottom
        case 4: glTranslatef(-l, -l/2, 0); glScalef(w, l, w); break; // Bottom Left
        case 5: glTranslatef(-l, l/2, 0); glScalef(w, l, w); break; // Top Left
        case 6: glScalef(l*2, w, w); break; // Middle
    }
    glutSolidCube(1.0);
    glPopMatrix();
}

void Scoreboard::drawDigit(int number, float x, float y, float z) {
    glPushMatrix();
    glTranslatef(x, y, z);
    
    // Segment logic: 1 means draw, 0 means don't
    // Indices: 0:Top, 1:TR, 2:BR, 3:Bot, 4:BL, 5:TL, 6:Mid
    int segments[10][7] = {
        {1,1,1,1,1,1,0}, // 0
        {0,1,1,0,0,0,0}, // 1
        {1,1,0,1,1,0,1}, // 2
        {1,1,1,1,0,0,1}, // 3
        {0,1,1,0,0,1,1}, // 4
        {1,0,1,1,0,1,1}, // 5
        {1,0,1,1,1,1,1}, // 6
        {1,1,1,0,0,0,0}, // 7
        {1,1,1,1,1,1,1}, // 8
        {1,1,1,1,0,1,1}  // 9
    };
    
    glMaterialfv(GL_FRONT, GL_AMBIENT, number_ambient);
    glMaterialfv(GL_FRONT, GL_SPECULAR, number_specular);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, number_diffuse);
    glMaterialfv(GL_FRONT, GL_SHININESS, number_shininess);
    for (int i = 0; i < 7; i++) {
        if (segments[number][i]) {
            drawSegment(i);
        }
    }
    
    glMaterialfv(GL_FRONT, GL_AMBIENT, board_ambient);
    glMaterialfv(GL_FRONT, GL_SPECULAR, board_specular);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, board_diffuse);
    glMaterialfv(GL_FRONT, GL_SHININESS, board_shininess);
    // Draw inactive segments in very dark red (ghosting effect)
    for (int i = 0; i < 7; i++) {
        if (!segments[number][i]) {
            drawSegment(i);
        }
    }
    
    glPopMatrix();
}

void Scoreboard::draw(int score) {
    
    glMaterialfv(GL_FRONT, GL_AMBIENT, board_ambient);
    glMaterialfv(GL_FRONT, GL_SPECULAR, board_specular);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, board_diffuse);
    glMaterialfv(GL_FRONT, GL_SHININESS, board_shininess);
    glPushMatrix();
        
        // Draw Scoreboard Box
        glPushMatrix();
            glScalef(width, height, depth);
            glutSolidCube(1.0);
        glPopMatrix();
        
        // Draw Score Digits
        if (score > 999) score = 999;
        
        int hundreds = score / 100;
        int tens = (score / 10) % 10;
        int ones = score % 10;
        
        // Offset digits slightly in front of box
        float zOffset = depth/2.0f + 0.1f;
        
        drawDigit(hundreds, -1.0f, 0.0f, zOffset);
        drawDigit(tens,      0.0f, 0.0f, zOffset);
        drawDigit(ones,      1.0f, 0.0f, zOffset);
    glPopMatrix();
}