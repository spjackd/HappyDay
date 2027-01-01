#pragma once
#include <span>
#include <vector>
#include <optional>
#include "Tile.hpp"
#include "Enemy.hpp"

namespace HappyDay::Level
{
	class Level {
	private:
		std::vector<Tile> tiles;
		std::vector<Enemy> enemies{ Enemy({ 118, 405 }) };
		std::optional<Vector2> playerStart{};
		std::optional<Vector2> goal{};
		Vector2 mapSize{};
	public:
		Level() = default;
		Level(std::span<const std::string_view> tileData);

		std::span<Tile> GetTiles() { return tiles; }
		std::span<const Tile> GetTiles() const { return tiles; }
		std::vector<Enemy>& GetEnemies() { return enemies; }
		std::span<const Enemy> GetEnemies() const { return enemies; }
		std::optional<Vector2> GetPlayerStart() const { return playerStart; }
		std::optional<Vector2> GetGoal() const { return goal; }
		Vector2 GetMapSize() const { return mapSize; }
	};
}