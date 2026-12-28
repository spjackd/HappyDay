#pragma once
#include <span>
#include <vector>
#include "Tile.hpp"

namespace HappyDay::Level
{
	class Level {
	private:
		std::vector<Tile> tiles;
		Vector2 playerStart{};
		Vector2 mapSize{};
	public:
		Level() = default;
		Level(std::span<const std::string_view> tileData);
		std::span<Tile> GetTiles() { return tiles; }
		std::span<const Tile> GetTiles() const { return tiles; }
		Vector2 GetPlayerStart() const { return playerStart; }
		Vector2 GetMapSize() const { return mapSize; }
	};
}