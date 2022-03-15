#include "Graphics.h"
#include <iostream>

// don't try this either
SDL_Renderer* Graphics::renderer = nullptr;

Graphics::Graphics(const char* in_title, int in_width, int in_height,
	Uint32 in_windowFlags, Uint32 in_rendererFlags, int in_imgFlags)
	:
	title(in_title),
	width(in_width),
	height(in_height),
	windowFlags(in_windowFlags),
	rendererFlags(in_rendererFlags),
	imgFlags(in_imgFlags)
{
	if (!Init())
	{
		initialized = false;
	}
}

Graphics::~Graphics()
{
	SDL_DestroyWindow(window);
	SDL_DestroyRenderer(renderer);
	window = nullptr;
	renderer = nullptr;

	Mix_Quit();
	IMG_Quit();
	SDL_Quit();
}

SDL_Texture* Graphics::LoadTexture(const char* filename)
{
	SDL_Surface* tempSurface = IMG_Load(filename);
	SDL_Texture* tex;
	tex = SDL_CreateTextureFromSurface(Graphics::renderer, tempSurface);
	SDL_FreeSurface(tempSurface);

	return tex;
}

bool Graphics::DrawOutlinedRect(const SDL_Rect& rect, Color& c) const
{
	SDL_SetRenderDrawColor(renderer, c.r, c.g, c.b, c.a);
	int result;
	result = SDL_RenderDrawRect(renderer, &rect);

	return result == 0;
}

bool Graphics::DrawFilledRect(const SDL_Rect& rect, Color& c) const
{
	SDL_SetRenderDrawColor(renderer, c.r, c.g, c.b, c.a);
	int result;
	result = SDL_RenderFillRect(renderer, &rect);

	return result == 0;
}

bool Graphics::DrawRect(const SDL_Rect& filledRect, Color& filleC, const SDL_Rect& OutLine, Color& outC) const
{
	int result1;
	int result2;
	result1 = DrawFilledRect(filledRect, filleC);
	result2 = DrawOutlinedRect(OutLine, outC);

	return result1 == result2 == 0;
}

//void Graphics::Render(const SDL_Rect& in_srcRec, const SDL_Rect& in_desRec)
//{
//	SDL_RenderClear(renderer);
//	SDL_RenderPresent(renderer);
//}

bool Graphics::Init()
{
	if (SDL_Init(SDL_INIT_VIDEO|SDL_INIT_EVENTS|SDL_INIT_AUDIO))
	{
		std::cerr << "Failed to initialize subsystems\n";
		return false;
	}
	std::cerr << "Subsystems initialized\n";

	window = SDL_CreateWindow(
		title,
		SDL_WINDOWPOS_CENTERED,
		SDL_WINDOWPOS_CENTERED,
		width, height,
		windowFlags
	);

	if (window == nullptr)
	{
		std::cerr << "Failed to create window\n";
		return false;
	}
	std::cerr << "Window created\n";

	//Initialize SDL_renderer
	renderer = SDL_CreateRenderer(window, -1, rendererFlags);
	if (renderer == nullptr)
	{
		std::cerr << "Failed to create rendere\n";
		return false;
	}
	std::cerr << "Renderer created\n";

	//Initialize SDL_image
	if (!(IMG_Init(imgFlags) & imgFlags))
	{
		std::cerr << "Failed to initialize SDL_image\n";
		return false;
	}
	std::cerr << "SDL_image initialized\n";

	//Initialize SDL_mixer
	if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048))
	{
		std::cerr << "Failed to initialize SDL_mixer\n";
		return false;
	}
	std::cerr << "SDL_mixer initialized\n";

	return true;
}
