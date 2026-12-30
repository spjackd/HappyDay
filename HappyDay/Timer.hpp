#pragma once
#include <functional>


namespace HappyDay
{
	class Timer
	{
	public:
		Timer(float duration = 1.0f, std::function<void()> callback = {}) : duration(duration), m_callback(callback) {}
		void Start() {
			m_running = true;
			m_elapsedTime = 0.0f;
		}
		void Stop() {
			m_running = false;
		}
		void Reset() {
			m_elapsedTime = 0.0f;
			m_running = false;
		}
		void Update(float deltaTime) {
			if (m_running)
				m_elapsedTime += deltaTime;
			if (m_running && m_elapsedTime >= duration)
			{
				Reset();
				if (m_callback)
					m_callback();
			}
		}
		float GetElapsedTime() const { return m_elapsedTime; }
		float GetDuration() const { return duration; }
		bool IsRunning() const { return m_running; }
		bool IsFinished() const { return m_running && m_elapsedTime >= duration; }
	private:
		float m_elapsedTime{ 0.0f };
		bool m_running{ false };
		float duration;
		std::function<void()> m_callback;
	};
}
