#include <stdexcept>
#include <string>
#include "Level.hpp"

namespace HappyDay::Level
{
	Level::Level(std::span<const std::string_view> tileData)
	{
		constexpr float TILE = 50.0f;
		if (tileData.size() != 12)
			throw std::runtime_error("Only 12 rows are allowed.");

		if (!tileData.empty())
		{
			mapSize = { tileData[0].size() * TILE, tileData.size() * TILE };
		}

		const size_t expectedCols = tileData[0].size();
		for (size_t row = 0; row < tileData.size(); ++row)
		{
			if (tileData[row].size() != expectedCols)
				throw std::runtime_error("All rows must have the same number of columns.");

			for (size_t col = 0; col < tileData[row].size(); ++col)
			{
				const Rectangle bounds{ col * TILE, row * TILE, TILE, TILE };

				switch (tileData[row][col])
				{
				case '.': break;
				case 'P': playerStart = { bounds.x, bounds.y }; break;
				case 'G': goal = { bounds.x, bounds.y }; break;
				case '#': tiles.push_back({ TileType::Ground, bounds }); break;
				case 'H': tiles.push_back({ TileType::Hidden, bounds }); break;
				case 'F': tiles.push_back({ TileType::Falling, bounds }); break;
				case 'S': tiles.push_back({ TileType::Spike, bounds }); break;
				case 'N': tiles.push_back({ TileType::NoCollision, bounds }); break;
				case 'L': tiles.push_back({ TileType::Sliding, bounds, Direction::Left }); break;
				case 'R': tiles.push_back({ TileType::Sliding, bounds, Direction::Right }); break;
				case 's': tiles.push_back({ TileType::HiddenSpike, bounds }); break;
				case 'E': enemies.push_back({ { bounds.x, bounds.y }, mapSize.x, 1.0f }); break;
				case 'e': enemies.push_back({ { bounds.x, bounds.y }, mapSize.x, -1.0f }); break;
				default:  throw std::runtime_error("Invalid tile type.");
				}
			}
		}

		if (!playerStart.has_value())
			throw std::runtime_error("Player start position not defined.");

		if (!goal.has_value())
			throw std::runtime_error("Goal position not defined.");


	}
}