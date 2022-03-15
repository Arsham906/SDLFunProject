#pragma once

#include "Graphics.h"

class ScreenBrick
{
public:
	ScreenBrick() = default;
	ScreenBrick(int column)
		:
		column(column)
	{
		padding = GetPadding(column);
		rec = GetRect(padding);
	}
	ScreenBrick(int column, int row)
		:
		row(row)
	{
		*this = GetBrickAt(column, row);
	}

	SDL_Rect GetCurrentRect() const { return rec; };

	ScreenBrick GetBrickAt(int column, int row)
	{
		ScreenBrick temp = ScreenBrick(column);

		for (int i = 0; i < row; ++i)
		{
			temp.MoveDown();
		}
		return temp;
	}

	bool IsOutside(Graphics& gfx)
	{
		if (this->GetCurrentRect().y >= gfx.GetScreenHeight())
			return true;
		return false;
	}

	bool IsInBrickCenter(int x, int y, int width, int height) const
	{
		int posX = (rec.w - width) / 2;
		int posY = (rec.h - height) / 2;
		
		width == 0 ? posX = 0 : posX *= 1;
		height == 0 ? posY = 0 : posY *= 1;

		const int top = rec.y + posY;
		const int bottom = rec.y + rec.h - posY;
		const int left = rec.x + posX;
		const int right = rec.x + rec.w - posX;

		// if (x > left && x < right &&
		// 	y > top && y < bottom)
		// {
		// 	in_row = row;
		// 	in_column = column;			
		// 	return true;
		// }
		bool result = x >= left && x <= right&&
			y >= top && y <= bottom;
		return result;
	}

	bool IsInBrick(int x, int y, int width, int height) const
	{
		const int bBottom = rec.y + rec.h;
		const int bRight = rec.x + rec.w;
		
		const int rBottom = y + height;
		const int rRight = x + width;

		return x >= rec.x && rRight <= bRight &&
			y >= rec.y && rBottom <= bBottom;
	}

	void MoveDown()
	{
		rec.y += rec.h;
		rec.x -= deltaSize * padding / 2 - adjustVal;
		rec.w += deltaSize;
		rec.h += deltaSize;
		++row;
	}
	void MoveUp()
	{
		rec.y -= rec.h - deltaSize;
		rec.x += deltaSize * padding / 2 - adjustVal;
		rec.w -= deltaSize;
		rec.h -= deltaSize;
		--row;
	}

	void operator++()
	{
		rec.y += rec.h;
		rec.x -= deltaSize * padding / 2;
		rec.w += deltaSize;
		rec.h += deltaSize;
	}

private:
	int GetPadding(int column)
	{
		int padding = 0;
		if (column == 1)
		{
			padding = 3;
			adjustVal = 1;
		}
		else if (column == 2) padding = 1;
		else if (column == 3) padding = -1;
		return padding;
	}

	SDL_Rect GetRect(int padding)
	{
		SDL_Rect rec;
		rec = { 600 / 2 - (int)(firstRowSize * padding / 2) + adjustVal, 0,
			firstRowSize, firstRowSize };
		return rec;
	}

public:
	static constexpr int firstRowSize = 10;
	static constexpr int lastRowSize = 500;
	// 10 rows visible
	static constexpr int nRows = 50;
	static constexpr int deltaSize = (lastRowSize - firstRowSize) / nRows;
	int column = 0;
	int row = 0;

private:
	SDL_Rect rec;
	int padding;
	int adjustVal = 0;
};