#include "Application.h"
#include <cstdlib>

namespace Ryzharto_ArcanoidGame
{
	Application& Application::Instance()
	{
		static Application instance;
		return instance;
	}

	Application::Application() : window(sf::VideoMode(SCREEN_WIDTH, SCREEN_HEIGHT), GAME_NAME)
	{
		// Инициализируем ГПСЧ
		unsigned int seed = (unsigned int)time(nullptr); // Задаем seed при помощи текущего времени
		srand(seed);

		//EnableConsole();
	}

	void Application::Run()
	{
		// Инициализируем счетчик времени
		sf::Clock gameClock;

		// Main loop, основной цикл
		while (window.isOpen())
		{
			// Расчет разницы во времени, отвязываем выполнение логики от скорости ПК
			float startTime = gameClock.getElapsedTime().asSeconds();

			game.HandleWindowEvents(window);
			
			if (!window.isOpen())
			{
				break;
			}

			/* Drawing a game */

			if (game.Update(TIME_PER_FRAME))
			{
				// Draw everything here
				// Clear the window first
				window.clear();

				game.Draw(window);

				// End the current frame, display window contents on screen
				window.display();
			}
			else
			{
				window.close();
			}

			float endTime = gameClock.getElapsedTime().asSeconds();
			float deltaTime = endTime - startTime;
			if (deltaTime < TIME_PER_FRAME)
			{
				sf::sleep(sf::seconds(TIME_PER_FRAME - deltaTime));
			}
		}
	}
}