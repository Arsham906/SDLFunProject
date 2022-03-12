#include "ScreenWrapper.h"
#include <iostream>

ScreenWrapper::ScreenWrapper(Graphics& gfx, SDL_Texture* tex, int firstRowSize, int lastRowSize, int nRows, int column)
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

ScreenWrapper::~ScreenWrapper()
{
	SDL_DestroyTexture(tex);
}

bool ScreenWrapper::Update()
{
	SDL_Rect next = GetNextRect();
	if (!IsOutside(next))
	{
		rec = next;
		return true;
	}

	return false;
}

void ScreenWrapper::Draw() const
{
	SDL_RenderCopy(gfx.renderer, tex, NULL, &rec);
}

bool ScreenWrapper::IsOutside(const SDL_Rect next) const
{
	if (next.y > gfx.GetScreenHeight())
		return true;

	return false;
}

SDL_Rect ScreenWrapper::GetNextRect()
{
	SDL_Rect next = rec;

	next.y += rec.h;
	next.x -= deltaSize * padding / 2;
	next.w += deltaSize;
	next.h += deltaSize;

	return next;
}

void ScreenWrapper::Init()
{
	rec = { 800 / 2 - (int)(firstRowSize * padding / 2), 0,
		firstRowSize, firstRowSize };
}