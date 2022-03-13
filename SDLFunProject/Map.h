#pragma once

#include "ScreenWrapper.h"
#include <random>
#include <vector>

class Map
{
private:
	enum class Status
	{
		Normal,
		Empty,
		Obstacle,
		Count
	};

public:
	Map(Graphics& gfx, const std::vector<const char*> filenames, int peaceRows);
	~Map();

	void Update();
	void Draw() const;

private:
	void Spam(const Status& status);
	Status ChooseStatus() const;

private:
	Graphics& gfx;
	std::vector<SDL_Texture*> textures{ 3 };
	std::random_device rd;
	std::mt19937 rng;
	Status status = Status::Normal;
	std::vector<Status> statusVec = { Status::Normal, Status::Empty, Status::Obstacle };
	int peaceRows;
	float* chances = new float[(int)Status::Count];
};