#include "pipes.h"
#include "Global.h"

pipes::pipes(int pipeup_Ypos) //rand_position is the y_position we get for pipe_up
{
	pipe_spriteup.setTexture(texture_up);
	pipe_spritedown.setTexture(texture_down);

	pipe_spriteup.setScale(scale, scale);
	pipe_spritedown.setScale(scale, scale);

	// the pipes would be generated just ouside the window hence the x coordinate
	pipe_spriteup.setPosition(win_width, pipeup_Ypos);
	int pipedown_Ypos = pipeup_Ypos - pipe_distance - pipe_spritedown.getGlobalBounds().height;
	pipe_spritedown.setPosition(win_width, pipedown_Ypos);


}

void pipes::loadTextures()
{
	texture_up.loadFromFile("assets/pipeup.png");
	texture_down.loadFromFile("assets/pipedown.png");

}

void pipes::updatePipe(sf::Time& dt)
{
	pipe_spriteup.move(-move_speed * dt.asSeconds(), 0.f);
	pipe_spritedown.move(-move_speed * dt.asSeconds(), 0.f);
}

float pipes::getRightPoint()
{
	//pipe left point + pipe width = pipe right point :)
	float RightPoint;
	RightPoint = pipe_spritedown.getGlobalBounds().left + pipe_spritedown.getGlobalBounds().width;

	return RightPoint;
}

sf::Texture pipes::texture_down;
sf::Texture pipes::texture_up;
int pipes::pipe_distance = 170;
int pipes::move_speed = 400; //trail and error check for the best
