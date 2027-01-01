#include <algorithm>
#include "Enemy.hpp"

namespace HappyDay
{
	namespace Tile { bool IsSolidTile(const Level::Tile& tile); }

	void Enemy::Update(float deltaTime, std::span<Level::Tile> level)
	{
		// Implement enemy behavior here

		const Vector2 currentPos = GetPosition();
		const Rectangle bounds = GetBounds();
		if (bounds.x < 0.0f)
		{
			direction = 1.0f; // Change direction to right
		}
		else if (bounds.x + bounds.width > mapWidth)
		{
			direction = -1.0f; // Change direction to left
		}

		velocityX = GetSpeed() * direction;

		const Rectangle body = GetBounds();
		const Rectangle footProbe = {
			direction > 0.0f ? body.x + body.width + velocityX * deltaTime - 2.0f
										: body.x + velocityX * deltaTime,
											body.y + body.height,
												2.0f, 4.0f
		};
		const bool hasFloorAhead = std::any_of(level.begin(), level.end(),
			[&](const Level::Tile& tile) {
				return Tile::IsSolidTile(tile) && CheckCollisionRecs(footProbe, tile.bounds);
			});
		if (isGrounded && !hasFloorAhead)
		{
			direction *= -1.0f; // Change direction if no solid tile is detected under the enemy
			velocityX = GetSpeed() * direction; // Update velocity after changing direction
		}
		Entity::Update(deltaTime, level);
	}
}