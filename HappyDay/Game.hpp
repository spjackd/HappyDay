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


		void GameClear();

		void Update();
		void Draw() const;
		void RestartLevel();

		/**
		 * @brief 플레이어와 적의 충돌을 확인합니다.
		 *
		 * 플레이어가 적과 충돌했을 때, 플레이어를 점프시키거나 사망 처리합니다.
		 * 만약 플레이어가 적을 위에서 밟으면 적을 삭제하고, 플레이어가 적과 옆쪽에서 충돌하면 플레이어를 사망 처리합니다.
		 * 이 때 true를 return하여 플레이어 사망 처리를 외부에서 할 수 있도록 합니다.
		 * @code
		 * bool hit = CheckEnemyCollision(deltaTime);
		 * @endcode
		 *
		 * @param deltaTime deltaTime
		 * @return 플레이어가 적과 옆쪽에서 충돌하면 true를 return, 충돌하지 않았으면 false를 return합니다.
		 */
		bool CheckEnemyCollision(float deltaTime);
	public:
		Game();
		~Game();
		void Run();

	};
}
