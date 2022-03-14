#include "Ball.h"

Ball::Ball(Graphics& gfx)
	:
	gfx(gfx),
	brick(2, row),
	x(brick.GetCurrentRect().x + 8),
	y(brick.GetCurrentRect().y),
	width(brick.GetCurrentRect().w - 20),
	height(brick.GetCurrentRect().h - 20)
{
}

Ball::~Ball()
{
	SDL_DestroyTexture(ball);
}

bool Ball::Load(const char* filename)
{
	ball = gfx.LoadTexture(filename);
	return ball;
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

void Ball::Update()
{
	x += vel.first * speed;
	y += vel.second * speed;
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
