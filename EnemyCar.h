#ifndef ENEMYCAR_H
#define ENEMYCAR_H

#include "Car.h"

class EnemyCar : public Car{

private:
	static Texture textures[5];
	static bool texturesLoaded;

public:
	EnemyCar();
	static void loadTextures();
	void spawn(float x,float y,int type,float speed);
	void update(float dt);
	bool isOffScreen();
};

#endif