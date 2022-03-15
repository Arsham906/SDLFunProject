#include "Ball.h"
#include <iostream>

Ball::Ball(Graphics& gfx, const char* filename)
	:
	gfx(gfx),
	brick(2, row),
	x(brick.GetCurrentRect().x + 8),
	y(brick.GetCurrentRect().y),
	width(brick.GetCurrentRect().w - 20),
	height(brick.GetCurrentRect().h - 20)
{
	texIsLoaded = Load(filename);
}

Ball::~Ball()
{
	SDL_DestroyTexture(ball);
}

bool Ball::Load(const char* filename)
{
	ball = gfx.LoadTexture(filename);

	if (!ball)
	{
		std::cerr << "Failed to load ball.png\n" << IMG_GetError();
		return false;
	}

	oChunk = Mix_LoadWAV("SoundFX/fart2.wav");
	if (oChunk == NULL)
	{
		std::cerr << "Failed to load fart2.wav\n" << Mix_GetError();
		return false;
	}

	fChunk = Mix_LoadWAV("SoundFX/fart1.wav");
	if (fChunk == NULL)
	{
		std::cerr << "Failed to load fart1.wav\n" << Mix_GetError();
		return false;
	}

	return true;
}

void Ball::DoVerticalLimit()
{
	int yTop = brick.GetBrickAt(2, row - 1).GetCurrentRect().y;
	int yBottom = brick.GetBrickAt(2, row).GetCurrentRect().y;
	int maxHeight = brick.GetBrickAt(2, row).GetCurrentRect().h - 20;
	int minHeight = brick.GetBrickAt(2, row - 1).GetCurrentRect().h - 20;
	int maxWidth = brick.GetBrickAt(2, row).GetCurrentRect().h - 20;
	int minWidth = brick.GetBrickAt(2, row - 1).GetCurrentRect().h - 20;

	if (y < yTop)
	{
		y += yTop - y;
	}
	else if (y > yBottom)
	{
		y -= y - yBottom;
	}

	if (height < minHeight || width < minWidth)
	{
		height += minHeight - height;
		width += minWidth - width;
	}
	else if (height > maxHeight || width > maxWidth)
	{
		height -= height - maxHeight;
		width -= width - maxWidth;
	}
}

void Ball::DoMapCollision(Map& map)
{
	const int cx = x + width / 2;
	const int cy = y + height / 2;
	const int cWidth = width - 20;
	const int cHeight = height - 20;
	ScreenBrick temp;
	temp = map.InCenterOfWichBrick(cx, cy, cWidth, cHeight);
	if (map.IsInBrick())
	{
		status = map.StatusOf(temp.row, temp.column);
		// if (status == Map::Status::Empty)
		// 	std::cerr << "empty, column:" << temp.column << "row: " << temp.row << "\n";
		// else if (status == Map::Status::Obstacle)
		// 	std::cerr << "obstacle, column:" << temp.column << "row: " << temp.row << "\n";
		// else
		// 	std::cerr << "normal, column:" << temp.column << "row: " << temp.row << "\n";
		lastColumn = temp.column;
		lastRow = temp.row;
	}
	else if (!map.IsInMap())
	{
		status = Map::Status::Outside;
		alive = false;
	}
}

void Ball::Update(Map& mp)
{
	if (status != Map::Status::Normal)
	{
		alive = false;
	}

	if (!playedSoundfx && !alive)
	{
		if (status == Map::Status::Empty || status == Map::Status::Outside)
		{
			Mix_PlayChannel(-1, fChunk, 0);
			falling = true;
		}
		else if (status == Map::Status::Obstacle)
			Mix_PlayChannel(-1, oChunk, 0);
		playedSoundfx = true;
	}

	if (alive)
	{
		x += vel.first * speed;
		y += vel.second * speed;
		// vel.first = 0;
		// vel.second = 0;
		height += vel.second;
		width += vel.second;
		// if (lastRow == row - 1 && !inTopRow)
		// {
		// 	inTopRow = true;
		// 	x += 20;
		// 	y += 20;
		// 	width -= 20;
		// 	height -= 20;
		// }
		// else if (lastRow == row && inTopRow)
		// {
		// 	x -= 20;
		// 	y -= 20;
		// 	width += 20;
		// 	height += 20;
		// 	inTopRow = false;
		// }
	}
	else if (falling && !fallen)
	{
		if (status == Map::Status::Outside)
		{
			if (lastColumn == 1)
			{
				width -= 5;
				height -= 5;
				if (width <= 0 && height <= 0)
				{
					fallen = true;
					falling = false;
				}
				std::cerr << "hey\n";
			}
			else if (lastColumn == 3)
			{
				x += 5;
				width -= 5;
				height -= 5;
				if (width <= 0 && height <= 0)
				{
					fallen = true;
					falling = false;
				}
				std::cerr << "hoy\n";
			}
		}
		else
		{
			x += 2;
			y += 2;
			width -= 5;
			height -= 5;
		}
	}
	// I might need to cahnge the ball brick's row & column but now it's fine
	// by the way this method does not work. try harder...
	//brick.row += vel.second;
	//brick.column += vel.first;
}

void Ball::PollEvents(const SDL_Event& event)
{
	switch (event.key.keysym.sym)
	{
	case SDLK_UP:
		vel.second = 0;
		vel.second -= 1;
		//vel.second == 0 ? vel.second = -1 : vel.second *= 1;
		break;
	case SDLK_DOWN:
		vel.second = 0;
		vel.second += 1;
		//vel.second == -1 ? vel.second = 1 : vel.second *= 1;
		break;
	case SDLK_LEFT:
		vel.first = 0;
		vel.first -= 1;
		break;
	case SDLK_RIGHT:
		vel.first = 0;
		vel.first += 1;
		break;
	case SDLK_SPACE:
		vel.first = 0;
		vel.second = 0;

	default:
		break;
	}
}

void Ball::Draw() const
{
	SDL_Rect dstRec = GetRect();
	SDL_RenderCopy(gfx.renderer, ball, NULL, &dstRec);
}

SDL_Rect Ball::GetRect() const
{
	return SDL_Rect{ x, y, width, height };
}
