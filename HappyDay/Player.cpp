#include "Player.hpp"
#include "GameConfig.hpp"

namespace HappyDay
{
	namespace {
		void TriggerColumn(std::span<Level::Tile> tiles, Level::Tile& start)
		{
			Level::Tile* current = &start;
			while (current)
			{
				current->triggered = true;
				Level::Tile* next = nullptr;

				for (auto& tile : tiles)
				{
					if (tile.active && !tile.triggered && tile.type == Level::TileType::Sliding
						&& tile.bounds.x == current->bounds.x
						&& tile.bounds.y == current->bounds.y + current->bounds.height)
					{
						next = &tile;
						break;
					}
				}
				current = next;
			}
		}
	}

	void Player::Update(float deltaTime, std::span<Level::Tile> level)
	{

		// 점프 처리
		if (IsKeyDown(KEY_SPACE) && isGrounded)
		{
			Jump(Config::Entity::JUMP_FORCE);
		}

		if (isGrounded) coyoteTimer.Start();
		else            coyoteTimer.Update(deltaTime);

		if (IsKeyDown(KEY_SPACE) && coyoteTimer.IsRunning())
		{
			Jump(Config::Entity::JUMP_FORCE);
			coyoteTimer.Stop();
		}

		// 좌우 이동 처리
		if (IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A))
		{
			velocityX = -GetSpeed(); // 왼쪽 이동
		}
		else if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D))
		{
			velocityX = GetSpeed(); // 오른쪽 이동
		}
		else velocityX = 0; // 이동하지 않을 때 속도 초기화



		const Rectangle body = GetBounds();
		const Rectangle sensor{ body.x, body.y + body.height, body.width, 10.0f };
		// 슬라이딩 블럭을 밟기 직전에
		for (auto& tile : level)
		{
			if (!tile.triggered && tile.active && tile.type == Level::TileType::Sliding
				&& CheckCollisionRecs(sensor, tile.bounds))
			{
				TriggerColumn(level, tile);
			}
		}

		Entity::Update(deltaTime, level);
	}
}
