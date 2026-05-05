# Flappy Bird Clone 🐦

An interactive, 2D side-scrolling game developed in C++ using the Simple and Fast Multimedia Library (SFML)[cite: 6]. The main objective of the game is to navigate a flying bird through a continuous sequence of pipe obstacles without colliding[cite: 6]. 

## 🎓 Academic Context
This application was developed as the **Object Oriented Programming Project** for the **BSCS 2B** class at **Bahria University Islamabad, Pakistan**[cite: 6].

* **Instructor:** Erum Ashraf[cite: 6]
* **Developers:** 
  * Hunaina Ayaz (01-134232-195)[cite: 6]
  * Abdul Rafeh Bin Ahmed (01-134232-007)[cite: 6]
  * Syed Muhammad Hamza Sultan (01-134232-178)[cite: 6]

## ✨ Key Features
* **Bird Movement:** Players use the keyboard (Space bar) to make the bird flap its wings and fly[cite: 6].
* **Pipe Generation:** The game regularly generates pipes to create a challenging obstacle course[cite: 6].
* **Collision Detection:** Integrated physics detect collisions between the bird and the pipes or the ground, ending the game upon impact[cite: 6].
* **Score Tracking:** Tracks and displays the player's score in real-time based on the number of pipes successfully passed[cite: 6].
* **Restart Mechanism:** Players can easily restart the game after a collision by clicking a button[cite: 6].

## 🏗️ Core Architecture (OOP)
The project utilizes Object-Oriented principles, divided into core classes:
* **`Bird` Class:** Manages the bird's initial position, texture loading, gravity implementation, and the flapping mechanics (upward thrust)[cite: 6].
* **`Game` Class:** Acts as the central controller. It creates the game window, loads assets, handles the main game loop (events, updates, renders), and manages score tracking[cite: 6].
* **`MainMenu` Class:** Handles the UI for the start screen, including text setup, positioning, and mouse click event handling to start the game[cite: 6].
* **`Pipes` Class:** Initializes pipe positions, loads textures, manages the movement of pipes to the left, and resets off-screen pipes to create an infinite loop with randomized gap heights[cite: 6].

## 🛠️ Technologies Used
* **Language:** C++[cite: 6]
* **Library:** SFML (Simple and Fast Multimedia Library)[cite: 6]

## 🚀 How to Run the Project
1. Ensure you have a C++ compiler and the SFML library configured on your system.
2. Clone this repository to your local machine.
3. Open the project folder in your IDE (e.g., Visual Studio or VS Code).
4. Ensure the SFML include and library paths are correctly linked in your project settings.
5. Build and run the project.