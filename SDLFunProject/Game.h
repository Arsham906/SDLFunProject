#pragma once

#include "Graphics.h"
#include "Ball.h"
#include "ScreenWrapper.h"
#include "Map.h"
#include <random>

class Game
{
public:
	Game(Graphics& gfx);
	~Game();

	bool LoadeMusic();
	void PollEvents(const SDL_Event& event);
	void Update();
	void SetColorMod();
	void Render();
	bool IsClosed() const { return closed; };

private:
	std::random_device rd;
	std::mt19937 rng;
	Graphics& gfx;
	Map mp;
	Ball ball;
	Mix_Music* music;
	std::vector<SDL_Texture*> mapTextures;
	SDL_Texture* ballTexture;
	Color colorMod = Colors::Blue;
	bool closed = false;
	// ScreenWrapper sw = {gfx, gfx.LoadTexture("image/rect.png"), 10, 500, 50, 1};
	// ScreenWrapper sw1 = {gfx, gfx.LoadTexture("image/rect.png"), 10, 500, 50, 2};
	// ScreenWrapper sw2 = {gfx, gfx.LoadTexture("image/rect.png"), 10, 500, 50, 3};
	static constexpr int dt = 10;
	int ft = 0;
	int frameCounter = 0;
	static constexpr int speedingperiod = 1000;
	int speedingperiodCounter = 0;
	int frameTimeSpeed = 1;
	static constexpr int scoreperiod = 11;
	int scoreperiodCounter = 0;
	int scoreCounter = 0;
	int colormodeperiod = 10;
	int colormodeperiodcounter = 0;
	std::vector<std::string> musicContainer = {
		"music/0.mp3", "music/1.mp3", "music/2.mp3" , "music/3.mp3" , "music/4.mp3"};
	short musicCunt = 0;
	bool modulateColor = false;
};