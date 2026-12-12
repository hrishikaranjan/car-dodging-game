#pragma once
#include <SFML/Graphics.hpp>
using namespace sf;

class Car {
protected:
    Texture m_texture;
    Sprite m_sprite;
    float m_speed;

public:
    Car();
    virtual void update(float dt)=0;
    Sprite getSprite();
    FloatRect getBounds();
    void setPosition(float x,float y);
    Vector2f getPosition();
};