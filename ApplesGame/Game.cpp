#include "Game.h"
#include <cassert>

namespace ApplesGame
{

	void SortLeaderboard(std::vector<Record>& leaderboard)
	{
		for (int i=0; i < leaderboard.size() - 1; i++)
		{
			for (int j = 0; j < leaderboard.size() - i - 1; j++)
			{
				if (leaderboard[j].score < leaderboard[j + 1].score)
				{
					std::swap(leaderboard[j], leaderboard[j + 1]);
				}
			}
		}
	}

	std::string BuildLeaderboardText(const std::vector<Record>& leaderboard)
	{
		std::string text = "===== LEADERBOARD =====\n";

		for (int i = 0; i < leaderboard.size(); i++)
		{
			text += std::to_string(i + 1) + ". ";
			text += leaderboard[i].name;
			text += " ..... ";
			text += std::to_string(leaderboard[i].score);
			text += "\n";
		}
		text += "=======================\n";

		return text;
	}

	void RestartGame(Game& game)
	{

		game.leaderboardAdded = false;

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

		game.scoreText.setFont(game.font);
		game.scoreText.setCharacterSize(24);
		game.scoreText.setFillColor(sf::Color::Green);
		game.scoreText.setPosition(10.f, 10.f);

		game.controlsText.setFont(game.font);
		game.controlsText.setCharacterSize(18);
		game.controlsText.setFillColor(sf::Color::Green);
		game.controlsText.setPosition(10.f, 40.f);
		game.controlsText.setString(
			"Arrows - move\n"
			"1 - 20 apples + speed\n"
			"2 - 20 apples\n"
			"3 - 50 apples + speed\n"
			"4 - random apples"
		);

		game.appleEatSound.setBuffer(game.appleEatBuffer);
		game.deathSound.setBuffer(game.deathBuffer);


		game.leaderboardText.setFont(game.font);
		game.leaderboardText.setCharacterSize(24);
		game.leaderboardText.setFillColor(sf::Color::White);
		game.leaderboardText.setPosition(100.f, 250.f);
		game.leaderboard["Alice"] = 100;
		game.leaderboard["Bob"] = 85;
		game.leaderboard["Carol"] = 60;
		game.leaderboard["Dave"] = 40;


		game.gameOverText.setFont(game.font);
		game.gameOverText.setCharacterSize(48);
		game.gameOverText.setFillColor(sf::Color::Red);
		game.gameOverText.setString("GAME OVER");

		game.restartText.setFont(game.font);
		game.restartText.setCharacterSize(24);
		game.restartText.setFillColor(sf::Color::Yellow);
		game.restartText.setString("Press R to Restart");
		game.restartText.setPosition(300.f, 500.f);



		// screen center
		game.gameOverText.setPosition(SCREEN_WIDTH / 2.f - 150.f, SCREEN_HEIGHT / 2.f - 100.f);

		game.leaderboardText.setPosition(SCREEN_WIDTH / 2.f - 150.f, SCREEN_HEIGHT / 2.f - 5.f);

		RestartGame(game);

	}

	void UpdateGame(Game& game, float deltaTime)
	{
		// Update game state

		if (game.isGameOver)
		{
			if (game.leaderboardAdded == false)
			{
				game.leaderboard["Player"] = game.numEatenApples;
				game.leaderboardAdded = true;
			}

			if (sf::Keyboard::isKeyPressed(sf::Keyboard::R))
			{
				RestartGame(game);
			}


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

		}

		// Find player collision with apples
		for (int i = 0; i < game.numApples; ++i)
		{

			if (IsCirclesCollide(game.player.position, PLAYER_SIZE / 2.f, game.apples[i].position, APPLE_SIZE / 2.f))
			{

				++game.numEatenApples;
				game.appleEatSound.play();

				if (game.gameMode & Acceleration)
				{
					game.player.speed += ACCELERATION;
				}

				if (game.gameMode & InfiniteApples)
				{
					game.apples[i].position = GetRandomPositionInScreen(SCREEN_WIDTH, SCREEN_HEIGHT);
					game.apples[i].sprite.setPosition(game.apples[i].position.x, game.apples[i].position.y);
				}
				else 
				{
					game.apples[i].position = { -100.f, -100.f };
					game.apples[i].sprite.setPosition(-100.f, -100.f); // delete apple from scene
				}

				if ((game.gameMode & LimitedApples) && game.numEatenApples >= game.numApples)
				{
					game.isGameOver = true;
				}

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
			std::vector<Record> records;

			for (auto& pair : game.leaderboard)
			{
				Record r;
				r.name = pair.first;
				r.score = pair.second;

				records.push_back(r);
			}

			SortLeaderboard(records);

			if (records.size() > 5)
			{
				records.resize(5);

			}
			game.leaderboardText.setString(BuildLeaderboardText(records));

			window.draw(game.gameOverText);
			window.draw(game.leaderboardText);
			window.draw(game.restartText);
		}
		
	}

	void DeinitializeGame(Game& game)
	{
		delete[] game.apples;
		game.apples = nullptr;
	}

}

