#include "Entity.hpp"
#include "GameConfig.hpp"

namespace HappyDay
{
	namespace {
		bool IsSolidTile(const Level::Tile& tile)
		{
			return tile.active && (tile.type == Level::TileType::Ground || tile.type == Level::TileType::Falling);
		}
	}


	void Entity::Update(float deltaTime, std::span<Level::Tile> level)
	{
		// X축
		position.x += velocityX * deltaTime;
		for (auto& tile : level)
		{
			if (!IsSolidTile(tile)) continue;
			if (!CheckCollisionRecs({ position.x, position.y, 50, 50 }, tile.bounds)) continue;

			if (velocityX > 0)      position.x = tile.bounds.x - 50;
			else if (velocityX < 0) position.x = tile.bounds.x + tile.bounds.width;
			velocityX = 0;
		}

		// Y축
		velocityY += Config::Entity::GRAVITY * deltaTime;
		const float prevTop = position.y;        // position.y를 바꾸기 "전"에 저장
		position.y += velocityY * deltaTime;

		isGrounded = false;
		for (auto& tile : level)
		{
			if (tile.active && tile.type == Level::TileType::Hidden
				&& velocityY < 0 && prevTop >= tile.bounds.y + tile.bounds.height
				&& CheckCollisionRecs({ position.x, position.y, 50, 50 }, tile.bounds))
			{
				OnHeadHit(tile);
			}

			if (!IsSolidTile(tile)) continue;
			if (!CheckCollisionRecs({ position.x, position.y, 50, 50 }, tile.bounds)) continue;

			if (velocityY > 0)
			{
				position.y = tile.bounds.y - 50;
				isGrounded = true;
				OnLand(tile);
			}
			else if (velocityY < 0)
			{
				position.y = tile.bounds.y + tile.bounds.height;
			}
			velocityY = 0;
		}

		velocityX *= 0.9f;

	}
	void Entity::Draw() const
	{
		DrawRectangleRec({ position.x, position.y, 50, 50 }, BLUE);
	}
}