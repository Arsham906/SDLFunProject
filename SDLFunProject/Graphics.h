#pragma once
#include <SDL.h>
#include <SDL_image.h>
#include <SDL_mixer.h>
#include "Color.h"

class Graphics
{
public:
	Graphics(const char* in_title, int in_width, int in_height,
		Uint32 in_windowFlags, Uint32 in_rendererFlags, int in_imgFlags);
	~Graphics();

	//void Render(const SDL_Rect& in_srcRec, const SDL_Rect& in_desRec);
	SDL_Texture* LoadTexture(const char* filename);
	bool IsInitialized() const { return initialized; };
	bool DrawOutlinedRect(const SDL_Rect& rect, Color& c) const;
	bool DrawFilledRect(const SDL_Rect& rect, Color& c) const;
	bool DrawRect(const SDL_Rect& filledRect, Color& filleC, const SDL_Rect& OutLine, Color& outC) const;
	int GetScreenWidth() const { return width; };
	int GetScreenHeight() const { return height; };

public:
	static SDL_Renderer* renderer;

private:
	bool Init();

private:
	SDL_Window* window = nullptr;
	const char* title;
	int width;
	int height;
	Uint32 windowFlags;
	Uint32 rendererFlags;
	int imgFlags;
	bool initialized = true;
};