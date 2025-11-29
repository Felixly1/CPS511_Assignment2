#include "Vectors.h"

class CubeMesh
{
private:
	GLfloat (*vertices)[3];
	GLfloat (*quadNormals)[3];
	GLubyte (*quads)[4];	
	GLuint textureId = 0;
	bool textureEnabled = false;


    GLuint vao = 0;
    GLuint vbo = 0;
    GLuint ebo = 0;

    bool vboInitialized = true;
    

	// Material properties for drawing
	float mat_ambient[4];
	float mat_specular[4];
	float mat_diffuse[4];
	float mat_shininess[1];

	
private:
	

public:

	typedef std::pair<int, int> MaxMeshDim;
	
	CubeMesh();
	void drawCubeMesh();
	void setMaterial(Vector3 ambient, Vector3 diffuse, Vector3 specular, double shininess);
	bool loadTexture(const char* filename);
	void bindTexture();
	void initVBO();
};



