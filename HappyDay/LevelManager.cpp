#include "LevelManager.hpp"
#include <iostream>

namespace HappyDay::Level
{
	LevelManager::LevelManager()
	{}

	void LevelManager::LoadLevel(size_t levelIndex)
	{
		if (levelIndex < LEVELS.size())
		{
			currentLevel = Level(LEVELS[levelIndex]);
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

	void LevelManager::UpdateEnemies(float deltaTime)
	{
		for (auto& enemy : currentLevel.GetEnemies())
		{
			enemy.Update(deltaTime, currentLevel.GetTiles());
		}


	}// 현재 레벨의 업데이트 로직 수행


	void LevelManager::UpdateTiles(float deltaTime)
	{
		for (auto& tile : currentLevel.GetTiles())
		{
			if (!tile.active || !tile.triggered) continue;

			if (tile.type == TileType::Falling)
			{
				tile.timer += deltaTime;
				if (tile.timer >= 0.15f) tile.active = false;
			}
			else if (tile.type == TileType::Sliding)
			{
				constexpr float SLIDE_TIME = 1.0f / 6.0f;
				const float dir = (tile.direction == Direction::Left) ? -1.0f : 1.0f;

				tile.timer += deltaTime;
				tile.bounds.x += dir * 300.0f * deltaTime;
				tile.alpha = 1.0f - tile.timer / SLIDE_TIME;   // 1 → 0

				if (tile.timer >= SLIDE_TIME) tile.active = false;
			}
			else if (tile.type == TileType::HiddenSpike)
			{
				tile.timer += deltaTime;
			}
		}
	}

	void LevelManager::Draw() const
	{
		// 현재 레벨의 그리기 로직 수행
		for (auto& tile : currentLevel.GetTiles())
		{
			if (tile.active)
			{
				switch (tile.type)
				{
				case TileType::Sliding:
					DrawRectangleRec(tile.bounds, Fade(GRAY, tile.alpha));
					break;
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
				case TileType::HiddenSpike:
					if (!tile.triggered) continue;
					DrawTriangle(
						{ tile.bounds.x, tile.bounds.y + tile.bounds.height },
						{ tile.bounds.x + tile.bounds.width, tile.bounds.y + tile.bounds.height },
						{ tile.bounds.x + tile.bounds.width / 2, tile.bounds.y },
						Fade(RED, std::min(tile.timer * 6.0f, 1.0f)));
					break;
				default:
					break;
				}
			}
		}

		for (const auto& enemy : currentLevel.GetEnemies())
		{
			enemy.Draw();
		}
	}


}
