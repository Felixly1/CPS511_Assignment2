#include <string>
#include <iostream>
#include <math.h>
#include <fstream>
#include <vector>
#include <ctime>
#include "DuckTarget.h"
#include "Gun.h"
//#include "Bullet.h"

#define GLEW_STATIC
#include <GL/glew.h>

#define FREEGLUT_STATIC
#include <GL/freeglut.h>



#define PI 3.14159265

Gun::Gun()
{
    gunX = 0.0f; 
    gunY = -2.0f; 
    gunZ = 30.0f;
    
    currentYaw = 0.0f;
    currentPitch = 0.0f;
    armRadius = 10.0f; 
    
    bulletSpeed = 1.0f;
    maxDistance = 50.0f;
}

void Gun::shoot() {
    float radYaw = currentYaw * (PI / 180.0f);
    float radPitch = currentPitch * (PI / 180.0f);

    Bullet newBullet;
    
    //Position Bullet at Barrel
    newBullet.x = gunX - sin(radYaw) * (armRadius * 1.0f);
    newBullet.y = gunY + sin(radPitch) * (armRadius * 1.0f) + gunLength*0.25f; 
    newBullet.z = gunZ - armRadius; 

    //Bullet Radius
    newBullet.r = 0.2f; 

    //Bullet Direction Vector
    newBullet.dx = -sin(radYaw) * cos(radPitch);
    newBullet.dy = sin(radPitch); 
    newBullet.dz = -cos(radYaw) * cos(radPitch);

    newBullet.active = true;

    bullets.push_back(newBullet);
}

void Gun::updateBullets() {
    for (int i = 0; i < bullets.size(); i++) {
        if (!bullets[i].active) continue;

        // Move the bullet
        bullets[i].x += bullets[i].dx * bulletSpeed;
        bullets[i].y += bullets[i].dy * bulletSpeed;
        bullets[i].z += bullets[i].dz * bulletSpeed;

        // Check Boundary
        float distFromOrigin = sqrt(bullets[i].x*bullets[i].x + bullets[i].y*bullets[i].y + bullets[i].z*bullets[i].z);
        
        // Erases bullet if it exceeds max distance
        if (distFromOrigin > maxDistance) {
            bullets[i].active = false;
            bullets.erase(bullets.begin() + i);
            i--; // Decrement index since we removed an element
        }
    }
}

void Gun::checkCollisions(DuckTarget* duck, int& score) {
    if (duck->isFlipped()) return; 

    float hitThreshold = 2.0f; 

    for (int i = 0; i < bullets.size(); i++) {
        if (bullets[i].active) {
            
            float dX = bullets[i].x - duck->getX();
            float dY = bullets[i].y - duck->getY();
            float dZ = bullets[i].z - duck->getZ();
            float dist = sqrt(dX*dX + dY*dY + dZ*dZ);

            if (dist < hitThreshold) {
                duck->flip();
                bullets[i].active = false;
                bullets.erase(bullets.begin() + i);
                score++;
                i--;
            }
        }
    }
}

void Gun::draw()
{

    // Draw Bullets
    for (int i = 0; i < bullets.size(); i++) {
        bullets[i].draw();
    }

    // Draw Gun
    glPushMatrix();
        glTranslatef(gunX, gunY, gunZ);
        glRotatef(currentYaw, 0.0f, 1.0f, 0.0f);
        glRotatef(currentPitch, 1.0f, 0.0f, 0.0f);
        glTranslatef(0.0f, 0.0f, -armRadius);

        // Handle
        glMaterialfv(GL_FRONT, GL_AMBIENT, handle_ambient);
        glMaterialfv(GL_FRONT, GL_SPECULAR, handle_specular);
        glMaterialfv(GL_FRONT, GL_DIFFUSE, handle_diffuse);
        glMaterialfv(GL_FRONT, GL_SHININESS, handle_shininess);
        glPushMatrix();
            glScalef(gunWidth, gunLength, gunDepth);
            glutSolidCube(1.0f);
        glPopMatrix();

        // Barrel
        glMaterialfv(GL_FRONT, GL_AMBIENT, barrel_ambient);
        glMaterialfv(GL_FRONT, GL_SPECULAR, barrel_specular);
        glMaterialfv(GL_FRONT, GL_DIFFUSE, barrel_diffuse);
        glMaterialfv(GL_FRONT, GL_SHININESS, barrel_shininess);
        glPushMatrix();
            glTranslatef(0.0f, gunLength*0.25f, -gunDepth*3.0f);
            glScalef(gunWidth*0.8f, gunLength*0.3f, gunDepth*3.0f);
            gluCylinder(gluNewQuadric(), 0.5, 0.5, 1.0, 20, 20);
        glPopMatrix();

        //Draw Crosshair
        glMaterialfv(GL_FRONT, GL_AMBIENT, crosshair_ambient);
        glMaterialfv(GL_FRONT, GL_SPECULAR, crosshair_specular);
        glMaterialfv(GL_FRONT, GL_DIFFUSE, crosshair_diffuse);
        glMaterialfv(GL_FRONT, GL_SHININESS, crosshair_shininess);
        glPushMatrix();
            glTranslatef(0.0f, 0.0f, -sightDistance); 
            glLineWidth(2.0f);            
            float chSize = 0.8f; 
            glBegin(GL_LINES);
                glVertex3f(-chSize, 0.0f, 0.0f);
                glVertex3f(chSize, 0.0f, 0.0f);
                glVertex3f(0.0f, -chSize, 0.0f);
                glVertex3f(0.0f, chSize, 0.0f);
            glEnd();
            glLineWidth(1.0f);
        glPopMatrix();

    glPopMatrix();
}

void Gun::animateMovement(int mouseX, int mouseY, int screenWidth, int screenHeight)
{
    const float MAX_PITCH_UP = 7.0f;
    const float MAX_PITCH_DOWN = -4.05f; 
    const float MAX_YAW = 20.0f;        

    float centerX = screenWidth / 2.0f;
    float centerY = screenHeight / 2.0f;

    float offsetX = (mouseX - centerX) / centerX;
    currentYaw = offsetX * -MAX_YAW;

    if (currentYaw > MAX_YAW) currentYaw = MAX_YAW;
    if (currentYaw < -MAX_YAW) currentYaw = -MAX_YAW;

    float offsetY = (mouseY - centerY) / centerY;
    currentPitch = offsetY * -45.0f; 

    if (currentPitch < -MAX_PITCH_DOWN) currentPitch = -MAX_PITCH_DOWN;
    if (currentPitch > MAX_PITCH_UP) currentPitch = MAX_PITCH_UP;
}