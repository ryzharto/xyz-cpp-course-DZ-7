#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include "GameStateData.h"
#include "Platform.h"
#include "Ball.h"
#include "Block.h"

namespace Ryzharto_ArcanoidGame
{
	class Game;
	class Block;

	class GameStatePlayingData : public GameStateData
	{
	public:
		void Init() override;
		void HandleWindowEvent(const sf::Event& event) override;
		void Update(float timeDelta) override;
		void Draw(sf::RenderWindow& window) override;

	private:
		void CreateBlocks();
		void GetBallInverse(const sf::Vector2f& ballPos, const sf::FloatRect& blockRect, bool& needInverseDirX, bool& needInverseDirY);

		// Resources
		sf::Font font;
		sf::SoundBuffer gameOverSoundBuffer;
		sf::SoundBuffer gameWinSoundBuffer;

		// Game data
		std::vector<std::shared_ptr<GameObject>> gameObjects;
		std::vector<std::shared_ptr<Block>> blocks;

		// UI data
		int score = 0;
		sf::Text scoreText;
		sf::Text inputHintText;
		sf::Sprite background;
		sf::Texture backgroundTexture;

		// Sounds
		sf::Sound gameOverSound;
		sf::Sound gameWinSound;
	};
}