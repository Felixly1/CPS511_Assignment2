class Bullet
{
public:
    // Position
    float x;
    float y;
    float z;
    
    // Size
    float r; // Radius

    // Velocity/Direction 
    float dx;
    float dy;
    float dz;

    // State
    bool active;
    bool returning;

    Bullet();
    void draw();
};
