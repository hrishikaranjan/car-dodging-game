#include "PlayerCar.h"

PlayerCar::PlayerCar(){
	m_texture.loadFromFile("Assets/WhiteCar.png");
	m_sprite.setTexture(m_texture);
	m_sprite.setScale(0.60f,0.60f);
	m_sprite.setPosition(150,520);
	m_speed = 350;
}

void PlayerCar::left(){
	moveLeft=true;
}

void PlayerCar::right(){
	moveRight=true;
}

void PlayerCar::stopLeft(){
	moveLeft=false;
}

void PlayerCar::stopRight(){
	moveRight=false;
}

void PlayerCar::update(float dt){
	Vector2f pos = m_sprite.getPosition();
	if(moveLeft && pos.x > 20) pos.x -= m_speed*dt;
	if(moveRight && pos.x < 410) pos.x += m_speed*dt;
	m_sprite.setPosition(pos);
}