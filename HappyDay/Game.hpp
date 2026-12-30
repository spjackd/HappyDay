#pragma once
#include "Player.hpp"
#include "LevelManager.hpp"
#include "Timer.hpp"

namespace HappyDay
{
	class Game
	{
	private:
		Player player;
		Level::LevelManager levelManager;
		Camera2D camera{};
		float playTime{};
		size_t levelIndex{};
		int tryCount{};
		Timer restartTimer{ 1.0f, [this]() { RestartLevel(); ++tryCount; } };


		void Update();
		void Draw() const;
		void RestartLevel();
	public:
		Game();
		~Game();
		void Run();

	};
}
