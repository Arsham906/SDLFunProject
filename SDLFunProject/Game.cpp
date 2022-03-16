#include "Game.h"
#include <iostream>
#include <fstream>

Game::Game(Graphics& gfx)
	:
	gfx(gfx),
	mp(gfx, rd, std::vector{ "image/rect.png", "image/obstacle7.png" }, 10),
	ball(gfx, "image/ball.png"),
	rng(rd())
{
	// SetColorMod();
	LoadeMusic();
	Mix_PlayMusic(music, 0);
	ballTexture = ball.GetTex();
	mapTextures = mp.GetTextures();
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

	musicCunt == musicContainer.size() - 1 ? musicCunt = 0 : ++musicCunt;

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
			++scoreperiodCounter;
			ft = 0;
			mp.Update();

			if (scoreperiodCounter >= scoreperiod)
			{
				scoreperiodCounter = 0;
				++scoreCounter;
				std::cerr << "Score: " << scoreCounter << std::endl;
				++colormodeperiodcounter;
			}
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
		++frameCounter;

		if (colormodeperiodcounter == colormodeperiod)
		{
			colormodeperiodcounter = 0;
			SetColorMod();
			modulateColor = true;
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
		std::ofstream out("Score.txt");
		out << scoreCounter;
		Mix_HaltMusic();
	}
	ball.Update(mp);
}

void Game::SetColorMod()
{
	std::uniform_int_distribution<int> cDst(0, 255);

	Uint8 red;
	Uint8 green;
	Uint8 blue;

	do
	{
		red = cDst(rng);
		green = cDst(rng);
		blue = cDst(rng);
	} while (red + green + blue >= 128 * 3);

	colorMod = Color(red, green, blue, 0xff);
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
	if (modulateColor)
	{
		for (const auto& e : mapTextures)
		{
			SDL_SetTextureColorMod(e, colorMod.r, colorMod.g, colorMod.b);
		}
		SDL_SetTextureColorMod(ballTexture, colorMod.r, colorMod.g, colorMod.b);
		modulateColor = false;
	}
	mp.Draw();
	ball.Draw();
	SDL_RenderPresent(gfx.renderer);
}
