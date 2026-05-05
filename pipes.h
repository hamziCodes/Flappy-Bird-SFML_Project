#pragma once
#include <SFML/Graphics.hpp>
class pipes
{
private:
	//static because they will remain the same throughout
	static sf::Texture texture_up;
	static sf::Texture texture_down;

	static int pipe_distance;  //the constant fixed ditance btw pipes
	static int move_speed;  //the speed which the pipe moves
public:
	pipes(int pipeup_Ypos);

	sf::Sprite pipe_spriteup;
	sf::Sprite pipe_spritedown;

	static void loadTextures();  //static data members
	void updatePipe(sf::Time&dt);  
	float getRightPoint();


};

