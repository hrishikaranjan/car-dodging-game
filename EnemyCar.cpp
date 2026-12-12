#include "EnemyCar.h"
#include <string>
using namespace std;

Texture EnemyCar::textures[5];
bool EnemyCar::texturesLoaded = false;
EnemyCar::EnemyCar(){}

void EnemyCar::loadTextures(){
	if(texturesLoaded) return;
	textures[0].loadFromFile("Assets/RedCar1.png");
	textures[1].loadFromFile("Assets/RedCar2.png");
	textures[2].loadFromFile("Assets/YellowCar1.png");
	textures[3].loadFromFile("Assets/YellowCar2.png");
	textures[4].loadFromFile("Assets/YellowCar3.png");
	texturesLoaded = true;
}

void EnemyCar::spawn(float x,float y,int type,float speed){
	loadTextures();
	m_sprite.setTexture(textures[type]);
	m_sprite.setScale(0.60f,0.60f);
	m_sprite.setPosition(x,y);
	m_speed = speed;
}

void EnemyCar::update(float dt){
	m_sprite.move(0,m_speed*dt);
}

bool EnemyCar::isOffScreen(){
	return m_sprite.getPosition().y > 750;
}