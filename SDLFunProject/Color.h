#pragma once

#include <SDL.h>

struct Color
{
public:
	Color(const Uint8& r, const Uint8& g, const Uint8& b, const Uint8& a);

	const Uint8 r;
	const Uint8 g;
	const Uint8 b;
	const Uint8 a;
};