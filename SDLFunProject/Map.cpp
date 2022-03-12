#include "Map.h"
#include <iostream>

Map::Segment::Segment(Graphics& gfx, SDL_Texture* tex, int deltaSize, int padding, int firstRowSize, int lastRowSize)
	:
	gfx(gfx),
	tex(tex),
	deltaSize(deltaSize),
	padding(padding),
	firstRowSize(firstRowSize),
	lastRowSize(lastRowSize)
{
	Init();
}

bool Map::Segment::Update()
{
	SDL_Rect next = GetNextRect();
	if (!IsOutside(next))
	{
		rec = next;
		return true;
	}

	return false;
}

void Map::Segment::Draw() const
{
	SDL_RenderCopy(gfx.renderer, tex, NULL, &rec);
}

bool Map::Segment::IsOutside(const SDL_Rect next) const
{
	if (next.y > gfx.GetScreenHeight())
		return true;

	return false;
}

SDL_Rect Map::Segment::GetNextRect()
{
	SDL_Rect next = rec;

	next.y += rec.h;
	next.x -= deltaSize * padding / 2;
	next.w += deltaSize;
	next.h += deltaSize;

	return next;
}

void Map::Segment::Init()
{
	rec = { 800 / 2 - (int)(firstRowSize * padding / 2), 0,
		firstRowSize, firstRowSize };
}
Map::Map(Graphics& gfx, SDL_Texture* tex, int firstRowSize, int lastRowSize, int nRows, int column, bool trackOn)
	:
	gfx(gfx),
	texture(tex),
	firstRowSize(firstRowSize),
	lastRowSize(lastRowSize),
	trackOn(trackOn)
{
	// construct deltaSize
	deltaSize = (lastRowSize - firstRowSize) / nRows;

	// construct Padding
	if (column == 1) padding = 3;
	else if (column == 2) padding = 1;
	else if (column == 3) padding = -1;

	segments.emplace_back(gfx, tex, deltaSize, padding, firstRowSize, lastRowSize);
}

void Map::Update()
{
	bool isInside = true;
	if (isInside && trackOn)
	{
		for (auto& e : segments)
		{
			isInside = e.Update() && isInside;
			if (!isInside)
				goto panic; // I'm such a naughty boy
		}
		std::cerr << "New Segment\n";
		segments.emplace_back(gfx, texture, deltaSize, padding, firstRowSize, lastRowSize);
	}
	else
		segments[0].Update();

panic:
	{}
}

void Map::Draw() const
{
	if (trackOn)
	{
		for (auto& e : segments)
		{
			e.Draw();
		}
	}
	else
		segments[0].Draw();
}

Map::~Map()
{
	SDL_DestroyTexture(texture);
}
