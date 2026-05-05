#include "game.h"
#include "Global.h"
#include "bird.h"
#include <sstream>
#include <iostream>

game::game(sf::RenderWindow& window) : ref_win(window), 
	enter_read(false), run_game(true), start_monitoring(false),
	/*trial and error check whats best*/
	pipe_counter(71), pipe_spawnTime(70), score(0), mainMenu(nullptr)
{
	//getting too much frame rate, we will limit the fram rate
	ref_win.setFramerateLimit(60);

	//loading and setting bg
	bg_texture.loadFromFile("assets/bg.png");  //loads the img into texture
	bg_sprite.setTexture(bg_texture);  //maps it to a sprite 

	//scaling and positionig of bg
	bg_sprite.setScale(scale, scale);
	bg_sprite.setPosition(0.f, -250.f);

	//loading and setting ground
	ground_texture.loadFromFile("assets/ground.png");
	ground1_sprite.setTexture(ground_texture);
	ground2_sprite.setTexture(ground_texture);

	//scaling and positioning of ground
	ground1_sprite.setScale(scale, scale);
	ground2_sprite.setScale(scale, scale);
	ground1_sprite.setPosition(0.f, 578.f);
	ground2_sprite.setPosition(ground1_sprite.getGlobalBounds().width, 578.f); //function gives width of g1

	//the start text
	//font.loadFromFile("assets/superPixel.ttf");
	font.loadFromFile("assets/SuperPixels-Italic.ttf");

	//instructions text
	start_text.setFont(font);
	start_text.setCharacterSize(18);
	start_text.setFillColor(sf::Color::Blue);
	start_text.setPosition(18, 658);
	start_text.setString("Press ENTER to start the game...");

	spacebar_text.setFont(font);
	spacebar_text.setCharacterSize(18);
	spacebar_text.setFillColor(sf::Color::Blue);
	spacebar_text.setPosition(18, 690);
	spacebar_text.setString("Press SPACE to flap the bird.");

	//the restart font
	restart_text.setFont(font);
	restart_text.setCharacterSize(30);
	restart_text.setFillColor(sf::Color::Blue);
	restart_text.setPosition(110, 640);
	restart_text.setString("RESTART GAME");

	//the score text
	score_text.setFont(font);
	score_text.setCharacterSize(15);
	score_text.setFillColor(sf::Color::Blue);
	score_text.setString("Score: 0");
	score_text.setPosition(20, 20);

	//endgame button
	endGameButton.setFont(font);
	endGameButton.setCharacterSize(28);
	endGameButton.setFillColor(sf::Color::Red);
	//endGameButton.setPosition(200, 700);
	endGameButton.setString("End Game");
	endGameButton.setPosition(180, 700);
	

	//gameover text
	game_over_text.setFont(font);
	game_over_text.setCharacterSize(40);
	game_over_text.setFillColor(sf::Color::Magenta);
	game_over_text.setOutlineColor(sf::Color::Black);
	game_over_text.setOutlineThickness(5);
	game_over_text.setString("GAME OVER!");
	game_over_text.setPosition(110, 300);

	//score and best score display (problems)
	current_score_text.setFont(font);
	current_score_text.setCharacterSize(20);
	current_score_text.setFillColor(sf::Color::Cyan);
	current_score_text.setOutlineColor(sf::Color::Black);
	current_score_text.setOutlineThickness(3);
	current_score_text.setString("SCORE: 0");
	current_score_text.setPosition(110, 410);

	best_score_text.setFont(font);
	best_score_text.setCharacterSize(20);
	best_score_text.setFillColor(sf::Color::Cyan);
	best_score_text.setOutlineColor(sf::Color::Black);
	best_score_text.setOutlineThickness(3);
	best_score_text.setString("BEST: 0");
	best_score_text.setPosition(110, 370);

	//sounds
	score_sound_buffer.loadFromFile("assets/sfx/score.wav");
	score_sound.setBuffer(score_sound_buffer);
	score_sound.setVolume(50);

	click_sound_buffer.loadFromFile("assets/sfx/click.wav");
	click_sound.setBuffer(click_sound_buffer);
	click_sound.setVolume(30);

	bird_death_sound_buffer.loadFromFile("assets/sfx/dead.wav");
	bird_death_sound.setBuffer(bird_death_sound_buffer);

	pipes::loadTextures();
}

void game::pipeProcessing(sf::Time& dt)
{
	if (enter_read == true)
	{
		moveGround(dt);

		if (pipe_counter> pipe_spawnTime) //we need to generate pipe
		{
			pipe_vec.push_back(pipes(y_distance(rand)));  //create a pipe
			pipe_counter = 0;
		}

		pipe_counter++;

		//we have to move the pies genertaed too
		for (int x = 0; x < pipe_vec.size(); x++)
		{
			pipe_vec[x].updatePipe(dt); //updates all the pipes in vector each frame

			//if the condition below is true means pipe left screen so we delete it from vector
			if (pipe_vec[x].getRightPoint() < 0)
			{
				pipe_vec.erase(pipe_vec.begin() + x);
			}
		}
		checkCollisions();
		checkScore();
	}
	Bird.updateBird(dt);  
}

void game::startGameLoop()
{
	std::cout << "Starting game loop." << std::endl; // Debug message

	sf::Clock clock;

	//GameLoop
	while (ref_win.isOpen())
	{
		sf::Time dt = clock.restart();

		sf::Event event;
		//EventLoop
		while (ref_win.pollEvent(event))
		{
			//close win
			if (event.type == sf::Event::Closed)
			{
				ref_win.close();
			}
			if (event.type == sf::Event::KeyPressed && run_game == true)
			{	
				//star game
				//if enter is pressed and enter wasnt pressed before game starts
				if (event.key.code == sf::Keyboard::Enter && enter_read == false)
				{
					enter_read = true;
					Bird.setStartFly(true);  //start game with gravity 
				}
				//bird flaps when user input
				if (event.key.code == sf::Keyboard::Space && enter_read == true)
				{
					Bird.flapBird(dt);
				}

			}
			//restart game & gameover
			if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left && run_game == false)
			{
				if (restart_text.getGlobalBounds().contains(event.mouseButton.x, event.mouseButton.y))
				{
					click_sound.play();
					restartGame();
				}
				else if (endGameButton.getGlobalBounds().contains(event.mouseButton.x, event.mouseButton.y))
				{
					std::cout << "calling endgame" << std::endl; // Debug message
					click_sound.play();
					endGame();
					ref_win.close();
				}
			}
		}

		pipeProcessing(dt);
		render();

		//displaying the window
		ref_win.display();
		std::cout << "Ending game loop iteration." << std::endl; // Debug message
	}
	std::cout << "Exited game loop." << std::endl; // Debug message
}

void game::moveGround(sf::Time& dt)
{
	float movement = - speed * dt.asSeconds();

	// Move the ground sprites
	ground1_sprite.move(movement, 0.f);
	ground2_sprite.move(movement, 0.f);


	// Check and reset the position of ground1_sprite if it goes out of bounds
	if (ground1_sprite.getGlobalBounds().left + ground1_sprite.getGlobalBounds().width < 0)
	{
		ground1_sprite.setPosition(ground2_sprite.getGlobalBounds().left + ground2_sprite.getGlobalBounds().width, ground1_sprite.getPosition().y);
	}


	// Check and reset the position of ground2_sprite if it goes out of bounds
	if (ground2_sprite.getGlobalBounds().left + ground2_sprite.getGlobalBounds().width < 0)
	{
		ground2_sprite.setPosition(ground1_sprite.getGlobalBounds().left + ground1_sprite.getGlobalBounds().width, ground2_sprite.getPosition().y);
	}
}

void game::checkCollisions()
{
	if (pipe_vec.size() > 0)
	{
		if (pipe_vec[0].pipe_spritedown.getGlobalBounds().intersects(Bird.bird_sprite.getGlobalBounds()) ||
			pipe_vec[0].pipe_spriteup.getGlobalBounds().intersects(Bird.bird_sprite.getGlobalBounds()) ||
			Bird.bird_sprite.getGlobalBounds().top >= 530) 
		{
			enter_read = false;  //stops processing
			run_game = false;  //stops game itself

			bird_death_sound.play();

		}
	}
}

void game::checkScore()
{
	if (pipe_vec.size() > 0)
	{
		if (start_monitoring == false)
		{
			if (Bird.bird_sprite.getGlobalBounds().left > pipe_vec[0].pipe_spritedown.getGlobalBounds().left &&
				Bird.getRightPoint() < pipe_vec[0].getRightPoint())
			{
				start_monitoring = true;
			}
		}
		else
		{
			if (Bird.bird_sprite.getGlobalBounds().left > pipe_vec[0].getRightPoint())
			{
				score++;
				score_text.setString("Score: " + intTOstring(score));
				start_monitoring = false;

				// Debugging statements to trace score calculation
				std::cout << "Score incremented: " << score << std::endl;


				/*std::string playerName = mainMenu->getPlayerName();
				std::vector<std::string> history = mainMenu->getPlayerHistory(playerName);

				current_score_text.setString("SCORE: " + std::to_string(score));
				if (history.size() >= 2) // Ensure history has at least 2 elements
				{
					int best_score = std::stoi(history[0].substr(history[0].find(": ") + 2));
					if (best_score < score)
					{
						best_score_text.setString("BEST: " + std::to_string(best_score));

					}
				}*/

				score_sound.play();
			}
		}
	}
}

void game::setMainMenu(MainMenu* mainMenu)
{
	this->mainMenu = mainMenu;
}

void game::endGame()
{
	std::cout << "Entering endGame() function." << std::endl; // Debug message
		
	updateFile();

	run_game = false;
	enter_read = false;

	std::cout << "Exiting endGame() function." << std::endl; // Debug message
}

void game::updateFile()
{
	if (mainMenu != nullptr)
	{
		std::string playerName = mainMenu->getPlayerName();
		std::vector<std::string> history = mainMenu->getPlayerHistory(playerName);


		if (history.size() >= 2) // Ensure history has at least 2 elements
		{

			int currentScore = std::stoi(history[0].substr(history[0].find(": ") + 2)); // Assuming high score is at index 0
			int latestScore = std::stoi(std::to_string(score));

			// Increment the games played counter
			int gamesPlayed = std::stoi(history[1].substr(history[1].find(": ") + 2)); // Assuming games played count is at index 1
			gamesPlayed++;
			history[1] = "Games Played: " + std::to_string(gamesPlayed);


			std::cout << "Games Played: " << gamesPlayed << std::endl;

			// Update high score if the latest score is higher
			if (latestScore > currentScore) {
				history[0] = "High Score: " + std::to_string(latestScore);
			}

			mainMenu->savePlayerHistory(playerName, history);
		}
	}
}

void game::restartGame()
{
	Bird.resetBirdPosition();
	Bird.setStartFly(false);
	run_game = true;
	enter_read = false;
	pipe_counter = 71;
	pipe_vec.clear();
	score = 0;
	score_text.setString("Score: 0");

}

std::string game::intTOstring(int scorecount)
{
	std::stringstream storestring;
	storestring << scorecount;
	return storestring.str();
}

void game::render()
{
	//this goes in order of layers
	ref_win.draw(bg_sprite);
	for (pipes& pipe : pipe_vec)
	{
		ref_win.draw(pipe.pipe_spritedown);
		ref_win.draw(pipe.pipe_spriteup);
	}
	
	ref_win.draw(ground1_sprite);
	ref_win.draw(ground2_sprite);
	ref_win.draw(Bird.bird_sprite);
	ref_win.draw(score_text);
	
	if (run_game == true && enter_read == false)
	{
		ref_win.draw(start_text);
		ref_win.draw(spacebar_text);
	}

	if (run_game == false)
	{
		ref_win.draw(restart_text);
		ref_win.draw(endGameButton);
		ref_win.draw(game_over_text);
		//ref_win.draw(current_score_text);
		//ref_win.draw(best_score_text);
	}
}