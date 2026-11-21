#ifndef ASTEROID
#define ASTEROID

#include "destroyable.h"
#include "raylib.h"

extern Texture2D t_asteroid;
class Asteroid : public Destroyable {

public:

    Asteroid(int=0, int=0, bool=false);
    ~Asteroid();

    void step() override;
    void draw() const override;
    void destroy() override;
    void hurt() override;

private:
    int spdRot;
    bool hard;
};

#endif