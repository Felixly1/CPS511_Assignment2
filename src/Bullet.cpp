
#include "Bullet.h"

#define GLEW_STATIC
#include <GL/glew.h>

#define FREEGLUT_STATIC
#include <GL/freeglut.h>

Bullet::Bullet()
{
    x = 0.0f; y = 0.0f; z = 0.0f;
    dx = 0.0f; dy = 0.0f; dz = 0.0f;
    r = 0.2f;
    
    active = false;
    returning = false;
}

void Bullet::draw()
{
    if (!active) return; 

    glPushMatrix();
        glTranslatef(x, y, z);
        gluSphere(gluNewQuadric(), r, 10, 10);
    glPopMatrix();
}