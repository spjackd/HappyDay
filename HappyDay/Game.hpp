#pragma once
#include "Player.hpp"
#include "LevelManager.hpp"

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

		float restartTimer = 0.0f;
		bool isRestartPending = false;

		void Update();
		void Draw() const;
		void RestartLevel();
	public:
		Game();
		~Game();
		void Run();

	};
}
