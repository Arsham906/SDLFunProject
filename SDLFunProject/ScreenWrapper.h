#pragma once

#include "Graphics.h"
#include <vector>

class ScreenWrapper
{
public:
	ScreenWrapper(Graphics& gfx, SDL_Texture* tex, int firstRowSize, int lastRowSize, int nRows, int column);
	~ScreenWrapper();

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