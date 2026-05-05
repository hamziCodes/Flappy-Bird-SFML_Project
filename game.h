#pragma once
#include <SFML/Graphics.hpp>
#include "bird.h"
#include "pipes.h"
#include "mainMenu.h"
#include <vector>
#include <random>
using namespace std;

class game
{
private:
	//bg image
	sf::Texture bg_texture;
	sf::Sprite bg_sprite;

	//ground image
	sf::Texture ground_texture;
	sf::Sprite ground1_sprite, ground2_sprite;

	//bird creation
	bird Bird;
	bool enter_read, run_game;  

	//to move a screen
	const int speed = 200;
	sf::Clock clock;
	void moveGround(sf::Time& dt);

	
	//pipe stuff
	int pipe_counter;
	int pipe_spawnTime;
	void pipeProcessing(sf::Time& dt);
	void checkCollisions();
	vector<pipes> pipe_vec;  //to store all the pies generated
	random_device rand; // a new and better way to get random values
	uniform_int_distribution<int> y_distance{ 300, 550 };  //a range specifeied to get us a rand value btw

	//instructions
	sf::Font font;
	sf::Text start_text;
	sf::Text spacebar_text;
	
	//restart
	sf::Text restart_text;
	void restartGame();

	//scorechecking
	int score;
	sf::Text score_text;
	bool start_monitoring;
	void checkScore();
	std::string intTOstring(int);
	
	//linking score with mainmenu
	MainMenu* mainMenu;
	
	//endgame button
	sf::Text endGameButton;

	//sounds
	sf::SoundBuffer score_sound_buffer;
	sf::Sound score_sound;
	sf::SoundBuffer click_sound_buffer;
	sf::Sound click_sound;
	sf::SoundBuffer bird_death_sound_buffer;
	sf::Sound bird_death_sound;

	//end game texts
	sf::Text game_over_text;
	sf::Text current_score_text;
	sf::Text best_score_text;

	void updateFile();

	void render();
public:
	game(sf::RenderWindow& window); //constructor passing the win by ref
	sf::RenderWindow& ref_win; //to store the ref value

	void setMainMenu(MainMenu* mainMenu);
	void endGame();

	void startGameLoop();
};

