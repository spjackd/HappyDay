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

		void Update();
		void Draw() const;
		void RestartLevel();
	public:
		Game();
		~Game();
		void Run();

	};
}
