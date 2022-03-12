#include "Map.h"
#include <iostream>

Map::Map(Graphics& gfx, SDL_Texture* tex, int firstRowSize, int lastRowSize, int nRows, int column)
	:
	gfx(gfx),
	tex(tex),
	firstRowSize(firstRowSize),
	lastRowSize(lastRowSize)
{
	// construct deltaSize
	deltaSize = (lastRowSize - firstRowSize) / nRows;

	// construct Padding
	if (column == 1) padding = 3;
	else if (column == 2) padding = 1;
	else if (column == 3) padding = -1;
	Init();
}

Map::~Map()
{
	SDL_DestroyTexture(tex);
}

bool Map::Update()
{
	SDL_Rect next = GetNextRect();
	if (!IsOutside(next))
	{
		rec = next;
		return true;
	}

	return false;
}

void Map::Draw() const
{
	SDL_RenderCopy(gfx.renderer, tex, NULL, &rec);
}

bool Map::IsOutside(const SDL_Rect next) const
{
	if (next.y > gfx.GetScreenHeight())
		return true;

	return false;
}

SDL_Rect Map::GetNextRect()
{
	SDL_Rect next = rec;

	next.y += rec.h;
	next.x -= deltaSize * padding / 2;
	next.w += deltaSize;
	next.h += deltaSize;

	return next;
}

void Map::Init()
{
	rec = { 800 / 2 - (int)(firstRowSize * padding / 2), 0,
		firstRowSize, firstRowSize };
}