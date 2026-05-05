#ifndef MAINMENU_H
#define MAINMENU_H

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <string>
#include <unordered_map>
#include <vector>

class MainMenu {
public:
    MainMenu(sf::RenderWindow& window);
    void run();

    std::vector<std::string> getPlayerHistory(const std::string& playerKey) const;
    void savePlayerHistory(const std::string& playerKey, const std::vector<std::string>& history);
    std::string getPlayerName() const;

private:
    void handleEvents();
    void render();
    void setupButton(sf::Text& button, const std::string& text, float y, float xOffset = 0);
    void checkLogin();
    void startGame();
    void loadPlayerHistory();
    
    void handleMouseHover(sf::Vector2f mousePos);
    void playSound(sf::Sound& sound);
    void animateTitle();

    //void updatePlayerStats(int); //takes in score

    sf::RenderWindow& window;
    sf::Font font;
    sf::Text title;
    sf::Text guestButton;
    sf::Text registerButton;
    sf::Text loginButton;
    sf::Text startButton;
    sf::Text nameLabel;
    sf::Text nameInput;
    sf::Text statusMessage;
    sf::Text previousRecordsTitle;
    sf::Text previousRecords;

    sf::Texture backgroundTexture;
    sf::Sprite backgroundSprite;
    sf::Texture birdTexture;
    sf::Sprite birdSprite;

    sf::SoundBuffer clickBuffer;
    sf::Sound clickSound;

    bool nameEntered;
    bool registering;
    bool loggedIn;
    std::string playerName;

    std::unordered_map<std::string, std::vector<std::string>> playerHistory;
};

#endif // MAINMENU_H
