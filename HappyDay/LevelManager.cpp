#include "LevelManager.hpp"
#include <iostream>

namespace HappyDay::Level
{
	LevelManager::LevelManager()
	{}

	void LevelManager::LoadLevel(std::string_view levelName)
	{
		if (levelName == "LEVEL_1")
		{
			currentLevel = Level(LEVEL_1);
		}
		else
		{
			throw std::runtime_error("Unknown level name.");
		}
	}

	void LevelManager::UnloadLevel()
	{
		// 현재 레벨을 초기화하거나 다른 레벨로 전환할 때 필요한 작업 수행
	}

	void LevelManager::Update(float deltaTime)
	{
		for (auto& tile : currentLevel.GetTiles())
		{
			if (!tile.active || !tile.triggered) continue;
			tile.timer += deltaTime;
			if (tile.timer >= .3f) tile.active = false;

			if (tile.type == TileType::Sliding)
			{
				SlidingTile& slidingTile = static_cast<SlidingTile&>(tile);
				switch (slidingTile.direction)
				{
				case Direction::Left:
					slidingTile.bounds.x -= 100.0f * deltaTime; // 왼쪽으로 이동
					break;
				case Direction::Right:
					slidingTile.bounds.x += 100.0f * deltaTime; // 오른쪽으로 이동
					break;
				default:
					break;
				}
			}
		}
	}// 현재 레벨의 업데이트 로직 수행


	void LevelManager::Draw() const
	{
		// 현재 레벨의 그리기 로직 수행
		for (auto& tile : currentLevel.GetTiles())
		{
			if (tile.active)
			{
				switch (tile.type)
				{
				case TileType::Ground:
					DrawRectangleRec(tile.bounds, GRAY);
					break;
				case TileType::Falling:
					if (!tile.triggered)
						DrawRectangleRec(tile.bounds, ORANGE);
					else
						DrawRectangleRec(tile.bounds, YELLOW);
					break;
				case TileType::Hidden:
					// 숨겨진 타일은 그리지 않음
					break;
				case TileType::Spike:
					DrawTriangle(
						{ tile.bounds.x, tile.bounds.y + tile.bounds.height },
						{ tile.bounds.x + tile.bounds.width, tile.bounds.y + tile.bounds.height },
						{ tile.bounds.x + tile.bounds.width / 2, tile.bounds.y },
						RED);
					break;
				case TileType::NoCollision:
					DrawRectangleRec(tile.bounds, GRAY);
					break;
				default:
					break;
				}
			}
		}
	}


}
