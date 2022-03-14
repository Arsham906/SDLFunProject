#pragma once

#include "Graphics.h"
#include <vector>
#include "ScreenBrick.h"

class Ball
{
public:
	Ball(Graphics& gfx);
	~Ball();
	
	bool Load(const char* filename);
	void DoVerticalLimit();
	void Update();
	void PollEvents(const SDL_Event& event);
	void Draw() const;
	SDL_Rect GetRect() const;
	SDL_Texture* GetTex() const { return ball; };
	bool IsAlive() const { return alive; };

private:
	Graphics& gfx;
	SDL_Texture* ball;
	ScreenBrick brick;
	bool alive = true;
	static constexpr int row = 11;
	int width;
	int height;
	int x;
	int y;
	std::pair<int, int> vel = { 0, 0 };
	static constexpr int speed = 5;
};