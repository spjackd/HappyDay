#include "Entity.hpp"
#include "GameConfig.hpp"

namespace HappyDay
{
	namespace Tile {
		bool IsSolidTile(const Level::Tile& tile)
		{
			return tile.active && (tile.type == Level::TileType::Ground || tile.type == Level::TileType::Falling || tile.type == Level::TileType::Sliding);
		}
	}


	void Entity::Update(float deltaTime, std::span<Level::Tile> level)
	{
		// X축
		position.x += velocityX * deltaTime;

		const Rectangle body = GetBounds();
		const float offsetX = body.x - position.x; // body.x와 position.x의 차이 계산

		for (auto& tile : level)
		{
			if (!Tile::IsSolidTile(tile)) continue;
			if (!CheckCollisionRecs(GetBounds(), tile.bounds)) continue;

			if (velocityX > 0)
				position.x = tile.bounds.x - body.width - offsetX;
			else if (velocityX < 0)
				position.x = tile.bounds.x + tile.bounds.width - offsetX;
			velocityX = 0;
			OnWallHit(tile);
		}

		// Y축
		velocityY += Config::Entity::GRAVITY * deltaTime;
		const float prevTop = position.y;        // position.y를 바꾸기 "전"에 저장
		position.y += velocityY * deltaTime;

		const Rectangle moved(GetBounds()); // 보정 전 위치
		const float vy = velocityY;

		isGrounded = false;
		for (auto& tile : level)
		{
			if (!tile.active || !CheckCollisionRecs(moved, tile.bounds)) continue;

			if (tile.type == Level::TileType::Hidden && vy < 0
				&& prevTop >= tile.bounds.y + tile.bounds.height)
				OnHeadHit(tile);

			if (!Tile::IsSolidTile(tile)) continue;

			if (vy > 0)
			{
				position.y = std::min(position.y, tile.bounds.y - moved.height);
				isGrounded = true;
				OnLand(tile);
			}
			else if (vy < 0)
				position.y = std::max(position.y, tile.bounds.y + tile.bounds.height);

			velocityY = 0;
		}

	}
	void Entity::Draw() const
	{
		DrawRectangleRec({ position.x, position.y, width, height }, color);
	}
}