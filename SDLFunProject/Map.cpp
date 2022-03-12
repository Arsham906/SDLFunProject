#include "Map.h"

Map::Segment::Segment(SDL_Texture* tex, int deltaSize, int padding, int firstRowSize, int lastRowSize)
	:
	tex(tex),
	deltaSize(deltaSize),
	padding(padding),
	firstRowSize(firstRowSize),
	lastRowSize(lastRowSize)
{
	rec = {};
}

bool Map::Segment::Update()
{
	if (firstTime)
	{
		firstTime = false;
		Init();
	}
	else rec = GetNextRect();

	return false;
}

void Map::Segment::Draw(Graphics& gfx) const
{
	SDL_RenderCopy(gfx.renderer, tex, NULL, &rec);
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
Map::Map(SDL_Texture* tex, int firstRowSize, int lastRowSize, int nRows, int column)
	:
	texture(tex),
	firstRowSize(firstRowSize),
	lastRowSize(lastRowSize)
{
	// construct deltaSize
	deltaSize = (lastRowSize - firstRowSize) / nRows;

	// construct Padding
	if (column == 1) padding = 3;
	else if (column == 2) padding = 1;
	else if (column == 3) padding = -1;

	segments.emplace_back(tex, deltaSize, padding, firstRowSize, lastRowSize);
}

void Map::Update()
{
	for (auto& e : segments)
	{
		e.Update();
	}
	segments.emplace_back(texture, deltaSize, padding, firstRowSize, lastRowSize);
}

void Map::Draw(Graphics& gfx) const
{
	for (auto& e : segments)
	{
		e.Draw(gfx);
	}
}

Map::~Map()
{
	SDL_DestroyTexture(texture);
}
