#include "MainMenu.h"
#include <algorithm>
#include <fstream>
#include <iostream>
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>

MainMenu::MainMenu(sf::RenderWindow& window)
    : window(window), nameEntered(false), registering(false), loggedIn(false)
{

    // Load font with error handling
    if (!font.loadFromFile("assets/SuperPixels-Italic.ttf"))
    {
        std::cerr << "Error loading font from assets/SuperPixels-Italic.ttf" << std::endl;
    }

    // Load sound effects
    if (!clickBuffer.loadFromFile("assets/sfx/click.wav"))
    {
        std::cerr << "Error loading click sound from assets/click.wav" << std::endl;
    }
    clickSound.setBuffer(clickBuffer);
    clickSound.setVolume(30);

    // Set background picture
    if (!backgroundTexture.loadFromFile("assets/bg.png"))
    {
        std::cerr << "Failed to load background image" << std::endl;
    }
    backgroundSprite.setTexture(backgroundTexture);

    // Scale the background sprite to fit the window size
    backgroundSprite.setScale(
        static_cast<float>(window.getSize().x) / backgroundTexture.getSize().x,
        static_cast<float>(window.getSize().y) / backgroundTexture.getSize().y
    );

    // Set the title
    title.setFont(font);
    title.setString("Flappy Bird");
    title.setCharacterSize(40);
    title.setFillColor(sf::Color::Yellow);
    title.setOutlineColor(sf::Color::Black);
    title.setOutlineThickness(3);
    title.setPosition((window.getSize().x - title.getLocalBounds().width) / 2, 50);

    // Set the bird image
    if (!birdTexture.loadFromFile("assets/bird.png")) {
        std::cerr << "Failed to load bird image" << std::endl;
    }
    birdSprite.setTexture(birdTexture);
    birdSprite.setPosition(60, 150);
    birdSprite.setScale(0.7f, 0.7f); // Adjust the scale factor as needed

    // Set register button
    setupButton(registerButton, "Register", 310);

    // Set guest button
    setupButton(guestButton, "Continue as Guest", 360);


    // Set name label and input
    nameLabel.setFont(font);
    nameLabel.setString("Name:");
    nameLabel.setCharacterSize(24);
    nameLabel.setFillColor(sf::Color::White);
    nameLabel.setOutlineColor(sf::Color::Black);
    nameLabel.setOutlineThickness(2);
    nameLabel.setPosition(100, 280);

    nameInput.setFont(font);
    nameInput.setCharacterSize(22);
    nameInput.setFillColor(sf::Color::Yellow);
    nameInput.setOutlineColor(sf::Color::Black);
    nameInput.setOutlineThickness(1.5f);
    nameInput.setPosition(230, 280);

    // Set login button
    setupButton(loginButton, "Login", 345, -100);
    // Set start button
    setupButton(startButton, "Start", 345, 100);

    // Set status message
    statusMessage.setFont(font);
    statusMessage.setCharacterSize(20);
    statusMessage.setFillColor(sf::Color::Red);
    statusMessage.setOutlineColor(sf::Color::White);
    statusMessage.setOutlineThickness(1);
    statusMessage.setPosition(105, 450);

    // Set previous records
    previousRecordsTitle.setFont(font);
    previousRecordsTitle.setString("Previous Records:");
    previousRecordsTitle.setCharacterSize(20);
    previousRecordsTitle.setFillColor(sf::Color::White);
    //previousRecordsTitle.setOutlineColor(sf::Color::Black);
    //previousRecordsTitle.setOutlineThickness(2);
    previousRecordsTitle.setPosition((window.getSize().x / 2) - (previousRecordsTitle.getGlobalBounds().width / 2), window.getSize().y - 160);

    previousRecords.setFont(font);
    previousRecords.setCharacterSize(16);
    previousRecords.setFillColor(sf::Color::White);
    // previousRecords.setOutlineColor(sf::Color::Black);
     //previousRecords.setOutlineThickness(2);
    previousRecords.setPosition((window.getSize().x / 2) - (previousRecordsTitle.getGlobalBounds().width / 2), window.getSize().y - 130);

    loadPlayerHistory();
}

void MainMenu::setupButton(sf::Text& button, const std::string& text, float y, float xOffset) {
    button.setFont(font);
    button.setString(text);
    button.setCharacterSize(18);
    button.setFillColor(sf::Color::Green);
    button.setPosition((window.getSize().x - button.getLocalBounds().width) / 2 + xOffset, y);
    button.setOutlineColor(sf::Color::Black);
    button.setOutlineThickness(2);
}

void MainMenu::run() {
    while (window.isOpen()) {
        handleEvents();
        render();
    }
}

void MainMenu::handleEvents()
{
    sf::Event event;
    while (window.pollEvent(event))
    {
        if (event.type == sf::Event::Closed)
        {
            window.close();
        }    if (event.type == sf::Event::TextEntered)
        {
            if (event.text.unicode < 128 && !nameEntered)
            {
                if (event.text.unicode == '\b' && !playerName.empty())
                {
                    playerName.pop_back();
                }
                else if (event.text.unicode != '\b')
                {
                    playerName += static_cast<char>(event.text.unicode);
                }
                nameInput.setString(playerName);
            }
        }

        if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Enter)
        {
            if (registering && !nameEntered)
            {
                nameEntered = true;
                checkLogin();
                return;
            }
        }

        if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
            sf::Vector2f mousePos(event.mouseButton.x, event.mouseButton.y);
            if (guestButton.getGlobalBounds().contains(mousePos)) {
                playSound(clickSound);
                statusMessage.setString("Continuing as Guest...");
                statusMessage.setFillColor(sf::Color::Green);
                window.close();
                return;
            }
            if (registerButton.getGlobalBounds().contains(mousePos)) {
                playSound(clickSound);
                registering = true;
            }
            if (registering && loginButton.getGlobalBounds().contains(mousePos)) {
                playSound(clickSound);
                checkLogin();
                return;
            }
            if (loggedIn && startButton.getGlobalBounds().contains(mousePos)) {
                playSound(clickSound);
                std::cout << "Start button clicked" << std::endl;  // Debugging statement
                startGame();
                return;
            }
        }

        if (event.type == sf::Event::MouseMoved) {
            sf::Vector2f mousePos(event.mouseMove.x, event.mouseMove.y);
            handleMouseHover(mousePos);
        }
    }
}

void MainMenu::handleMouseHover(sf::Vector2f mousePos) {
    if (guestButton.getGlobalBounds().contains(mousePos)) {
        guestButton.setFillColor(sf::Color::Green);
        guestButton.setScale(1.1f, 1.1f);
    }
    else {
        guestButton.setFillColor(sf::Color::White);
        guestButton.setScale(1.0f, 1.0f);
    }if (registerButton.getGlobalBounds().contains(mousePos)) {
        registerButton.setFillColor(sf::Color::Green);
        registerButton.setScale(1.1f, 1.1f);
    }
    else {
        registerButton.setFillColor(sf::Color::White);
        registerButton.setScale(1.0f, 1.0f);
    }

    if (loginButton.getGlobalBounds().contains(mousePos)) {
        loginButton.setFillColor(sf::Color::Green);
        loginButton.setScale(1.1f, 1.1f);
    }
    else {
        loginButton.setFillColor(sf::Color::White);
        loginButton.setScale(1.0f, 1.0f);
    }

    if (startButton.getGlobalBounds().contains(mousePos)) {
        startButton.setFillColor(sf::Color::Green);
        startButton.setScale(1.1f, 1.1f);
    }
    else {
        startButton.setFillColor(sf::Color::White);
        startButton.setScale(1.0f, 1.0f);
    }
}

void MainMenu::playSound(sf::Sound& sound) {
    sound.play();
}

void MainMenu::animateTitle() {
    static sf::Clock clock;
    float elapsed = clock.getElapsedTime().asSeconds();
    float scale = 1.0f + 0.05f * std::sin(elapsed * 3.0f); // Adjust speed and scale as needed
    title.setScale(scale, scale);
}

void MainMenu::render() {
    window.clear();
    window.draw(backgroundSprite); // Draw the background first
    window.draw(birdSprite); // Draw the bird sprite next
    window.draw(title); // Draw the title with animation
    animateTitle();
    if (!registering) {
        window.draw(guestButton);
        window.draw(registerButton);
    }
    else {
        window.draw(nameLabel);
        window.draw(nameInput);
        window.draw(loginButton);
        if (loggedIn) {
            window.draw(startButton); // Draw start button only if logged in
        }
        window.draw(statusMessage);
        if (loggedIn) {
            window.draw(previousRecordsTitle);
            window.draw(previousRecords);
        }
    }

    window.display();
}

void MainMenu::checkLogin() {
    if (playerHistory.find(playerName) != playerHistory.end()) {
        statusMessage.setString("Welcome back, " + playerName + "!");
        //statusMessage.setFillColor(sf::Color::Green);
    }
    else {
        statusMessage.setString("Flappy Bird World welcomes you!");
        //statusMessage.setFillColor(sf::Color::Green);
        playerHistory[playerName] = { "High Score: 0", "Games Played: 0" };
        savePlayerHistory(playerName, playerHistory[playerName]);
        //statusMessage.setCharacterSize(18);
        //statusMessage.setOutlineColor(sf::Color::Blue);
        statusMessage.setOutlineThickness(0);
        statusMessage.setPosition(15, 400);

    }
    loggedIn = true;

    // Update previous records immediately upon login
    if (!playerName.empty() && playerHistory.find(playerName) != playerHistory.end()) {
        std::string records;
        const auto& history = playerHistory[playerName];
        for (const auto& record : history) {
            records += record + "\n";
        }
        previousRecords.setString(records);
    }
}

void MainMenu::loadPlayerHistory()
{
    std::ifstream inputFile("assets/files/player_history.txt");
    if (inputFile)
    {
        std::string line;
        while (std::getline(inputFile, line))
        {
            size_t pos = line.find(':');
            if (pos != std::string::npos)
            {
                std::string player = line.substr(0, pos);
                std::string historyStr = line.substr(pos + 1);
                std::vector<std::string> history;
                size_t start = 0, end;
                while ((end = historyStr.find(',', start)) != std::string::npos)
                {
                    history.push_back(historyStr.substr(start, end - start));
                    start = end + 1;
                }
                history.push_back(historyStr.substr(start));
                playerHistory[player] = history;
            }
        }
    }
}

void MainMenu::savePlayerHistory(const std::string& playerKey, const std::vector<std::string>& history) {
    playerHistory[playerKey] = history; // Update the in-memory history

    // Rewrite the entire player history file
    std::ofstream outputFile("assets/files/player_history.txt");
    if (outputFile) {
        for (const auto& pair : playerHistory)
        {
            const std::string& key = pair.first;
            const std::vector<std::string>& history = pair.second;
            outputFile << key << ":";

            for (size_t i = 0; i < history.size(); ++i)
            {
                outputFile << history[i];

                if (i != history.size() - 1)
                {
                    outputFile << ",";
                }
            }
            outputFile << "\n";
        }
    }
}

std::string MainMenu::getPlayerName() const {
    return playerName;
}

void MainMenu::startGame() {
    std::cout << "Starting game for player: " << playerName << std::endl;
    // Logic to start the game should go here.
    // This could involve transitioning to a different game state or screen.
    window.close(); // Assuming the main game loop will be started from the main function or another class
}


//saving score things
std::vector<std::string> MainMenu::getPlayerHistory(const std::string& playerKey) const
{
    auto it = playerHistory.find(playerKey);
    if (it != playerHistory.end()) {
        return it->second;
    }
    return {};
}


/*void MainMenu::updatePlayerStats(int newScore)
{
    if (playerHistory.find(playerName) != playerHistory.end()) {
        auto& history = playerHistory[playerName];
        int highScore = std::stoi(history[0].substr(history[0].find(": ") + 2));
        int gamesPlayed = std::stoi(history[1].substr(history[1].find(": ") + 2));

        // Debug output
        std::cout << "Current High Score: " << highScore << std::endl;
        std::cout << "New Score: " << newScore << std::endl;

        // Update high score if the new score is higher
        if (newScore > highScore) {
            highScore = newScore;
            history[0] = "High Score: " + std::to_string(highScore);

            // Debug output to confirm high score update
            std::cout << "Updated High Score: " << highScore << std::endl;

        }

        // Increment the number of games played
        gamesPlayed++;
        history[1] = "Games Played: " + std::to_string(gamesPlayed);

        // Save the updated history
        savePlayerHistory(playerName, history);
    }*/
    //}