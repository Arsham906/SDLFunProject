#pragma once

#include "Graphics.h"
#include "Ball.h"
#include "ScreenWrapper.h"
#include "Map.h"

class Game
{
public:
	Game(Graphics& gfx);
	~Game();

	bool LoadeMedei();
	void PollEvents(const SDL_Event& event);
	void Update();
	void Render();
	bool IsClosed() const { return closed; };

private:
	Graphics& gfx;
	Ball ball;
	bool closed = false;
	// ScreenWrapper sw = {gfx, gfx.LoadTexture("image/rect.png"), 10, 500, 50, 1};
	// ScreenWrapper sw1 = {gfx, gfx.LoadTexture("image/rect.png"), 10, 500, 50, 2};
	// ScreenWrapper sw2 = {gfx, gfx.LoadTexture("image/rect.png"), 10, 500, 50, 3};
	Map mp = Map(gfx, std::vector{ "image/rect.png" , "image/obstacle.png" , "image/rect.png" }, 10);
	static constexpr int dt = 10;
	static constexpr int frameTimeSpeed = 1;
	int ft = 0;
	int frameCounter = 0;
};