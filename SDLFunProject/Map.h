#pragma once

#include "Graphics.h"
#include <vector>

class Map
{
private:
	class Segment
	{
	public:
		Segment(Graphics& gfx, SDL_Texture* tex, int deltaSize, int padding, int firstRowSize, int lastRowSize);

		bool Update();
		void Draw() const;
		bool IsOutside(const SDL_Rect next) const;
		SDL_Rect GetNextRect();

	private:
		void Init();

	private:
		Graphics& gfx;
		SDL_Rect rec;
		SDL_Texture* tex;
		// const int& firstRowSize = Map::firstRowSize;
		// const int& lastRowSize = Map::lastRowSize;
		int deltaSize;
		int padding;
		int firstRowSize;
		int lastRowSize;
		// const int& column = Map::column;
	};

public:
	Map(Graphics& gfx, SDL_Texture* tex, int firstRowSize, int lastRowSize, int nRows, int column, bool trackOn);
	~Map();

	void Update();
	void Draw() const;

private:

private:
	Graphics& gfx;
	SDL_Texture* texture;
	std::vector<Segment> segments;
	int firstRowSize;
	int lastRowSize;
	int deltaSize;
	int padding;
	bool trackOn = true;
};