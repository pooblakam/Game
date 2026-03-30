#include "Game.h"
#include <cassert>

namespace ApplesGame
{
	void RestartGame(Game& game)
	{
		game.gameMode = Acceleration | InfiniteApples;

		InitPlayer(game.player, game);

		// Init apples

		for (int i = 0; i <  game.numApples; ++i)

		{
			InitApple(game.apples[i], game);

		}

		// Init rocks
		for (int i = 0; i < NUM_ROCKS; ++i)
		{
			InitRock(game.rocks[i], game);
		}


		game.numEatenApples = 0;

		game.isGameOver = false;

	}

	void InitGame(Game& game)
	{
		assert(game.playerTexture.loadFromFile(RESOURCES_PATH + "\\Player.png"));
		assert(game.appleTexture.loadFromFile(RESOURCES_PATH + "\\Apple.png"));
		assert(game.rockTexture.loadFromFile(RESOURCES_PATH + "\\Rock.png"));
		assert(game.appleEatBuffer.loadFromFile(RESOURCES_PATH + "\\AppleEat.wav"));
		assert(game.deathBuffer.loadFromFile(RESOURCES_PATH + "\\Death.wav"));
		assert(game.font.loadFromFile(RESOURCES_PATH + "\\Roboto-Medium.ttf"));

		
		game.apples = new Apple[game.numApples];

		game.scoreText.setFont(game.font);
		game.scoreText.setCharacterSize(24);
		game.scoreText.setFillColor(sf::Color::Green);
		game.scoreText.setPosition(10.f, 10.f);

		game.controlsText.setFont(game.font);
		game.controlsText.setCharacterSize(18);
		game.controlsText.setFillColor(sf::Color::Green);
		game.controlsText.setString("Use arrows to move");
		game.controlsText.setPosition(10.f, 40.f);

		game.controlsText.setFont(game.font);
		game.controlsText.setCharacterSize(18);
		game.controlsText.setFillColor(sf::Color::Magenta);
		game.controlsText.setString("Game Mode \npush \n1 - 20 apples + speed\n2 - 20 apples\n3 - 50 apples + speed");
		game.controlsText.setPosition(10.f, 40.f);

		game.appleEatSound.setBuffer(game.appleEatBuffer);
		game.deathSound.setBuffer(game.deathBuffer);

		game.gameOverText.setFont(game.font);
		game.gameOverText.setCharacterSize(48);
		game.gameOverText.setFillColor(sf::Color::Red);
		game.gameOverText.setString("GAME OVER");



		// screen center
		game.gameOverText.setPosition(SCREEN_WIDTH / 2.f - 150.f, SCREEN_HEIGHT / 2.f - 50.f);



		RestartGame(game);

	}

	void UpdateGame(Game& game, float deltaTime)
	{
		//game mode
	
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num1))
		{
			game.numApples = 20;
			game.gameMode = Acceleration | LimitedApples;

			delete[] game.apples;
			game.apples = new Apple[game.numApples];

			RestartGame(game);
		}

		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num2))
		{
			game.numApples = 20;
			game.gameMode = 0;

			delete[] game.apples;
			game.apples = new Apple[game.numApples];

			RestartGame(game);
		}

		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num3))
		{
			game.numApples = 50;
			game.gameMode = Acceleration;

			delete[] game.apples;
			game.apples = new Apple[game.numApples];

			RestartGame(game);
		}

		// Update game state

		if (game.isGameOver)
		{
			return; // don't update
		}

		// Handle input
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right))
		{
			game.player.direction = PlayerDirection::Right;
		}
		else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up))
		{
			game.player.direction = PlayerDirection::Up;
		}
		else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left))
		{
			game.player.direction = PlayerDirection::Left;
		}
		else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down))
		{
			game.player.direction = PlayerDirection::Down;
		}

		if (game.gameMode & Acceleration)
		{
			game.player.speed += ACCELERATION * deltaTime;
		}
		

		// Update player state
		switch (game.player.direction)
		{
		case PlayerDirection::Right:
		{
			game.player.position.x += game.player.speed * deltaTime;
			break;
		}
		case PlayerDirection::Up:
		{
			game.player.position.y -= game.player.speed * deltaTime;
			break;
		}
		case PlayerDirection::Left:
		{
			game.player.position.x -= game.player.speed * deltaTime;
			break;
		}
		case PlayerDirection::Down:
		{
			game.player.position.y += game.player.speed * deltaTime;
			break;
		}
		}

		switch (game.player.direction)
		{
		case PlayerDirection::Right:
			game.player.sprite.setRotation(0.f);
			break;

		case PlayerDirection::Up:
			game.player.sprite.setRotation(270.f);
			break;

		case PlayerDirection::Left:
			game.player.sprite.setRotation(180.f);
			break;

		case PlayerDirection::Down:
			game.player.sprite.setRotation(90.f);
			break;
		}


		// Check screen borders collision
		
		if (game.player.position.x - PLAYER_SIZE / 2.f < 0.f ||
			game.player.position.x + PLAYER_SIZE / 2.f > SCREEN_WIDTH ||
			game.player.position.y - PLAYER_SIZE / 2.f < 0.f ||
			game.player.position.y + PLAYER_SIZE / 2.f > SCREEN_HEIGHT)
		{
			game.deathSound.play();
			game.isGameOver = true;
			return;

			// player reset
			game.player.position.x = SCREEN_WIDTH / 2.f;
			game.player.position.y = SCREEN_HEIGHT / 2.f;
			game.player.speed = INITIAL_SPEED;
			game.player.direction = PlayerDirection::Right;

			// apples reset
			for (int i = 0; i < NUM_APPLES; ++i)
			{
				game.apples[i].position = GetRandomPositionInScreen(SCREEN_WIDTH, SCREEN_HEIGHT);
				game.apples[i].sprite.setPosition(game.apples[i].position.x, game.apples[i].position.y);
			}

			game.numEatenApples = 0;

		}

		// Find player collision with apples
		for (int i = 0; i < game.numApples; ++i)
		{

			if (IsCirclesCollide(game.player.position, PLAYER_SIZE / 2.f, game.apples[i].position, APPLE_SIZE / 2.f))
			{


				game.apples[i].position = GetRandomPositionInScreen(SCREEN_WIDTH, SCREEN_HEIGHT);
				++game.numEatenApples;
				if ((game.gameMode & LimitedApples) && game.numEatenApples >= game.numApples)
				{
					game.isGameOver = true;
				}
				game.apples[i].sprite.setPosition(game.apples[i].position.x, game.apples[i].position.y);
				game.appleEatSound.play();

			}


		}

		// Check collisions for rocks
		for (int i = 0; i < NUM_ROCKS; ++i)
		{
			if (IsRectangleCollide(game.player.position, { PLAYER_SIZE, PLAYER_SIZE }, game.rocks[i].position, { ROCK_SIZE, ROCK_SIZE }))

			{
				game.deathSound.play();
				game.isGameOver = true;
				return;

				//Restart game
				game.player.position.x = SCREEN_WIDTH / 2.f;
				game.player.position.y = SCREEN_HEIGHT / 2.f;
				game.player.speed = INITIAL_SPEED;
				game.player.direction = PlayerDirection::Right;
				game.numEatenApples = 0;

				// Restart apples
				for (int j = 0; j < game.numApples; ++j)
				{
					game.apples[j].position = GetRandomPositionInScreen(SCREEN_WIDTH, SCREEN_HEIGHT);
					game.apples[j].sprite.setPosition(game.apples[j].position.x, game.apples[j].position.y);

				}

				// Restart rocks
				for (int j = 0; j < NUM_ROCKS; ++j)
				{
					game.rocks[j].position = GetRandomPositionInScreen(SCREEN_WIDTH, SCREEN_HEIGHT);
					game.rocks[j].sprite.setPosition(game.rocks[j].position.x, game.rocks[j].position.y);
				}

				break;
			}
		}
		game.scoreText.setString("Score:" + std::to_string(game.numEatenApples));
	}

	void DrawGame(Game& game, sf::RenderWindow& window)
	{
		DrawPlayer(game.player, window);
		for (int i = 0; i < game.numApples; ++i)
		{
			window.draw(game.apples[i].sprite);
		}
		for (int i = 0; i < NUM_ROCKS; ++i)
		{
			window.draw(game.rocks[i].sprite);
		}

		window.draw(game.scoreText);

		window.draw(game.controlsText);

		if (game.isGameOver)
		{
			window.draw(game.gameOverText);
		}
		
	}

	void DeinitializeGame(Game& game)
	{
		delete[] game.apples;
		game.apples = nullptr;
	}

}

