#include <stdexcept>
#include <string>
#include "Level.hpp"

namespace HappyDay::Level
{
	Level::Level(std::span<const std::string_view> tileData)
	{
		constexpr float TILE = 50.0f;

		for (size_t row = 0; row < tileData.size(); ++row)
		{
			if (tileData.size() != 12)
				throw std::runtime_error("Only 12 rows are allowed.");

			for (size_t col = 0; col < tileData[row].size(); ++col)
			{
				const Rectangle bounds{ col * TILE, row * TILE, TILE, TILE };

				switch (tileData[row][col])
				{
				case '.': break;
				case 'P': playerStart = { bounds.x, bounds.y }; break;
				case '#': tiles.push_back({ TileType::Ground, bounds }); break;
				case 'H': tiles.push_back({ TileType::Hidden, bounds }); break;
				case 'F': tiles.push_back({ TileType::Falling, bounds }); break;
				case 'S': tiles.push_back({ TileType::Spike, bounds }); break;
				case 'N': tiles.push_back({ TileType::NoCollision, bounds }); break;
				case 'L': tiles.push_back({ TileType::Sliding, bounds, Direction::Left }); break;
				case 'R': tiles.push_back({ TileType::Sliding, bounds, Direction::Right }); break;
				default:  throw std::runtime_error("Invalid tile type.");
				}
			}
		}

		if (!tileData.empty())
		{
			mapSize = { tileData[0].size() * TILE, tileData.size() * TILE };
		}
	}
}