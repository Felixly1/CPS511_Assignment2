#include <string>
#include <iostream>
#include <fstream>
#include <vector>
#include <ctime>

#define GLEW_STATIC
#include <GL/glew.h>

#define FREEGLUT_STATIC
#include <GL/freeglut.h>

#define GLM_FORCE_RADIANS
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtx/transform.hpp>
#include <glm/gtx/quaternion.hpp>

#include "DuckTarget.h"
#include "ShaderUtils.h" 
#include "Vectors.h"
#include "CubeMesh.h"

// Initialize static member
GLuint DuckTarget::bullseyeShaderProgram = 0;

void DuckTarget::initShader() {
    // Load the shaders from files
    bullseyeShaderProgram = ShaderUtils::loadShaders("data/shaders/bullseye.vert", "data/shaders/bullseye.frag");
}

DuckTarget::DuckTarget(float duckX, float duckY, float duckZ, bool rightToLeft)
{
	this->duckX = duckX;
	this->duckY = duckY;
	this->duckZ = duckZ;
	this->wallRight = 11.0f;
	this->wallLeft = -12.0f;
	this->rightToLeft = rightToLeft;
	this->leftToRight = !rightToLeft;
	this->spin = rightToLeft ? -180.0f : 0.0f;
}

void DuckTarget::draw()
{
	glPushMatrix();
		glTranslatef(duckX, duckY, duckZ);
		glTranslatef(0, duckY, 0);
		glRotatef(spin, 0.0, 0.0, 1.0);
		glTranslatef(0, -duckY, 0);
		glRotatef(flipAngle, 1.0, 0.0, 0.0);
		glRotatef(180, 0.0, 1.0, 0.0);
		glScalef(0.5, 0.5, 0.5);

		glMaterialfv(GL_FRONT, GL_AMBIENT, mat_ambient);
		glMaterialfv(GL_FRONT, GL_SPECULAR, mat_specular);
		glMaterialfv(GL_FRONT, GL_DIFFUSE, mat_diffuse);
		glMaterialfv(GL_FRONT, GL_SHININESS, mat_shininess);

	// Build Body 
		glPushMatrix();
			glScalef(targetWidth, targetLength, targetDepth);
			gluSphere(gluNewQuadric(), 1.0, 20, 20);
		glPopMatrix();

		// Build Bullseye using fragment shader
		glPushMatrix();

            if (bullseyeShaderProgram != 0) {
                glUseProgram(bullseyeShaderProgram);
            }
			
            glPushMatrix();

				//Set bullseye to front of duck
				glTranslatef(0.0f, 0.0f, -targetDepth);
                
				glDisable(GL_LIGHTING);
    
				//Radius of Bullseye
                float radius = 0.5f * targetWidth; 
                
                // Use a simple quad, shader discards pixels outside radius . 
                glBegin(GL_QUADS);
                    glNormal3f(0, 0, 1);
                    glVertex3f(-radius, -radius, 0);
                    glVertex3f(radius, -radius, 0);
                    glVertex3f(radius, radius, 0);
                    glVertex3f(-radius, radius, 0);
                glEnd();

				glEnable(GL_LIGHTING);

            glPopMatrix();

            // Turn off shader
            glUseProgram(0);

		glPopMatrix();

	glMaterialfv(GL_FRONT, GL_AMBIENT, mat_ambient);
	glMaterialfv(GL_FRONT, GL_SPECULAR, mat_specular);
	glMaterialfv(GL_FRONT, GL_DIFFUSE, mat_diffuse);
	glMaterialfv(GL_FRONT, GL_SHININESS, mat_shininess);

	// Build Neck
	glPushMatrix();
	  // Position neck wrt body
	  glTranslatef(-0.55 * targetWidth, 0.3 * targetLength, 0.05 * targetDepth);
	  // Neck
	  glPushMatrix();
	  glRotatef(65.0, 0.0, 0.0, 1.0);
	  glRotatef(90.0, 0.0, 1.0, 0.0);
	  glScalef(0.2 * targetWidth, 0.45 * targetWidth, 1.95 * targetDepth);
	  gluCylinder(gluNewQuadric(), 0.8, 0.8, 2.0, 20, 20);
	  glPopMatrix();
	glPopMatrix();

	// Build Head	
	glPushMatrix();
	  // Position head wrt body
	  glTranslatef(-0.3 * targetWidth, 1.5 * targetLength, 0.05 * targetDepth);

	  // Head
	  glPushMatrix();
	  glScalef(1.05 * 0.5 * targetWidth, 1.05 * 0.5 * targetWidth, targetDepth);
	  gluSphere(gluNewQuadric(), 1.0, 20, 20);
	  glPopMatrix();

	  // Beak (position wrt to head)
	  glMaterialfv(GL_FRONT, GL_AMBIENT, beakmat_ambient);
	  glMaterialfv(GL_FRONT, GL_SPECULAR, beakmat_specular);
	  glMaterialfv(GL_FRONT, GL_DIFFUSE, beakmat_diffuse);
	  glMaterialfv(GL_FRONT, GL_SHININESS, beakmat_shininess);
	  glPushMatrix();
	    glTranslatef(-0.1 * targetWidth, -0.1 * targetLength, 0);
	    glRotatef(-10.0, 0.0, 0.0, 1.0);
	    glRotatef(-90.0, 0.0, 1.0, 0.0);
	    glScalef(0.3 * targetWidth, 0.5 * targetWidth, 1.25 * targetDepth);
	    gluCylinder(gluNewQuadric(), 0.8, 0.1, 2.0, 20, 20);
	  glPopMatrix();

	glPopMatrix(); // end Head and Beak

	// Build Tail
	glMaterialfv(GL_FRONT, GL_AMBIENT, mat_ambient);
	glMaterialfv(GL_FRONT, GL_SPECULAR, mat_specular);
	glMaterialfv(GL_FRONT, GL_DIFFUSE, mat_diffuse);
	glMaterialfv(GL_FRONT, GL_SHININESS, mat_shininess);
	glPushMatrix();
	  // Position tail wrt body
	  glTranslatef(0.7 * targetWidth, 0.3 * targetLength, 0);

	  // Tail
	  glPushMatrix();
	  glRotatef(45.0, 0.0, 0.0, 1.0);
	  glRotatef(90.0, 0.0, 1.0, 0.0);
	  glScalef(0.3 * targetWidth, 0.5 * targetWidth, 1.25 * targetDepth);
	  gluCylinder(gluNewQuadric(), 0.8, 0.2, 2.0, 20, 20);
	  glPopMatrix();
	glPopMatrix();

  glPopMatrix();
}

void DuckTarget::flip()
{
	flipped = true;
}


void DuckTarget::animate(bool wave)
{
	if (leftToRight)
	{
		duckX += 0.05f;
		if (wave)
		  duckY = sin(3.14159265 / 2.0 * (duckX - -8.0));

		if (duckX >= wallRight)
		{
			turn1 = true;
			leftToRight = false;
		}
	}
	else if (turn1)
	{
		spin -= 1.0;
		if (spin <= -180.0)
		{
			spin = -180.0;
			duckX = wallRight;
			rightToLeft = true;
			turn1 = false;
		}
	}
	else if (rightToLeft)
	{
		duckX -= 0.05f;
		spin = -180.0;
		if (duckX <= wallLeft)
		{
			turn2 = true;
			rightToLeft = false;
			duckX = wallLeft;
			
		}
	}
	else if (turn2)
	{
		spin -= 1.0;
		if (spin <= -360.0)
		{
			spin = 0;
			duckX = wallLeft;
			leftToRight = true;
			turn2 = false;
		}
	}
	if (flipped)
	{
		if (leftToRight)
		{
			flipAngle -= 5.0;
			if (flipAngle < -90)
				flipAngle = -90;
		}
		// reset it
		else if (rightToLeft)
		{
			flipAngle += 5.0;
			if (flipAngle >= 0.0)
			{
				flipAngle = 0;
				flipped = false;
			}
		}

	}
}
