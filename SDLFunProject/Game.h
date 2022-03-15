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

	bool LoadeMusic();
	void PollEvents(const SDL_Event& event);
	void Update();
	void Render();
	bool IsClosed() const { return closed; };

private:
	Graphics& gfx;
	Map mp;
	Ball ball;
	Mix_Music* music;
	bool closed = false;
	// ScreenWrapper sw = {gfx, gfx.LoadTexture("image/rect.png"), 10, 500, 50, 1};
	// ScreenWrapper sw1 = {gfx, gfx.LoadTexture("image/rect.png"), 10, 500, 50, 2};
	// ScreenWrapper sw2 = {gfx, gfx.LoadTexture("image/rect.png"), 10, 500, 50, 3};
	static constexpr int dt = 10;
	int ft = 0;
	int frameCounter = 0;
	static constexpr int speedingperiod = 10000;
	int speedingperiodCounter = 0;
	int frameTimeSpeed = 1;
	std::vector<std::string> musicContainer = {
		"music/0.mp3", "music/1.mp3", "music/2.mp3" , "music/3.mp3" , "music/4.mp3"};
	short musicCunt = 0;
};