#pragma once
#include <string>
#include "Level.hpp"
#include "LevelData.hpp"

namespace HappyDay::Level
{
	class LevelManager {
	public:
		LevelManager();

		void LoadLevel(std::string_view levelName);
		void UnloadLevel();
		Level& GetCurrentLevel() { return currentLevel; }
		const Level& GetCurrentLevel() const { return currentLevel; }
		void Update(float deltaTime);
		void Draw() const;

	private:
		Level currentLevel;
	};
}