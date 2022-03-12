#include "Game.h"
#include "Graphics.h"

// don't try this at home
Graphics* gfx;
Game* game;

int main(int argc, char** argv)
{
	gfx = new Graphics("Test", 800, 600,
		SDL_WINDOW_SHOWN|SDL_WINDOW_RESIZABLE, SDL_RENDERER_ACCELERATED, IMG_INIT_PNG);
	game = new Game(*gfx);

	game->LoadeMedei();

	SDL_Event event;
	// SDL_SetRenderDrawColor(gfx->renderer, 0xff, 0xff, 0xff, 0xff);
	// SDL_RenderClear(gfx->renderer);

	static constexpr int fps = 32;
	static constexpr int delay = 10000 / 32;
	int startFrame;
	int deltaTime;

	while (!game->IsClosed())
	{
		startFrame = SDL_GetTicks();

		while (SDL_PollEvent(&event))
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

	delete gfx;
	delete game;
	return 0;
}