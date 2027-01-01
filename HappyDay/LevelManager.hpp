#pragma once
#include <string>
#include "Level.hpp"
#include "LevelData.hpp"

namespace HappyDay::Level
{
	class LevelManager {
	public:
		LevelManager();

		void LoadLevel(size_t levelIndex);
		void UnloadLevel();
		Level& GetCurrentLevel() { return currentLevel; }
		const Level& GetCurrentLevel() const { return currentLevel; }
		void UpdateTiles(float deltaTime);
		void UpdateEnemies(float deltaTime);
		void Draw() const;

	private:
		Level currentLevel;
	};
}