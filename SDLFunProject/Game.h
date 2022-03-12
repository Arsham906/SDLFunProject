#pragma once

#include "Graphics.h"
#include "Ball.h"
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
	Map map = {gfx, gfx.LoadTexture("image/rect.png"), 10, 500, 50, 1, true };
	Map map1 = {gfx, gfx.LoadTexture("image/rect.png"), 10, 500, 50, 2, true };
	Map map2 = {gfx, gfx.LoadTexture("image/rect.png"), 10, 500, 50, 3, false };
	static constexpr int dt = 10;
	static constexpr int frameTimeSpeed = 1;
	int ft = 0;
	int frameCounter = 0;
};