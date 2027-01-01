#include "Enemy.hpp"

namespace HappyDay
{
	void Enemy::Update(float deltaTime, std::span<Level::Tile> level)
	{
		// Implement enemy behavior here
		velocityX = 180.0f * direction; // Move right at a constant speed

		if (GetPosition().x < 0.0f)
		{
			SetPosition({ 0.0f, GetPosition().y });
			direction = 1.0f; // Change direction to right
		}
		else if (GetPosition().x + Config::Enemy::WIDTH > Config::SCREEN_WIDTH)
		{
			SetPosition({ Config::SCREEN_WIDTH - Config::Enemy::WIDTH, GetPosition().y });
			direction = -1.0f; // Change direction to left
		}
		Entity::Update(deltaTime, level);
	}
}