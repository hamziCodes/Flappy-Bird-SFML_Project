#include <SFML/Graphics.hpp>
#include "Global.h"
#include "game.h"
#include "MainMenu.h"

//#include "StartScreen.h"

int main()
{
	//using class sf RenderWindow and create an object (win)
	//where we tell the screen size and the text to be shown in the window
	sf::RenderWindow win(sf::VideoMode(win_width, win_height), "Flappy Bird");
	
	// Create an instance of MainMenu with the RenderWindow object
	MainMenu mainMenu(win);
	
	// Run the main menu loop
	mainMenu.run();

	// After the main menu loop, start the game
	sf::RenderWindow gameWindow(sf::VideoMode(win_width, win_height), "Flappy Bird");

	game game(gameWindow);

	// Set the main menu instance in the game
	game.setMainMenu(&mainMenu);
	

	game.startGameLoop();

}