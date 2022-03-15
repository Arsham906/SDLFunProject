#pragma once

#include "Graphics.h"
#include <vector>
#include "ScreenBrick.h"
#include "Map.h"

class Ball
{
public:
	Ball(Graphics& gfx, const char* filename);
	~Ball();
	
	bool Load(const char* filename);
	void DoVerticalLimit();
	void DoMapCollision(Map& map);
	void Update(Map& map);
	void PollEvents(const SDL_Event& event);
	void Draw() const;
	SDL_Rect GetRect() const;
	SDL_Texture* GetTex() const { return ball; };
	bool IsAlive() const { return alive; };

private:
	Graphics& gfx;
	Mix_Chunk* oChunk;
	Mix_Chunk* fChunk;
	SDL_Texture* ball;
	ScreenBrick brick;
	Map::Status status = Map::Status::Normal;
	bool alive = true;
	bool texIsLoaded = true;
	static constexpr int row = 11;
	int width;
	int height;
	int x;
	int y;
	std::pair<int, int> vel = { 0, 0 };
	static constexpr int speed = 5;
};