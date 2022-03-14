#include "Map.h"

Map::Map(Graphics& gfx, const std::vector<const char*> filenames, int peaceRows)
    :
    gfx(gfx),
    peaceRows(peaceRows),
    rng(rd())
{
    for (int i = 0; i < 2; ++i)
    {
        textures[i] = gfx.LoadTexture(filenames[i]);
    }
    textures[2] = NULL;

    chances[(int)Status::Normal] = 5;
    chances[(int)Status::Obstacle] = 2.5;
    chances[(int)Status::Empty] = 2.5;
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
    }
    else
    {
        status = ChooseStatus();
    }
    
    Spam(status);

    bool isTerminated = false;
    for (auto& e : bricks)
    {
        e.MoveDown();

        if (e.IsOutside(gfx))
        {
            isTerminated = true;
        }
    }
    if (isTerminated)
    {
        bricks.erase(bricks.cbegin(), bricks.cbegin() + 3);
        statuses.erase(statuses.cbegin(), statuses.cbegin() + 3);
        isTerminated = false;
    }
}

void Map::Draw() const
{
    SDL_Rect rec;
    int s;
    for (int i = 0; i < bricks.size(); ++i)
    {
        // and here's where I realized I got a long way ahead
        rec = bricks[i].GetCurrentRect();
        s = int(statuses[i]);

        SDL_RenderCopy(gfx.renderer, textures[s], NULL, &rec);
    }
}

void Map::Spam(const Status& status)
{
    if (status != Status::Normal)
    {
        std::uniform_int_distribution<int> column(1, 3);
        int pos = column(rng);

        Status s = Status::Normal;
        for (int i = 0; i < 3; ++i)
        {
            bricks.emplace_back(ScreenBrick(i + 1));

            i == pos ? s = status : s = Status::Normal;
            statuses.push_back(s);
        }
    }
    else
    {
        for (int i = 0; i < 3; ++i)
        {
            bricks.emplace_back(ScreenBrick(i + 1));
            statuses.push_back(status);
        }
    }
}

Map::Status Map::ChooseStatus()
{
    std::uniform_real_distribution<float> urd(0.1f, 9.0f);
    float ran = urd(rng);
    
    for (int i = 0; i < (int)Status::Count; ++i)
    {
        ran -= chances[i];
        if (ran <= 0)
            return Status(i);
    }

    // won't happen
    return Status();
}
