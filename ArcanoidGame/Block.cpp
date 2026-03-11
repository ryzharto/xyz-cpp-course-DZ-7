#include "Block.h"
#include "Ball.h"
#include "GameSettings.h"
#include "Sprite.h"
#include <assert.h>
#include <algorithm>
//#include "Debug.h"

namespace Ryzharto_ArcanoidGame
{
	Block::Block(const sf::Vector2f position) : GameObject(RESOURCES_PATH + "block.png", position, BLOCK_WIDTH, BLOCK_HEIGHT)
	{
		sf::Color color;
		color.r = rand() % 255;
		color.g = rand() % 255;
		color.b = rand() % 255;
		sprite.setColor(color);
	}

	Block::~Block()
	{

	}

	void Block::Update(float timeDelta)
	{

	}

	bool Block::GetCollision(std::shared_ptr<Collidable> collidable) const
	{
		auto gameObject = std::dynamic_pointer_cast<GameObject>(collidable);
		assert(gameObject);

		sf::FloatRect rect = gameObject->GetRect();
		rect.width *= 1.1;
		return GetRect().intersects(gameObject->GetRect());
	}

	void Block::OnHit()
	{
		
	}
}