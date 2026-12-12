#include "Car.h"

Car::Car(){
    m_speed = 0;
}

Sprite Car::getSprite(){
    return m_sprite;
}

FloatRect Car::getBounds(){
    return m_sprite.getGlobalBounds();
}

void Car::setPosition(float x,float y){
    m_sprite.setPosition(x,y);
}

Vector2f Car::getPosition(){
    return m_sprite.getPosition();
}