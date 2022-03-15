#pragma once

#include "ScreenWrapper.h"
#include "ScreenBrick.h"
#include <random>
#include <vector>

class Map
{
public:
	enum class Status
	{
		Normal,
		Obstacle,
		Empty,
		Outside,
		Count
	};

public:
	Map(Graphics& gfx, const std::vector<const char*> filenames, int peaceRows);
	//Map(const Map& map);
	~Map();

	void Update();
	void Draw() const;
	Status StatusOf(int row, int column) const;
	ScreenBrick InCenterOfWichBrick(int x, int y, int width, int height);
	ScreenBrick InWichBrick(int x, int y, int width, int height);
	bool IsInBrick() const { return inBrick; };
	bool IsInMap() const { return inMap; };

private:
	void Spam(const Status& status);
	Status ChooseStatus();

private:
	Graphics& gfx;
	std::vector<const char*> filenames;
	std::vector<SDL_Texture*> textures{ 3 };
	std::random_device rd;
	std::mt19937 rng;
	Status status = Status::Normal;
	std::vector<ScreenBrick> bricks;
	std::vector<Status> statuses;
	int peaceRows;
	float* chances = new float[(int)Status::Count];
	bool inBrick = false;
	bool inMap = true;
};