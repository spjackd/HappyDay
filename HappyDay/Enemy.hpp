#pragma once
#include "Entity.hpp"

namespace HappyDay
{
	class Enemy : public Entity
	{
	private:
		float direction = 1.0f; // 1.0f for right, -1.0f for left
		float mapWidth{};
		void OnWallHit([[maybe_unused]] Level::Tile& tile) override
		{
			direction *= -1.0f; // Reverse direction on wall hit
		}

	public:
		using Entity::Entity;
		Enemy(Vector2 pos, float mapWidth, float direction = 1.0f, Color color = RED) : Entity(pos, Config::Enemy::WIDTH, Config::Enemy::HEIGHT, color), direction(direction), mapWidth(mapWidth) { SetPosition(pos); SetSpeed(Config::Enemy::SPEED); }
		Rectangle GetBounds() const override { return { GetPosition().x + Config::Enemy::OFFSET_X, GetPosition().y, Config::Enemy::WIDTH - Config::Enemy::OFFSET_X * 2, Config::Enemy::HEIGHT }; }
		void Update(float deltaTime, std::span<Level::Tile> level) override;
	};
}
