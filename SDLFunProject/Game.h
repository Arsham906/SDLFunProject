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
	Map map = { gfx.LoadTexture("image/rect.png"), 10, 25, 2, 1 };
	Map map1 = { gfx.LoadTexture("image/rect.png"), 10, 25, 2, 2 };
	Map map2 = { gfx.LoadTexture("image/rect.png"), 10, 25, 2, 3 };
};