#pragma once
#include <SFML/Graphics.hpp>
#include "Constants.h"
#include "Math.h"
#include "Player.h"
#include "Apple.h"
#include "Rock.h"
#include <SFML/Audio.hpp>
#include <vector>
#include <string>
#include <unordered_map>

namespace ApplesGame
{
	// game mode
	enum GameMode
	{
		Acceleration = 1 << 0,
		InfiniteApples = 1 << 1,
		LimitedApples = 1 << 2
	};

	struct Record
	{
		std::string name;
		int score = 0;
	};

	struct Game
	{
		Player player;
		Apple* apples = nullptr;
		int numApples = 0;
		int gameMode = 0;
		Rock rocks[NUM_ROCKS];

		std::unordered_map<std::string, int> leaderboard;
		bool leaderboardAdded = false;
		sf::Text leaderboardText;

		sf::Text restartText;

		// Global game data
		int numEatenApples = 0;

		// Resources
		sf::Texture playerTexture;
		sf::Texture appleTexture;
		sf::Texture rockTexture;

		// Sounds 
		sf::SoundBuffer appleEatBuffer;
		sf::SoundBuffer deathBuffer;

		sf::Sound appleEatSound;
		sf::Sound deathSound;

		
		// Texture
		sf::Font font;
		sf::Text scoreText;
		sf::Text controlsText;

		bool isGameOver = false;
		sf::Text gameOverText;


	};

	void RestartGame(Game& game);
	void InitGame(Game& game);
	void UpdateGame(Game& game, float deltaTime);
	void DrawGame(Game& game, sf::RenderWindow& window);
	void DeinitializeGame(Game& game);
}


