#pragma once
#include <SFML/Graphics.hpp>

namespace Ryzharto_ArcanoidGame
{
	class GameObject
	{
	public:
		GameObject(const std::string& texturePath, const sf::Vector2f position, float width, float height);
		virtual ~GameObject() = default;

		virtual void Update(float timeDelta) = 0;
		virtual void Draw(sf::RenderWindow& window);

		sf::FloatRect GetRect() const { return sprite.getGlobalBounds(); }
		const sf::Vector2f& GetPosition() const { return sprite.getPosition(); }

	protected:
		sf::Sprite sprite;
		sf::Texture texture;
	};
}