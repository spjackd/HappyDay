#pragma once
#include <raylib.h>

namespace HappyDay::Level
{
	enum class TileType {
		Ground, Falling, Hidden, Block, Spike, Coin, PlayerStart, Goal, NoCollision, Sliding, HiddenSpike
	};

	enum class Direction {
		Up, Down, Left, Right
	};

	struct Tile {
		TileType type;
		Rectangle bounds;
		Direction direction{};
		float alpha = 1.0f; // 타일의 투명도
		float  timer = 0.0f; // Falling 타일의 타이머
		bool triggered = false; // Falling 타일이 플레이어에 의해 트리거되었는지 여부

		bool active = true;
	};

}
