#include <SFML/Graphics.hpp>
#include <vector>
#include <sstream>
#include <ctime>
#include "PlayerCar.h"
#include "EnemyCar.h"

using namespace sf;
using namespace std;

RectangleShape divider[5];
float lanes[4]={40,150,260,370};

int main(){
	srand(time(0));
	VideoMode vm(520,700);
	RenderWindow window(vm,"Car Dodging Game");
	window.setFramerateLimit(60);
	View view(FloatRect(0,0,520,700));
	window.setView(view);

	for(int i=0;i<5;i++){
		divider[i].setSize(Vector2f(10,80));
		divider[i].setFillColor(Color::White);
		divider[i].setPosition(255,-50+(i*150));
	}

	PlayerCar player;
	vector<EnemyCar> enemies;
	Clock clock, spawnClock;

	Font font;
	font.loadFromFile("DS-DIGI.TTF");

	Text scoreHud;
	scoreHud.setFont(font);
	scoreHud.setCharacterSize(28);
	scoreHud.setFillColor(Color::White);
    FloatRect txt = scoreHud.getLocalBounds();
    scoreHud.setOrigin(txt.left + txt.width/2, txt.top);
	scoreHud.setPosition(130,20);

	Text speedHud;
	speedHud.setFont(font);
	speedHud.setCharacterSize(28);
	speedHud.setFillColor(Color::White);
	speedHud.setPosition(350,20);

	Text gameText;
	gameText.setFont(font);
	gameText.setCharacterSize(40);
	gameText.setFillColor(Color::White);
	gameText.setString("PRESS ENTER");
	txt = gameText.getLocalBounds();
	gameText.setOrigin(
		txt.left + txt.width/2,
		txt.top + txt.height/2
	);
	gameText.setPosition(260,350);

	bool paused = true, gameOver = false;
	int difficulty = 2;
	float spawnDelay,minEnemySpeed,maxEnemySpeed;
	if(difficulty == 1){
		spawnDelay = 1.2f;
		minEnemySpeed = 180;
		maxEnemySpeed = 240;
	}
	if(difficulty == 2){
		spawnDelay = 0.9f;
		minEnemySpeed = 240;
		maxEnemySpeed = 320;
	}
	if(difficulty == 3){
		spawnDelay = 0.6f;
		minEnemySpeed = 320;
		maxEnemySpeed = 420;
	}

	float gameSpeed = 1.0f;
	int score = 0,lastLane = -1;

	while(window.isOpen()){
		Event event;
		while(window.pollEvent(event)){
			if(event.type == Event::Closed) window.close();
		}
		if(Keyboard::isKeyPressed(Keyboard::Escape))
			window.close();
		if(paused && Keyboard::isKeyPressed(Keyboard::Enter)){
			paused = false;
			gameOver = false;
			enemies.clear();
			gameSpeed = 1.0f;
			score = 0;
			gameText.setString("");
		}
		if(Keyboard::isKeyPressed(Keyboard::P)){
			paused = !paused;
			sleep(milliseconds(150));
		}
		if(gameOver && Keyboard::isKeyPressed(Keyboard::R)){
			gameOver = false;
			paused = false;
			enemies.clear();
			gameSpeed = 1.0f;
			score = 0;
			gameText.setString("");
		}
		if(Keyboard::isKeyPressed(Keyboard::Left) || Keyboard::isKeyPressed(Keyboard::A))
			player.left();
		else
			player.stopLeft();
		if(Keyboard::isKeyPressed(Keyboard::Right) || Keyboard::isKeyPressed(Keyboard::D))
			player.right();
		else
			player.stopRight();
		float dt = clock.restart().asSeconds();
		if(!paused && !gameOver){
			gameSpeed += 0.25f * dt;
			if(gameSpeed > 5) gameSpeed = 5;
			player.update(dt);
			for(int i=0;i<5;i++){
				float y = divider[i].getPosition().y;
				y += (250 * gameSpeed) * dt;
				if(y > 750) y = -100;
				divider[i].setPosition(255,y);
			}
			if(spawnClock.getElapsedTime().asSeconds() >= spawnDelay){
				EnemyCar enemy;
				int lane;
				do{
					lane = rand()%4;
				}
				while(lane == lastLane);
				lastLane = lane;
				float speed = (minEnemySpeed + rand()%((int)(maxEnemySpeed-minEnemySpeed))) * gameSpeed;
				enemy.spawn(lanes[lane],-250,rand()%5,speed);
				enemies.push_back(enemy);
				spawnClock.restart();
			}
			for(int i=0;i<enemies.size();i++)
				enemies[i].update(dt);
			for(int i=0;i<enemies.size();i++){
				if(enemies[i].isOffScreen()){
					score++;
					enemies.erase(enemies.begin()+i);
					i--;
				}
			}
			for(int i=0;i<enemies.size();i++){
				if(enemies[i].getBounds().intersects(player.getBounds())){
					gameOver = true;
					paused = true;
					gameText.setString("GAME OVER X_X");
					FloatRect txtBox = gameText.getLocalBounds();
					gameText.setOrigin(
						txtBox.left + txtBox.width/2,
						txtBox.top + txtBox.height/2
					);
					gameText.setPosition(260,350);
				}
			}
			scoreHud.setString("Score:"+to_string(score));
            txt = scoreHud.getLocalBounds();
            scoreHud.setOrigin(txt.left + txt.width/2,txt.top);
	        scoreHud.setPosition(130,30);
			speedHud.setString(
                "Speed:"+to_string((int)(gameSpeed+0.5f))
            );
		}
		window.clear(Color(40,40,40));
		for(int i=0;i<5;i++) window.draw(divider[i]);
		for(int i=0;i<enemies.size();i++) window.draw(enemies[i].getSprite());
		window.draw(player.getSprite());
		window.draw(scoreHud);
		window.draw(speedHud);
		if(paused || gameOver) window.draw(gameText);
		window.display();
	}
	return 0;
}