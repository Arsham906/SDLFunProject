#include "Game.h"
#include <iostream>

Game::Game(Graphics& gfx)
	:
	gfx(gfx),
	mp(gfx, std::vector{ "image/rect.png", "image/obstacle7.png" }, 10),
	ball(gfx, "image/ball.png")
{
	LoadeMusic();
	Mix_PlayMusic(music, 0);
}

Game::~Game()
{
	Mix_FreeMusic(music);
	music = nullptr;
}

bool Game::LoadeMusic()
{
	//Load music
	music = Mix_LoadMUS(musicContainer[musicCunt].c_str());
	if (music == NULL)
	{
		std::cerr << "Flailed to load: " << musicContainer[musicCunt].c_str() << "; " << Mix_GetError();
		return false;
	}
	++musicCunt;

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
		switch (event.key.keysym.sym)
		{
		case SDLK_9:
			if (Mix_PlayingMusic() == 0)
			{
				Mix_PlayMusic(music, 1);
			}
			else
			{
				if (Mix_PausedMusic() == 1)
				{
					Mix_ResumeMusic();
				}
				else
				{
					Mix_PauseMusic();
				}
			}
			break;

		case SDLK_0:
			Mix_HaltMusic();
			break;
		}
		break;
	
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
			++speedingperiodCounter;
			if (speedingperiodCounter >= speedingperiod)
			{
				speedingperiodCounter = 0;
				++frameTimeSpeed;
			}
		}

		ball.DoVerticalLimit();
		ball.DoMapCollision(mp);

		if (Mix_PlayingMusic() == 0)
		{
			LoadeMusic();
			Mix_PlayMusic(music, 0);
		}
	}
	else
	{
		Mix_HaltMusic();
	}
	ball.Update(mp);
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
