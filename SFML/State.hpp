#pragma once

namespace NDR
{
	class State
	{
	public:
		virtual ~State() = default;
		virtual void Init() = 0;
		virtual void HandleInput() = 0;
		virtual void Update(float deltaTime) = 0;
		virtual void Draw(float deltaTime) = 0;

		virtual void Pause() {}
		virtual void Resume() {}

	};
}