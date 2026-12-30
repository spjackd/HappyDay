#pragma once
#include "Entity.hpp"

namespace HappyDay
{
	class Enemy : public Entity
	{
	public:
		using Entity::Entity;
		Rectangle GetBounds() const override { return { GetPosition().x + Config::Enemy::OFFSET_X, GetPosition().y, Config::Enemy::WIDTH - Config::Enemy::OFFSET_X * 2, Config::Enemy::HEIGHT }; }
		void Update(float deltaTime, std::span<Level::Tile> level) override;
	};
}
