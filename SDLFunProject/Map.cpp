#include "Map.h"

Map::Map(Graphics& gfx, std::random_device& rd, const std::vector<const char*> filenames, int peaceRows)
    :
    gfx(gfx),
    filenames(filenames),
    peaceRows(peaceRows),
    rng(rd())
{
    inBrick = false;
    status = Status::Normal;

    for (int i = 0; i < 2; ++i)
    {
        textures[i] = gfx.LoadTexture(filenames[i]);
    }
    //textures[2] = NULL;

    chances[(int)Status::Normal] = 5;
    chances[(int)Status::Obstacle] = 2.5;
    chances[(int)Status::Empty] = 2.5;
}

// Map::Map(const Map& map)
//     :
//     gfx(map.gfx),
//     filenames(map.filenames),
//     peaceRows(map.peaceRows),
//     rng(rd()),
//     status(map.status),
//     inBrick(map.inBrick)
// {
//     for (int i = 0; i < 2; ++i)
//     {
//         textures[i] = map.gfx.LoadTexture(map.filenames[i]);
//     }
//     textures[2] = NULL;
// 
//     for (int i = 0; i < bricks.size(); ++i)
//     {
//         bricks.emplace_back(map.bricks[i]);
//         statuses.push_back(map.statuses[i]);
//     }
// 
//     chances[(int)Status::Normal] = 5;
//     chances[(int)Status::Obstacle] = 2.5;
//     chances[(int)Status::Empty] = 2.5;
// }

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
        if (s <= (int)Status::Obstacle)
        SDL_RenderCopy(gfx.renderer, textures[s], NULL, &rec);
    }
}

Map::Status Map::StatusOf(int row, int column) const
{
    row = ((int)statuses.size()/3 - 1) - (row - 1);
    --column;

    if (statuses.size() > row * 3 + column)
    {
        return statuses[row * 3 + column];
    }
    return Status::Normal;
}

ScreenBrick Map::InCenterOfWichBrick(int x, int y, int width, int height)
{
    if (bricks.size() > 30)
    {
        bool result = false;
        short inNBricks = 0;
        for (int i = 0; i < 9; ++i)
        {
            result = bricks[i].IsInBrickCenter(x, y, width, height);
            if (result)
            {
                inBrick = true;
                return bricks[i];
            }
            else 
                inNBricks += bricks[i].IsInBrickCenter(x, y, 0, 0);
        }
        inNBricks >= 1 ? inMap = true : inMap = false;
    }
    inBrick = false;
    return NULL;
}

ScreenBrick Map::InWichBrick(int x, int y, int width, int height)
{
    if (bricks.size() > 30)
    {
        bool result = false;
        for (int i = 0; i < 9; ++i)
        {
            result = bricks[i].IsInBrick(x, y, width, height);
            if (result)
            {
                inBrick = true;
                return bricks[i];
            }
        }
    }
    inBrick = false;
    return NULL;
}

void Map::Spam(const Status& status)
{
    if (status != Status::Normal)
    {
        std::uniform_int_distribution<int> column(0, 2);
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
