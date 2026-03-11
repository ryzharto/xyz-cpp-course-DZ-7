#include "Background.h"
#include "Sprite.h"
#include "GameSettings.h"
#include <assert.h>

namespace Ryzharto_ArcanoidGame
{
	// Функция инициализации игрока
	Background::Background(const sf::Vector2f position) : GameObject(RESOURCES_PATH + "grass_3.jpg", position, SCREEN_WIDTH, SCREEN_HEIGHT)
	{
		sprite.setPosition({ SCREEN_WIDTH / 2.f , SCREEN_HEIGHT / 2.f });
	}
}