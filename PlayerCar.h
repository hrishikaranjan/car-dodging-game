#pragma once

#include "Car.h"

class PlayerCar : public Car {
private:
    bool moveLeft=false;
    bool moveRight=false;

public:
    PlayerCar();
    void update(float dt);
    void left();
    void right();
    void stopLeft();
    void stopRight();
};