#include "bird.h"
#include "Global.h"

bird::bird():
	//initialisation
	gravity(13), 
	flap_speed(270), 
	animation_counter(0), 
	texture_switch(0), 
	start_fly(false)
{
	bird_textures[0].loadFromFile("assets/birddown.png");
	bird_textures[1].loadFromFile("assets/birdup.png");

	bird_sprite.setTexture(bird_textures[0]);
	bird_sprite.setScale(scale, scale);
	
	// Load the sound buffer from file & Set up object with loaded buffer
	flap_sound_buffer.loadFromFile("assets/sfx/flaptry.wav");
	flap_sound.setBuffer(flap_sound_buffer);
	//flap_sound.setVolume(50);  // Set volume to 50% (adjust as needed)

	resetBirdPosition();  //birds position resets and velocity = 0
}

void bird::updateBird(sf::Time& dt)  //calls in every frame aka gravity
{
	if (bird_sprite.getGlobalBounds().top < 534 && start_fly == true)
	{
		if (animation_counter == 4)
		{
			bird_sprite.setTexture(bird_textures[texture_switch]);
			//toggle btw 1 and 0 texture switch to make bird flap
			if (texture_switch == 1)
			{
				texture_switch = 0;
			}
			else
			{
				texture_switch = 1;
			} 
			animation_counter = 0;
		}
		animation_counter++;

		//implimenting gravity
		bird_velocity = bird_velocity + (gravity * dt.asSeconds());

		bird_sprite.move(0, bird_velocity);

		//to check if bird doent leave the top of the screen
		if (bird_sprite.getGlobalBounds().top < 0)
		{	//we arent calling reset position cuz velocity = 0 we don need that 
			bird_sprite.setPosition(100, 0);
		}
	}
}

void bird::flapBird(sf::Time &dt)
{
	//bird_sprite.move(0, -flap_speed * dt.asSeconds());
	bird_velocity = - flap_speed * dt.asSeconds();  //moves up when called
	
	// Reset the play offset to ensure the sound plays from the beginning
	flap_sound.setPlayingOffset(sf::Time::Zero);
	// Play the flap sound
	flap_sound.play();
}

float bird::getRightPoint()
{
	//bird left point + bird width bird right point :)
	float RightPoint;
	RightPoint = bird_sprite.getGlobalBounds().left + bird_sprite.getGlobalBounds().width;

	return RightPoint;
}

void bird::setStartFly(bool fly)
{
	this->start_fly = fly;

}

void bird::resetBirdPosition()
{
	bird_sprite.setPosition(100, 50);
	bird_velocity = 0; //velocity also resets when bird reset

}