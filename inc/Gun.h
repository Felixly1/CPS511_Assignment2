// Your Custom Bullet Class
class Bullet
{
public:
    // Position/Radius
    float x;
    float y;
    float z;
    float r; // Radius

    // Direction Vector 
    float dx;
    float dy;
    float dz;

    bool active;

    Bullet();
    void draw(); // Handles its own drawing now
};

class Gun {
public:
    Gun();
    void draw();
    void animateMovement(int mouseX, int mouseY, int screenWidth, int screenHeight);
    
    // Actions
    void shoot(); 
    void updateBullets(); 
    void checkCollisions(DuckTarget* duck, int& score); 

private:
    float gunX, gunY, gunZ;
    float gunWidth = 0.5f;
    float gunLength = 3.0f;
    float gunDepth = 0.5f;

    // Material Props
    float handle_ambient[4] = { 0.5f, 0.5f, 0.1f, 1.0f };
    float handle_diffuse[4] = { 0.3f, 0.3f, 0.3f, 1.0f };
    float handle_specular[4] = { 0.2f, 0.2f, 0.2f, 1.0f };
    float handle_shininess[1] = { 10.0f };

    float barrel_ambient[4] = { 1.0f, 0.2f, 0.2f, 1.0f };
    float barrel_diffuse[4] = { 0.3f, 0.3f, 0.3f, 0.3f };
    float barrel_specular[4] = { 0.2f, 0.2f, 0.2f, 1.0f };
    float barrel_shininess[1] = { 50.0f };

    float crosshair_ambient[4]  = { 0.0f, 0.9f, 0.0f, 1.0f };
    float crosshair_diffuse[4]  = { 0.0f, 1.0f, 0.0f, 1.0f };
    float crosshair_specular[4] = { 0.3f, 1.0f, 0.3f, 1.0f }; 
    float crosshair_shininess[1] = { 60.0f };


    // Aiming variables
    float currentYaw = 0.0f;
    float currentPitch = 0.0f;
    float armRadius = 20.0f;
    float sightDistance = 22.0f;

    // Bullet variables
    std::vector<Bullet> bullets;
    float bulletSpeed = 1.0f;
    float maxDistance = 50.0f; 
};