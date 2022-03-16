#include "Game.h"
#include "Graphics.h"
#include <iostream>
#include "ScreenBrick.h"

// don't try this at home
Graphics* gfx;
Game* game;

int main(int argc, char** argv)
{
	gfx = new Graphics("Test", 600, 800,
		SDL_WINDOW_SHOWN|SDL_WINDOW_RESIZABLE, SDL_RENDERER_ACCELERATED, IMG_INIT_PNG);
	game = new Game(*gfx);

	SDL_Event event;
	// SDL_SetRenderDrawColor(gfx->renderer, 0xff, 0xff, 0xff, 0xff);
	// SDL_RenderClear(gfx->renderer);

	static constexpr int fps = 32;
	static constexpr int delay = 1000 / 32;
	int startFrame;
	int deltaTime;

	std::cout << "Press space, to zero the relative speed to the map\n";
	std::cout << "Press 9, to pause the music\n";
	std::cout << "Press 0, to change the music\n";

	while (!game->IsClosed())
	{
		startFrame = SDL_GetTicks();

		if (SDL_PollEvent(&event))
		{
			game->PollEvents(event);
		}
		game->Update();
		game->Render();

		deltaTime = SDL_GetTicks() - startFrame;
		if (deltaTime < delay)
		{
			SDL_Delay(delay - deltaTime);
		}
	}


	/*Color fc = Colors::LightGrayishGreen;
	Color oc = Colors::DarkGrayishGreen;

	ScreenBrick sb = ScreenBrick(2);
	SDL_Rect rec = sb.GetCurrentRect();

	SDL_SetRenderDrawColor(gfx->renderer, 0xff, 0xff, 0xff, 0xff);
	SDL_RenderClear(gfx->renderer);

	while (true)
	{
		sb.Move();
		rec = sb.GetCurrentRect();
		SDL_SetRenderDrawColor(gfx->renderer, 0xff, 0xff, 0xff, 0xff);
		SDL_RenderClear(gfx->renderer);

		SDL_SetRenderDrawColor(gfx->renderer, fc.r, fc.g, fc.b, fc.a);
		SDL_RenderFillRect(gfx->renderer, &rec);


		SDL_SetRenderDrawColor(gfx->renderer, oc.r, oc.g, oc.b, oc.a);
		SDL_RenderDrawRect(gfx->renderer, &rec);

		SDL_RenderPresent(gfx->renderer);
		SDL_Delay(1000);
	}*/

	// SDL_SetRenderDrawColor(gfx->renderer, fc.r, fc.g, fc.b, fc.a);
	// SDL_RenderFillRect(gfx->renderer, &rec);
	// 
	// 
	// SDL_SetRenderDrawColor(gfx->renderer, oc.r, oc.g, oc.b, oc.a);
	// SDL_RenderDrawRect(gfx->renderer, &rec);
	// 
	// SDL_RenderPresent(gfx->renderer);

	std::cin.get();

	delete gfx;
	delete game;
	return 0;
}