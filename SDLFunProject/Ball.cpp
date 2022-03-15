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
	if (y < yTop)
	{
		y += yTop - y;
	}
	else if (y > yBottom)
	{
		y -= y - yBottom;
	}
}

void Ball::DoMapCollision(Map& map)
{
	const int cx = x + width / 2;
	const int cy = y + height / 2;
	const int cWidth = 50;
	const int cHeight = 50;
	ScreenBrick temp;
	temp = map.InWichBrick(cx, cy, cWidth, cHeight);
	if (map.IsInBrick())
	{
		status = map.StatusOf(temp.row, temp.column);
		if (status == Map::Status::Empty)
			std::cerr << "empty, column:" << temp.column << "row: " << temp.row << "\n";
		else if (status == Map::Status::Obstacle)
			std::cerr << "obstacle, column:" << temp.column << "row: " << temp.row << "\n";
		else
			std::cerr << "normal, column:" << temp.column << "row: " << temp.row << "\n";
	}
	else if (!map.IsInMap())
	{
		status = Map::Status::Empty;
		alive = false;
	}
}

void Ball::Update(Map& map)
{
	DoMapCollision(map);
	if (status != Map::Status::Normal)
	{
		alive = false;
	}

	if (status == Map::Status::Empty)
		Mix_PlayChannel(-1, fChunk, 0);
	else if (status == Map::Status::Obstacle)
		Mix_PlayChannel(-1, oChunk, 0);

	x += vel.first * speed;
	y += vel.second * speed;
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
