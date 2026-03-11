#include "GameStatePlaying.h"
#include "Application.h"
#include "Game.h"
#include "Text.h"
#include "Sprite.h"
#include <assert.h>
#include <sstream>

namespace Ryzharto_ArcanoidGame
{
	void GameStatePlayingData::Init()
	{
		// Init game resources (terminate if error)
		assert(font.loadFromFile(RESOURCES_PATH + "Fonts/Roboto-Regular.ttf"));
		assert(gameOverSoundBuffer.loadFromFile(RESOURCES_PATH + "Death.wav"));
		assert(gameWinSoundBuffer.loadFromFile(RESOURCES_PATH + "tada-fanfare.wav"));
		assert(backgroundTexture.loadFromFile(RESOURCES_PATH + "CatsEye_Nebula.jpg"));

		// Init background
		InitSprite(background, SCREEN_WIDTH, SCREEN_HEIGHT, backgroundTexture);
		background.setPosition(SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2);

		scoreText.setFont(font);
		scoreText.setCharacterSize(24);
		scoreText.setFillColor(sf::Color::Yellow);

		inputHintText.setFont(font);
		inputHintText.setCharacterSize(24);
		inputHintText.setFillColor(sf::Color::White);
		inputHintText.setString("Use arrow keys to move, ESC to pause");
		inputHintText.setOrigin(GetTextOrigin(inputHintText, { 1.f, 0.f }));

		// Init game objects
		gameObjects.emplace_back(std::make_shared<Platform>(sf::Vector2f({ SCREEN_WIDTH / 2.f, SCREEN_HEIGHT - PLATFORM_HEIGHT / 2.f })));
		gameObjects.emplace_back(std::make_shared<Ball>(sf::Vector2f({ SCREEN_WIDTH / 2.f, SCREEN_HEIGHT - PLATFORM_HEIGHT - BALL_SIZE * 2.f })));
		
		score = 0;

		CreateBlocks();

		// Init Sounds
		gameOverSound.setBuffer(gameOverSoundBuffer);
	}

	void GameStatePlayingData::HandleWindowEvent(const sf::Event& event)
	{
		if (event.type == sf::Event::KeyPressed)
		{
			if (event.key.code == sf::Keyboard::Escape)
			{
				Application::Instance().GetGame().PushState(GameStateType::ExitDialog, false);
			}
		}
	}

	void GameStatePlayingData::Update(float timeDelta)
	{
		static auto updateFunctor = [timeDelta](auto obj) { obj->Update(timeDelta); };

		std::for_each(gameObjects.begin(), gameObjects.end(), updateFunctor);
		std::for_each(blocks.begin(), blocks.end(), updateFunctor);

		std::shared_ptr<Platform> platform = std::dynamic_pointer_cast<Platform>(gameObjects[0]);
		std::shared_ptr<Ball> ball = std::dynamic_pointer_cast<Ball>(gameObjects[1]);

		// Check platform collision with ball
		auto isCollision = platform->CheckCollision(ball);

		// Blocks collision logic
		bool needInverseDirX = false;
		bool needInverseDirY = false;

		bool hasBrokeOneBlock = false;

		blocks.erase(
			std::remove_if(blocks.begin(), blocks.end(),
				[ball, &hasBrokeOneBlock, &needInverseDirX, &needInverseDirY, this](auto block)
				{
					// ѕровер€ем, столкнулс€ ли текущий блок с м€чом
					bool collides = block->CheckCollision(ball);

					// ≈сли столкновение произошло и это первый такой блок в этом кадре,
					// вычисл€ем изменение направлени€ м€ча
					if (collides && !hasBrokeOneBlock)
					{
						score++;
						hasBrokeOneBlock = true;
						const auto ballPos = ball->GetPosition();
						const auto blockRect = block->GetRect();
						GetBallInverse(ballPos, blockRect, needInverseDirX, needInverseDirY);
					}
					// ¬озвращаем true дл€ удалени€ всех блоков, с которыми столкнулс€ м€ч
					return collides;
				}),
			blocks.end()
		);

		if (needInverseDirX)
		{
			ball->InvertDirectionX();
		}
		if (needInverseDirY)
		{
			ball->InvertDirectionY();
		}

		// Game won condition
		const bool isGameWin = blocks.empty();
		// GameOver condition
		const bool isGameFinished = !isCollision && ball->GetPosition().y > platform->GetRect().top;

		// Game won state
		if (isGameWin)
		{
			gameWinSound.play();

			Game& game = Application::Instance().GetGame();

			// Find player in records table and update his score
			game.UpdateRecord(PLAYER_NAME, score);
			game.PushState(GameStateType::GameWin, false);
		}
		// GameOver state
		else if (isGameFinished)
		{
			gameOverSound.play();

			Game& game = Application::Instance().GetGame();

			// Find player in records table and update his score
			game.UpdateRecord(PLAYER_NAME, score);
			game.PushState(GameStateType::GameOver, false);
		}
	}

	void GameStatePlayingData::CreateBlocks()
	{
		int row =  0;
		for (; row < BLOCK_ROWS; ++row)
		{
			for (int col = 0; col < BLOCKS_IN_ROW; col++)
			{
				blocks.emplace_back(std::make_shared<Block>(sf::Vector2f({ BLOCK_SPACING + BLOCK_WIDTH / 2.f + col * (BLOCK_WIDTH + BLOCK_SPACING), 100.f + row * BLOCK_HEIGHT })));
			}
		}
	}

	void GameStatePlayingData::Draw(sf::RenderWindow& window)
	{
		// Draw background
		window.draw(background);

		static auto drawFunc = [&window](auto block) { block->Draw(window); };
		// Draw game objects
		std::for_each(gameObjects.begin(), gameObjects.end(), drawFunc);
		std::for_each(blocks.begin(), blocks.end(), drawFunc);

		scoreText.setOrigin(GetTextOrigin(scoreText, { 0.f, 0.f }));
		scoreText.setPosition(10.f, 10.f);
		window.draw(scoreText);

		sf::Vector2f viewSize = window.getView().getSize();
		inputHintText.setPosition(viewSize.x - 10.f, 10.f);
		window.draw(inputHintText);
	}

	void GameStatePlayingData::GetBallInverse(const sf::Vector2f& ballPos, const sf::FloatRect& blockRect, bool& needInverseDirX, bool& needInverseDirY) {

		if (ballPos.y > blockRect.top + blockRect.height)
		{
			needInverseDirY = true;
		}
		if (ballPos.x < blockRect.left)
		{
			needInverseDirX = true;
		}
		if (ballPos.x > blockRect.left + blockRect.width)
		{
			needInverseDirX = true;
		}
	}
}