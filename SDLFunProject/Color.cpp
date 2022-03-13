#include "Color.h"

Color::Color(const Uint8& r, const Uint8& g, const Uint8& b, const Uint8& a)
	:
	r(r),
	g(g),
	b(b),
	a(a)
{
}

//Color::Color(const Color& color)
//{
//	*this = color;
//}
//
//Color Color::operator=(const Color& color)
//{
//	r = color.r;
//	g = color.g;
//	b = color.b;
//	a = color.a;
//	return *this;
//}
