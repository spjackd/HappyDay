#pragma once
#include "Entity.hpp"

namespace HappyDay
{
	class Player : public Entity {
	private:
		void OnHeadHit(Level::Tile& tile) override {
			if (tile.type == Level::TileType::Hidden) tile.type = Level::TileType::Ground; // 숨겨진 타일을 일반 타일로 변경	
		}
		void OnLand(Level::Tile& tile) override {
			if (tile.type == Level::TileType::Falling) tile.triggered = true;
		}
	public:
		using Entity::Entity;
		Player() : Entity({ 0.0f, 0.0f }, Config::Player::WIDTH, Config::Player::HEIGHT, BLUE) {}
		Rectangle GetBounds() const override { return { GetPosition().x + Config::Player::OFFSET_X, GetPosition().y, Config::Player::WIDTH - Config::Player::OFFSET_X * 2, Config::Player::HEIGHT }; }
		void Update(float deltaTime, std::span<Level::Tile> level) override;
	};
}
