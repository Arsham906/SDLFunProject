#include "Ball.h"

Ball::Ball(Graphics& gfx)
	:
	gfx(gfx),
	x(800 / 2 - width / 2),
	y(600 - height - 50)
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
	if (y < 436)
	{
		y += 436 - y;
	}
	else if (y > 486)
	{
		y -= y - 486;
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
