#pragma once
#include <SFML/Graphics.hpp>
#include "GameObject.h"
#include "Collidable.h"

namespace Ryzharto_ArcanoidGame
{
	class Ball;

	// Player data
	class Block : public GameObject, public Collidable
	{
	protected:
		void OnHit();
	public:
		Block(const sf::Vector2f position);
		virtual ~Block();
		void Update(float timeDelta) override;

		bool GetCollision(std::shared_ptr<Collidable> collidable) const override;

		const sf::Vector2f position;
		//const sf::Color& color = sf::Color::Magenta;

	private:
		
	};
}
