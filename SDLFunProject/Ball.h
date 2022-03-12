#pragma once

#include "Graphics.h"
#include <vector>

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
	bool alive = true;
	static constexpr int width = 64;
	static constexpr int height = 64;
	int x;
	int y;
	std::pair<int, int> vel = { 0, 0 };
	static constexpr int speed = 5;
};