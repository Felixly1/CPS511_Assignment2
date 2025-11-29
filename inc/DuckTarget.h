

#define GLEW_STATIC
#include <GL/glew.h>

#define FREEGLUT_STATIC
#include <GL/freeglut.h>

class DuckTarget
{
private:
	float duckX;
	float duckY;
	float duckZ;
	float targetWidth = 3.0;
	float targetLength = 2.0;
	float targetDepth = 1.0;
	
	float wallRight;
	float wallLeft;
	bool turn1 = false;
	bool turn2 = false;
	bool leftToRight;
	bool rightToLeft;
	bool flipped = false;
	float flipAngle = 0;
	float spin;

	// Material properties for drawing
	float mat_ambient[4] = { 0.957f, 0.74f, 0.047f, 1.0f };
	float mat_diffuse[4] = { 0.957f, 0.74f, 0.047f, 1.0f };
	float mat_specular[4] = { 0.5f, 0.5f, 0.5f, 1.0f };
	float mat_shininess[1] = { 80.0F };

	float beakmat_ambient[4] = { 0.878f, 0.129f, 0.153f, 1.0f };
	float beakmat_diffuse[4] = { 0.878f, 0.129f, 0.153f, 1.0f };
	float beakmat_specular[4] = { 0.5f, 0.5f, 0.5f, 1.0f };
	float beakmat_shininess[1] = { 100.0F };

	float bullseye_ambient[4] = { 0.851f, 0.118f, 0.161f, 1.0f };
	float bullseye_diffuse[4] = { 0.851f, 0.118f, 0.161f, 1.0f };
	float bullseye_specular[4] = { 0.5f, 0.5f, 0.5f, 1.0f };
	float bullseye_shininess[1] = { 100.0F };
	float bullseyeInner_ambient[4] = { 0.929f, 0.929f, 0.929f, 1.0f };
	float bullseyeInner_diffuse[4] = { 0.929f, 0.929f, 0.929f, 1.0f };
	float bullseyeInner_specular[4] = { 0.5f, 0.5f, 0.5f, 1.0f };
	float bullseyeInner_shininess[1] = { 100.0F };
private:
	

public:

	static GLuint bullseyeShaderProgram;
    static void initShader();
	
    float getX() { return duckX; }
    float getY() { return duckY; }
    float getZ() { return duckZ; }
	bool isFlipped() { return flipped; }

	DuckTarget(float duckX, float duckY, float duckZ, bool rightToLeft = false);
	void draw();
	void animate(bool wave);
	void flip();
};



