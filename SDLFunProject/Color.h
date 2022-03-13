#pragma once

#include <SDL.h>

struct Color
{
public:
	Color(const Uint8& r, const Uint8& g, const Uint8& b, const Uint8& a);
	/*Color(const Color& color);
	Color operator=(const Color& color);*/

	Uint8 r;
	Uint8 g;
	Uint8 b;
	Uint8 a;
};

namespace Colors
{
	static Color White = Color(0xff, 0xff, 0xff, 0xff);
	static Color LightGrayishGreen = Color(0x66, 0x99, 0x99, 0xff);
	static Color DarkGrayishGreen = Color(0x3C, 0x5D, 0x5D, 0xff);
	static Color Red = Color(0xFF, 0x00, 0x00, 0xff);
	static Color Green = Color(0x00, 0xFF, 0x00, 0xff);
	static Color Blue = Color(0x00, 0x00, 0xFF, 0xff);
}