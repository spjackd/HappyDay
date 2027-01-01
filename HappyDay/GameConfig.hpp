#pragma once

namespace HappyDay::Config
{
	inline constexpr int SCREEN_WIDTH = 800;
	inline constexpr int SCREEN_HEIGHT = 600;
	inline constexpr int TARGET_FPS = 240;

	namespace Entity
	{

		inline constexpr float GRAVITY = 1800.0f;
		inline constexpr float JUMP_FORCE = 800.0f;
	}

	namespace Player
	{
		inline constexpr float WIDTH = 35.0f;
		inline constexpr float HEIGHT = 45.0f;
		inline constexpr float OFFSET_X = 3.f;
		inline constexpr float OFFSET_Y = .5f;
		inline constexpr bool ALLOW_COYOTE_TIME = true;
	}

	namespace Enemy
	{
		inline constexpr float WIDTH = 25.0f;
		inline constexpr float HEIGHT = 35.0f;
		inline constexpr float OFFSET_X = 3.f;
		inline constexpr float OFFSET_Y = .5f;
		inline constexpr float SPEED = 180.0f;
	}
}
