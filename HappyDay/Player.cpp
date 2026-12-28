#include "Player.hpp"
#include "GameConfig.hpp"

namespace HappyDay
{

	void Player::Update(float deltaTime, std::span<Level::Tile> level)
	{

		// 점프 처리
		if (IsKeyDown(KEY_SPACE) && isGrounded)
		{
			Jump(Config::Entity::JUMP_FORCE);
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



		Entity::Update(deltaTime, level);
	}
}
