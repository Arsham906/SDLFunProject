#include "Map.h"
#include <time.h>

Map::Map(Graphics& gfx, const std::vector<const char*> filenames, int peaceRows)
    :
    gfx(gfx),
    peaceRows(peaceRows),
    rng(rd())
{
    for (int i = 0; i < 3; ++i)
    {
        textures[i] = gfx.LoadTexture(filenames[i]);
    }
    chances[(int)Status::Normal] = 5;
    chances[(int)Status::Empty] = 2.5;
    chances[(int)Status::Obstacle] = 2.5;
}

Map::~Map()
{
    for (auto& e : textures)
    {
        SDL_DestroyTexture(e);
    }
}

void Map::Update()
{
    if (peaceRows > 0)
    {
        --peaceRows;
        //Spam(status);
    }
    else
    {
        status = ChooseStatus();
        //Spam(status);
    }
}

void Map::Draw() const
{
    for (const auto& e : textures)
    {
        // and here's where I realized I got a long way ahead
        SDL_RenderCopy(gfx.renderer, e, NULL, NULL);
    }
}

Map::Status Map::ChooseStatus()
{
    std::uniform_real_distribution<float> urd(0.1f, 9.0f);
    auto ran = urd(rng);
    
    for (int i = 0; i < (int)Status::Count; ++i)
    {
        ran -= chances[i];
        if (ran <= 0)
            return Status(i);
    }

    // won't happen
    return Status();
}
