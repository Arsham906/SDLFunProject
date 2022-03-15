#include "Game.h"
#include <iostream>

Game::Game(Graphics& gfx)
	:
	gfx(gfx),
	mp(gfx, std::vector{ "image/rect.png", "image/obstacle2.png" }, 10),
	ball(gfx, "image/ball.png")
{
}

Game::~Game()
{
}

bool Game::LoadeMedei()
{
	if (!ball.Load("image/ball.png"))
	{
		std::cerr << "Failed to load ball.png\n";
		return false;
	}
	return true;
}

void Game::PollEvents(const SDL_Event& event)
{
	switch (event.type)
	{
	case SDL_QUIT:
		closed = true;
		break;
	case SDL_KEYDOWN:
		ball.PollEvents(event);
	
	default:
		break;
	}
}

void Game::Update()
{
	if (ball.IsAlive())
	{
		if (ft >= dt)
		{
			++frameCounter;
			ft = 0;
			mp.Update();
			// sw.Update();
			// sw1.Update();
			// sw2.Update();
		}
		else
		{
			ft += frameTimeSpeed;
		}

		ball.Update(mp);
		ball.DoVerticalLimit();
	}
}

void Game::Render()
{
	////Clear screen
	//SDL_RenderClear(gRenderer);

	////Render texture to screen
	//SDL_RenderCopy(gRenderer, gTexture, NULL, NULL);

	////Update screen
	//SDL_RenderPresent(gRenderer);
	// SDL_SetRenderDrawColor(gfx.renderer, 0xFF, 0xFF, 0xFF, 0xFF);
	SDL_RenderClear(gfx.renderer);
	// sw.Draw();
	// sw1.Draw();
	// sw2.Draw();
	mp.Draw();
	ball.Draw();
	SDL_RenderPresent(gfx.renderer);
}
