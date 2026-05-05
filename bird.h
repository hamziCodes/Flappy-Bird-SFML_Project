#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>

class bird
{
private:
	sf::Texture bird_textures[2];  //for the up & down bird 
	const int gravity;
	const int flap_speed;  //speed bird to move up on click
	float bird_velocity;  //speed at which bird falls

	int animation_counter, texture_switch;  //manupulate the two birds up and down
	bool start_fly;  //game state

	// Sound related members
	sf::SoundBuffer flap_sound_buffer;  // Sound buffer for the flap sound
	sf::Sound flap_sound;  // Sound object to play the flap so
	
public:
	sf::Sprite bird_sprite;

	bird();  //constructor 

	void setStartFly(bool);
	void flapBird(sf::Time&);  //a function called when user input to fly bird
	void resetBirdPosition(); //function to reset position when game restart/start
	void updateBird(sf::Time&);  //a function bird gravity update position
	float getRightPoint(); //to return top right corner of the bird for gameover

};

