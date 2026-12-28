#pragma once

namespace HappyDay::Config
{
	inline constexpr int SCREEN_WIDTH = 800;
	inline constexpr int SCREEN_HEIGHT = 600;

	namespace Entity
	{
		inline constexpr float GRAVITY = 1500.0f;
		inline constexpr float JUMP_FORCE = 600.0f;
	}

	namespace Player
	{
		inline constexpr float WIDTH = 50.0f;
		inline constexpr float HEIGHT = 50.0f;
	}
}
