
#include <CarnivalGame.h>
#include <OpenGL/gl.h>
#include "Vectors.h"
#include "QuadMesh.h"
#include "CubeMesh.h"
#include "DuckTarget.h"
#include "SineWaveStrip.h"
#include "Gun.h"
#include "Scoreboard.h"

#include <math.h>

const int vWidth  = 900;    // Viewport width in pixels
const int vHeight = 700;


// Default Ground Mesh Size
int meshSize = 16;
QuadMesh* groundMesh = NULL;

//Measurments of Bottom booth, 
float boothWidth = 12.0;
float boothLength = 3.0;
float boothDepth = 3.0;
float boothDistance = -3.0;


CubeMesh* boothTop = NULL;
CubeMesh* boothLeftSide = NULL;
CubeMesh* boothRightSide = NULL;
CubeMesh* boothFront = NULL;
CubeMesh* boothBack = NULL;
bool drawBoothFront = true;
bool drawSineWave = true;
bool waveMotion = true;

// Duck Targets
DuckTarget* duckTarget1;
DuckTarget* duckTarget2;
DuckTarget* duckTarget3;
DuckTarget* duckTarget4;
DuckTarget* duckTarget5;

Gun* gun;
int score = 0;

Scoreboard* scoreboard;

// Lighting/shading and material properties for Booth

GLfloat booth_ambient[] = { 0.0f, 0.0f, 0.0f, 1.0f };
GLfloat booth_diffuse[] = { 0.2f,0.2f,0.2f,0.2f };
GLfloat booth_specular[] = { 0.5f, 0.5f, 0.5f, 1.0f };
GLfloat booth_shininess[] = { 100.0F };

GLint attribVertexPosition;
GLint attribVertexNormal;


// Camera initial position
float camX = 0.0f;
float camY = 2.0f;
float camZ = 25.0f;

// Prototypes for functions in this module
void initOpenGL(int w, int h);
void display(void);
void reshape(int w, int h);
void drawDucks();
void drawBooth();
void keyboard(unsigned char key, int x, int y);
void mouseMotion(int x, int y);
void mouseButton(int button, int state, int x, int y);
bool initGlobalVariables();
void loadTextures();
void animationHandler(int param);

// Light properties
GLfloat light_position0[] = { -4.0F, 8.0F, 8.0F, 1.0F };
GLfloat light_position1[] = { 4.0F, 8.0F, 8.0F, 1.0F };
GLfloat light_diffuse[] = { 0.5, 0.5, 0.5, 1.0 };
GLfloat light_specular[] = { 1.0, 1.0, 1.0, 1.0 };
GLfloat light_ambient[] = { 0.9F, 0.9F, 0.9F, 1.0F };

int main(int argc, char **argv)
{
	// Initialize GLUT
	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
	glutInitWindowSize(vWidth, vHeight);
	glutInitWindowPosition(200, 200);
	glutCreateWindow("Carnival Target Game");


    // --- CRITICAL FIX: Initialize GLEW Here ---
    // This must happen AFTER glutCreateWindow and BEFORE any shader/texture loading
    glewExperimental = GL_TRUE; 
    GLenum err = glewInit();
    if (GLEW_OK != err) {
        std::cerr << "GLEW Error: " << glewGetErrorString(err) << std::endl;
        return 1;
    }

    // Initialize global variables
    initGlobalVariables();

	// Initialize GL
	initOpenGL(vWidth, vHeight);

    //Load Textures
    loadTextures();

    // Register callback functions
	glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutMouseFunc(mouseButton);
    glutMotionFunc(mouseMotion);
    glutPassiveMotionFunc(mouseMotion);


	// Start event loop, never returns
	glutMainLoop();

	return 0;
}


void initOpenGL(int w, int h)
{
	// Set up and enable lighting
	glLightfv(GL_LIGHT0, GL_AMBIENT, light_ambient);
	glLightfv(GL_LIGHT0, GL_DIFFUSE, light_diffuse);
	glLightfv(GL_LIGHT0, GL_SPECULAR, light_specular);
	glLightfv(GL_LIGHT1, GL_AMBIENT, light_ambient);
	glLightfv(GL_LIGHT1, GL_DIFFUSE, light_diffuse);
	glLightfv(GL_LIGHT1, GL_SPECULAR, light_specular);

	glLightfv(GL_LIGHT0, GL_POSITION, light_position0);
	glLightfv(GL_LIGHT1, GL_POSITION, light_position1);


	
	glEnable(GL_LIGHTING);
	glEnable(GL_LIGHT0);
	glEnable(GL_LIGHT1);

	// Other OpenGL setup
	glEnable(GL_DEPTH_TEST); 
	glShadeModel(GL_SMOOTH);
	glClearColor(0.4F, 0.4F, 0.4F, 0.0F);
	glClearDepth(1.0f);
	glEnable(GL_NORMALIZE);
	glHint(GL_PERSPECTIVE_CORRECTION_HINT, GL_NICEST);

	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
}

void display(void)
{
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glLoadIdentity();

    // Look at booth center (0,1,0)
    gluLookAt(camX, camY, camZ, 0.0, 1.0, 0.0, 0.0, 1.0, 0.0);

    gun->draw();


    //DRAW CAROUSEL BOOTH AND DUCKS
    glPushMatrix();
        glTranslatef(0.0, 0.0, boothDistance);
        drawDucks();
            glPushMatrix();
                glTranslatef(0.0, -5.0, -6.0);
                glRotatef(-180, 0, 1, 0);
                drawSineWaveMesh();
            glPopMatrix();
        drawBooth();
        glPushMatrix();
            glTranslatef(0.0f, -boothLength, boothDepth*1.7f);
            scoreboard->draw(score);
        glPopMatrix();
    glPopMatrix();


	// Draw ground mesh
	glPushMatrix();
	  glTranslatef(0.0, -5.0, 0.0);
      groundMesh->bindTexture();
	  groundMesh->DrawMesh(meshSize);
	glPopMatrix();
    

	glutSwapBuffers();   // Double buffering, swap buffers

}

void reshape(int w, int h)
{
	glViewport(0, 0, (GLsizei)w, (GLsizei)h);

	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluPerspective(60.0, (GLdouble)w / h, 0.2, 140.0);

	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
}

void loadTextures(){
    //Load textures
    boothTop->loadTexture("data/textures/watermelonRind.jpg");
    boothLeftSide->loadTexture("data/textures/watermelonRind.jpg");
    boothRightSide->loadTexture("data/textures/watermelonRind.jpg");
    boothFront->loadTexture("data/textures/boothFront.jpg");
    boothBack->loadTexture("data/textures/watermelonInside.jpg");

    groundMesh->loadTexture("data/textures/brick.jpg");
}

void drawDucks() {
    //Draw Ducks
    duckTarget1->draw();
    duckTarget2->draw();
    duckTarget3->draw();
    duckTarget4->draw();
    duckTarget5->draw();
}


void drawBooth(){

    glMaterialfv(GL_FRONT, GL_AMBIENT, booth_ambient);
    glMaterialfv(GL_FRONT, GL_SPECULAR, booth_specular);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, booth_diffuse);
    glMaterialfv(GL_FRONT, GL_SHININESS, booth_shininess);

    glPushMatrix();

        //Start booth at ground level
        glTranslatef(0,-5.0,2);

        // Create bottom Front Rectangle
        if (drawBoothFront) {
            glPushMatrix();
            glTranslatef(0, boothLength*0.3, 0);
            glScalef(boothWidth, boothLength, boothDepth);
            boothFront->bindTexture();
            boothFront->drawCubeMesh();
            glPopMatrix();
        }

        // Create Top booth Rectangle
        glPushMatrix();
            glTranslatef(0.0, boothLength*4.5, -boothDepth*0.5);
            glScalef(boothWidth*1.35, boothLength*0.5, boothDepth);
            boothTop->bindTexture();
            boothTop->drawCubeMesh();
        glPopMatrix();

        // Create Left booth Rectangle
        glPushMatrix();
            glTranslatef(-boothWidth*1.2, boothLength, -boothDepth/2);
            glScalef(boothWidth*0.15, boothLength*3, boothDepth);
            glRotatef(-90.0, 1.0, 0.0, 0.0);
            boothLeftSide->bindTexture();
            boothLeftSide->drawCubeMesh();
        glPopMatrix();

        // Create Right booth Rectangle
        glPushMatrix();
            glTranslatef(boothWidth*1.2, boothLength, -boothDepth/2);
            glScalef(boothWidth*0.15, boothLength*3, boothDepth);
            glRotatef(90.0, 1.0, 0.0, 0.0);
            boothRightSide->bindTexture();
            boothRightSide->drawCubeMesh();
        glPopMatrix();

        // Create Back booth Rectangle
        glPushMatrix();
            glTranslatef(0, boothLength*2, -boothDepth);
            glScalef(boothWidth*1.1, boothLength*3, boothDepth*0.1);
            boothBack->bindTexture();
            boothBack->drawCubeMesh();
        glPopMatrix();     
    glPopMatrix();

}


// Callback, handles input from the keyboard, non-arrow keys
bool stop = false;
void keyboard(unsigned char key, int x, int y)
{
    switch (key)
    {
    case 27: // ESCAPE
        exit(0);
        break;
    case 'b':
        drawBoothFront = false;
        break;
    case 'B':
        drawBoothFront = true;
        break;
    case 's':
        stop = false;
        glutTimerFunc(10, animationHandler, 0);
        break;
    case 'S':
        stop = true;
        break;
    default:
        ;
    }
}

void mouseMotion(int x, int y) {

    if (gun != NULL && !stop) {
        gun->animateMovement(x, y, vWidth, vHeight);
    }

    glutPostRedisplay();
}

void mouseButton(int button, int state, int x, int y) {

	switch (button)
	{
	case GLUT_LEFT_BUTTON:
		if (state == GLUT_DOWN)
		{
            // NEW: Fire the gun!
            if (gun != NULL) {
                gun->shoot();
            }
		}
		break;
	default:
		break;
	}
}


void animationHandler(int param)
{
    if (!stop)
    {
        duckTarget1->animate(waveMotion);
        duckTarget2->animate(waveMotion);
        duckTarget3->animate(waveMotion);
        duckTarget4->animate(waveMotion);
        duckTarget5->animate(waveMotion);

        //Update Bullets and Check Collisions
        if (gun != NULL) {
            gun->updateBullets();
            // Check collisions only when duck is not flipped 
            !duckTarget1->isFlipped() ? gun->checkCollisions(duckTarget1, score) : void();
            !duckTarget2->isFlipped() ? gun->checkCollisions(duckTarget2, score) : void();
            !duckTarget3->isFlipped() ? gun->checkCollisions(duckTarget3, score) : void();
            !duckTarget4->isFlipped() ? gun->checkCollisions(duckTarget4, score) : void();
            !duckTarget5->isFlipped() ? gun->checkCollisions(duckTarget5, score) : void();

        }
    }
       
    glutPostRedisplay();
    glutTimerFunc(10, animationHandler, 0);
}

bool initGlobalVariables() {

    // Create Duck Targets
    duckTarget1 = new DuckTarget(-6.0f, 0.0f, 0.0f);
    duckTarget2 = new DuckTarget(-0.0f, 0.0f, 0.0f);
    duckTarget3 = new DuckTarget(6.0f, 0.0f, 0.0f);
    duckTarget4 = new DuckTarget(-3.0f, -1.0f, 0.0f, true);
    duckTarget5 = new DuckTarget(3.0f, -1.0f, 0.0f, true);
    DuckTarget::initShader();

    // Create Gun
    gun = new Gun();
    
    //Create Scoreboard
    scoreboard = new Scoreboard();

    // Set up ground quad mesh
    Vector3 origin = Vector3(-16.0f, -3.0f, 16.0f);
    Vector3 dir1v = Vector3(1.0f, 0.0f, 0.0f);
    Vector3 dir2v = Vector3(0.0f, 0.0f, -1.0f);
    groundMesh = new QuadMesh(meshSize, 32.0);
    groundMesh->InitMesh(meshSize, origin, 32.0, 32.0, dir1v, dir2v);

    Vector3 ambient = Vector3(0.0f, 0.05f, 0.0f);
    Vector3 diffuse = Vector3(0.4f, 0.8f, 0.4f);
    Vector3 specular = Vector3(0.4f, 0.4f, 0.4f);
    float shininess = 0.2;
    groundMesh->SetMaterial(ambient, diffuse, specular, shininess);
    
    // Set up booth cube meshes
    boothTop = new CubeMesh();
    ambient = Vector3(0.05f, 0.00f, 0.0f);
    diffuse = Vector3(0.05f, 0.0f, 0.0f);
    specular = Vector3(0.5f, 0.5f, 0.5f);
    shininess = 4.0;
    boothTop->setMaterial(ambient, diffuse, specular, shininess);

    boothLeftSide = new CubeMesh();
    ambient = Vector3(0.00f, 0.00f, 0.05f);
    diffuse = Vector3(0.00f, 0.0f, 0.05f);
    specular = Vector3(0.5f, 0.5f, 0.5f);
    shininess = 4.0;
    boothLeftSide->setMaterial(ambient, diffuse, specular, shininess);

    boothRightSide = new CubeMesh();
    boothRightSide->setMaterial(ambient, diffuse, specular, shininess);

    boothFront = new CubeMesh();
    boothFront->setMaterial(ambient, diffuse, specular, shininess);

    boothBack = new CubeMesh();
    boothBack->setMaterial(ambient, diffuse, specular, shininess);



    return true;
}