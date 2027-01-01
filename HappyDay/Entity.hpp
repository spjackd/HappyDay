#pragma once
#include <raylib.h>
#include <span>
#include "Tile.hpp"
#include "GameConfig.hpp"

namespace HappyDay {
	class Entity {
	private:
		Vector2 position{};
		float speed{ 325.0f };
		bool canJump{};
		float width{ 50.0f }, height{ 50.0f };
		Color color{};

	protected:
		float velocityX{};
		float velocityY{};
		bool isGrounded{};

		virtual void OnHeadHit(Level::Tile&) {} // 머리가 천장에 부딪혔을 때 호출되는 함수
		virtual void OnLand(Level::Tile&) {} // 착지 시 호출되는 함수
		virtual void OnWallHit(Level::Tile&) {} // 벽에 부딪혔을 때 호출되는 함수


	public:
		Entity(Vector2 position, float width, float height, Color color = BLUE) : position(position), width(width), height(height), color(color) {}


		void Jump(float jumpStrength = Config::Entity::JUMP_FORCE) {
			velocityY = -jumpStrength; // 점프 힘 적용
			isGrounded = false; // 점프 중이므로 바닥에 있지 않음 
		}

		float GetVelocityX() const { return velocityX; }
		float GetVelocityY() const { return velocityY; }

		void SetColor(const Color& c) { color = c; }
		Color GetColor() const { return color; }
		void SetPosition(const Vector2& pos) { position = pos; }
		Vector2 GetPosition() const { return position; }
		void SetSpeed(float s) { speed = s; }
		float GetSpeed() const { return speed; }
		bool GetCanJump() const { return canJump; }
		void SetCanJump(bool jump) { canJump = jump; }
		void Move(const Vector2& delta) { velocityX += delta.x; velocityY += delta.y; }
		virtual void Respawn(const Vector2& respawnPoint) { position = respawnPoint; velocityX = 0; velocityY = 0; isGrounded = false; }
		virtual Rectangle GetBounds() const { return { position.x, position.y, width, height }; }

		/**
		 * @brief 매 프레임마다 실행되는 함수입니다. 엔티티의 중력 처리 같은 작업을 수행합니다.
		 * @param deltaTime deltaTime
		 * @param level level 해당 레벨의 타일 정보를 전달받아 충돌 처리를 수행할 수 있습니다.
		 */
		virtual void Update(float deltaTime, std::span<Level::Tile> level);
		virtual void Draw() const;
	};

}
