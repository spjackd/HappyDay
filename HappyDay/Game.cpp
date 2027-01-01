#include <raylib.h>
#include <raymath.h>
#include <iostream>
#include "Game.hpp"
#include "GameConfig.hpp"

#if SUPPORT_CUSTOM_FRAME_CONTROL
#error Custom frame control is ENABLED
#endif

namespace HappyDay
{
	bool runGame = true;
	namespace {

		// 화면에 텍스트와 FPS를 그리는 함수
		void DrawUI(float playTime, size_t levelIndex, int tryCount)
		{
			DrawFPS(10, 10);
			DrawText("Use Arrow Keys or A/D to move, Space to jump.", 10, 30, 20, BLACK);
			DrawText("Scroll mouse wheel to zoom camera.", 10, 50, 20, BLACK);
			DrawText(TextFormat("Play Time: %.2f seconds", playTime), 10, 70, 20, BLACK);
			if (playTime < 8.0f)
			{
				float alpha = Clamp(1.0f - (playTime - 5.0f) / 3.0f, 0.0f, 1.0f);

				DrawText("Made by ajqowld205", 10, 90, 20, Fade(RED, alpha));
			}

			DrawText(TextFormat("Level: %02zu", levelIndex + 1), Config::SCREEN_WIDTH - MeasureText("Level: 00", 20) - 10, 10, 20, BLACK);
			DrawText(TextFormat("Try Count: %d", tryCount), Config::SCREEN_WIDTH - MeasureText("Try Count: 00", 20) - 10, 30, 20, BLACK);
		}


		void UpdateCamera(Camera2D& camera, Vector2 playerPos, Vector2 mapSize)
		{
			const float w = Config::SCREEN_WIDTH, h = Config::SCREEN_HEIGHT;
			const float halfW = w / (2.0f * camera.zoom);
			const float halfH = h / (2.0f * camera.zoom);

			camera.offset = { w / 2.0f, h / 2.0f };
			camera.target.x = (mapSize.x > halfW * 2) ? Clamp(playerPos.x + Config::Player::WIDTH / 2, halfW, mapSize.x - halfW) : mapSize.x / 2;
			camera.target.y = (mapSize.y > halfH * 2) ? Clamp(playerPos.y + Config::Player::HEIGHT / 2, halfH, mapSize.y - halfH) : mapSize.y - halfH;
		}
		bool CheckRecTriangle(Rectangle r, Vector2 a, Vector2 b, Vector2 c)
		{
			const Vector2 t[3]{ a, b, c };
			const Vector2 q[4]{ { r.x, r.y },{ r.x + r.width, r.y },
				{ r.x + r.width, r.y + r.height },{ r.x, r.y + r.height } };

			for (auto p : t) if (CheckCollisionPointRec(p, r)) return true;
			for (auto p : q) if (CheckCollisionPointTriangle(p, a, b, c)) return true;

			Vector2 hit{};
			for (int i = 0; i < 3; i++)
				for (int j = 0; j < 4; j++)
					if (CheckCollisionLines(t[i], t[(i + 1) % 3], q[j], q[(j + 1) % 4], &hit))
						return true;
			return false;
		}
		bool TouchesSpike(const Rectangle& body, std::span<Level::Tile> tiles)
		{
			for (auto& tile : tiles)
			{
				if (tile.active && (tile.type == Level::TileType::Spike || tile.type == Level::TileType::HiddenSpike)
					&& CheckRecTriangle(body, { tile.bounds.x, tile.bounds.y + tile.bounds.height }, { tile.bounds.x + tile.bounds.width / 2, tile.bounds.y }, { tile.bounds.x + tile.bounds.width, tile.bounds.y + tile.bounds.height })) {
					tile.triggered = true; // Spike 타일이 플레이어에 의해 트리거되었음을 표시
					return true;
				}
			}
			return false;
		}


	}


	Game::Game()
	{
		InitWindow(Config::SCREEN_WIDTH, Config::SCREEN_HEIGHT, "Happy Day");
		Image icon = LoadImage("assets/icon.png");
		SetWindowIcon(icon);
		UnloadImage(icon);
		SetTargetFPS(Config::TARGET_FPS);
		std::cout << IsWindowReady() << std::endl;
		levelManager.LoadLevel(levelIndex);
		player.SetPosition(*levelManager.GetCurrentLevel().GetPlayerStart());
		camera.target = player.GetPosition();
		camera.offset = { GetRenderWidth() / 2.0f, GetRenderHeight() / 2.0f };
		camera.zoom = 1.0f;

	}

	Game::~Game()
	{
		CloseWindow();
	}

	void Game::Run()
	{
		int frame{};
		while (!WindowShouldClose())
		{
			if (!runGame) break;

			Update();
			Draw();

#ifndef NDEBUG
			if (++frame % 144 == 0)
			{
				std::cout << "ready=" << IsWindowReady()
					<< " minimized=" << IsWindowMinimized()
					<< " time=" << GetTime()
					<< " frameTime=" << GetFrameTime()
					<< " Player " << player.GetPosition().x << ", " << player.GetPosition().y << std::endl;
			}
#endif
		}
	}
	void Game::Draw() const
	{
		BeginDrawing();
		ClearBackground(RAYWHITE);
		BeginMode2D(camera);

		levelManager.Draw();
		player.Draw();

		EndMode2D();
		DrawUI(playTime, levelIndex, tryCount);
		EndDrawing();
	}

	void Game::RestartLevel()
	{
		levelManager.LoadLevel(levelIndex);
		player.Respawn(*levelManager.GetCurrentLevel().GetPlayerStart());
	}

	bool Game::CheckEnemyCollision(float deltaTime)
	{
		auto& enemies = levelManager.GetCurrentLevel().GetEnemies();
		const Rectangle p = player.GetBounds();
		const float vy = player.GetVelocityY();
		const float prevBottom = p.y + p.height - vy * deltaTime;

		for (auto it = enemies.begin(); it != enemies.end(); )
		{
			const Rectangle e = it->GetBounds();
			if (!CheckCollisionRecs(p, e)) { ++it; continue; }

			if (vy > 0 && prevBottom <= e.y + 10.0f)
			{
				it = enemies.erase(it);
				player.Jump(Config::Entity::JUMP_FORCE / 1.5f);
			}
			else return true;   // 플레이어 사망
		}
		return false;
	}

	void Game::GameClear()
	{
		printf("Game Clear! Total Play Time: %.2f seconds, Total Try Count: %d\n", playTime, tryCount);
		runGame = false;
	}

	void Game::Update()
	{
		float deltaTime = GetFrameTime();
		playTime += deltaTime;

		// 재시작 대기 중
		if (restartTimer.IsRunning())
		{
			levelManager.UpdateTiles(deltaTime);
			restartTimer.Update(deltaTime);
			UpdateCamera(camera, player.GetPosition(),
				levelManager.GetCurrentLevel().GetMapSize());

			return;
		}

		camera.zoom += ((float)GetMouseWheelMove() * 0.05f);

		if (camera.zoom > 3.0f) camera.zoom = 3.0f;
		else if (camera.zoom < 0.25f) camera.zoom = 0.25f;

		if (IsKeyPressed(KEY_C)) camera.zoom = 1.0f;

		levelManager.UpdateEnemies(deltaTime);
		levelManager.UpdateTiles(deltaTime);
		player.Update(deltaTime, levelManager.GetCurrentLevel().GetTiles());


		const Vector2 pos = player.GetPosition();
		const bool fell = pos.y > levelManager.GetCurrentLevel().GetMapSize().y;

		const bool hit = CheckEnemyCollision(deltaTime);

		if (hit || fell || TouchesSpike(player.GetBounds(),
			levelManager.GetCurrentLevel().GetTiles()))
		{
			restartTimer.Start();
		}
		else if (pos.x + Config::Player::WIDTH >
			levelManager.GetCurrentLevel().GetGoal().value().x)
		{
			levelIndex++;

			if (levelIndex >= HappyDay::Level::LEVELS.size())
				GameClear();
			else
				RestartLevel();
		}

		UpdateCamera(camera, player.GetPosition(),
			levelManager.GetCurrentLevel().GetMapSize());
	}
}
