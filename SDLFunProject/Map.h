#pragma once

#include "Graphics.h"
#include <vector>

class Map
{
private:
	class Segment
	{
	public:
		Segment(SDL_Texture* tex, int deltaSize, int padding, int firstRowSize, int lastRowSize);

		bool Update();
		void Draw(Graphics& gfx) const;
		SDL_Rect GetNextRect();

	private:
		void Init();

	private:
		SDL_Rect rec;
		SDL_Texture* tex;
		// const int& firstRowSize = Map::firstRowSize;
		// const int& lastRowSize = Map::lastRowSize;
		int deltaSize;
		int padding;
		int firstRowSize;
		int lastRowSize;
		bool firstTime = true;
		// const int& column = Map::column;
	};

public:
	Map(SDL_Texture* tex, int firstRowSize, int lastRowSize, int nRows, int column);
	~Map();

	void Update();
	void Draw(Graphics& gfx) const;

private:

private:
	SDL_Texture* texture;
	std::vector<Segment> segments;
	int firstRowSize;
	int lastRowSize;
	int deltaSize;
	int padding;
};