// ©2023, XYZ School. All rights reserved.
// Authored by Aleksandr Rybalka (polterageist@gmail.com)

#include <SFML/Graphics.hpp>
#include "Constants.h"
#include "Game.h"


int main()
{
	using namespace ApplesGame;
	int seed = (int)time(nullptr);
	srand(seed);

	// Init window
	sf::RenderWindow window(sf::VideoMode(SCREEN_WIDTH, SCREEN_HEIGHT), "Apples game!");

	// Game initialization
	Game game;
	InitGame(game);


	sf::Clock gameClock;
	float lastTime = gameClock.getElapsedTime().asSeconds();

	// Main loop
	while (window.isOpen())
	{
		// Calculate time delta
		float currentTime = gameClock.getElapsedTime().asSeconds();
		float deltaTime = currentTime - lastTime;
		lastTime = currentTime;

		// Read event
		sf::Event event;
		while (window.pollEvent(event))
		{
			if (event.type == sf::Event::Closed)
			{
				window.close();
			}
		    
			if (event.type == sf::Event::KeyPressed)
			{

		        if (event.key.code == sf::Keyboard::Num1)
			    {
				  game.numApples = 20;
				  game.gameMode = Acceleration | LimitedApples;

				  delete[] game.apples;
				  game.apples = new Apple[game.numApples];

				  RestartGame(game);
				}
			

		        if (event.key.code == sf::Keyboard::Num2)
		        {
			      game.numApples = 20;
			      game.gameMode = InfiniteApples;

			      delete[] game.apples;
			      game.apples = new Apple[game.numApples];

			      RestartGame(game);
		        }

		        if (event.key.code == sf::Keyboard::Num3)
		        {
			      game.numApples = 50;
			      game.gameMode = Acceleration | InfiniteApples;

			      delete[] game.apples;
			      game.apples = new Apple[game.numApples];

			      RestartGame(game);
		        }

		        if (event.key.code == sf::Keyboard::Num4)
		        {
			      game.numApples = rand() % 50 + 10;
			      game.gameMode = InfiniteApples;

			      delete[] game.apples;
			      game.apples = new Apple[game.numApples];

			      RestartGame(game);
		        }
			}
		}

	   UpdateGame(game, deltaTime);

		// Draw game
		window.clear();
		DrawGame(game, window);
		window.display();

	}


	// Deinitialization
  DeinitializeGame(game);

	return 0;
}
