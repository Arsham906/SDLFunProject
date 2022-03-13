#pragma once

#include "ScreenWrapper.h"
#include "ScreenBrick.h"
#include <random>
#include <vector>

class Map
{
private:
	enum class Status
	{
		Normal,
		Obstacle,
		Empty,
		Count
	};

public:
	Map(Graphics& gfx, const std::vector<const char*> filenames, int peaceRows);
	~Map();

	void Update();
	void Draw() const;

private:
	void Spam(const Status& status);
	Status ChooseStatus();

private:
	Graphics& gfx;
	std::vector<SDL_Texture*> textures{ 3 };
	std::random_device rd;
	std::mt19937 rng;
	Status status = Status::Normal;
	std::vector<ScreenBrick> bricks;
	std::vector<Status> statuses;
	int peaceRows;
	float* chances = new float[(int)Status::Count];
};