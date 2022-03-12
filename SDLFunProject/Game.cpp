#include "Game.h"
#include <iostream>

Game::Game(Graphics& gfx)
	:
	gfx(gfx),
	ball(gfx)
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
	if (ft >= dt)
	{
		++frameCounter;
		ft = 0;
		map.Update();
		map1.Update();
		map2.Update();
	}
	else
	{
		ft += frameTimeSpeed;
	}

	ball.Update();
	ball.DoVerticalLimit();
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
	map.Draw();
	map1.Draw();
	map2.Draw();
	ball.Draw();
	SDL_RenderPresent(gfx.renderer);
}
