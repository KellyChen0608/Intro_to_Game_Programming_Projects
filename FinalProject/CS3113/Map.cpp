#include "Map.h"

constexpr int UNVISITED = -1;

Map::Map(
    int           mapColumns,
    int           mapRows,
    unsigned int *levelData,
    const char   *textureFilePath,
    float         tileSize,
    int           textureColumns,
    int           textureRows,
    int           firstSolidTile,
    Vector2       origin
)
    : mMapColumns{ mapColumns }, mMapRows{ mapRows }, mLevelData{ levelData },
      mTextureAtlas{ LoadTexture(textureFilePath) }, mTileSize{ tileSize },
      mTextureColumns{ textureColumns }, mTextureRows{ textureRows },
      mFirstSolidTile{ firstSolidTile }, mOrigin{ origin }
{
    build();
}

Map::~Map()
{
    UnloadTexture(mTextureAtlas);
}

void Map::build()
{
    // Calculate map boundaries in world coordinates
    mLeftBoundary   = mOrigin.x - (mMapColumns * mTileSize) / 2.0f;
    mRightBoundary  = mOrigin.x + (mMapColumns * mTileSize) / 2.0f;
    mTopBoundary    = mOrigin.y - (mMapRows * mTileSize) / 2.0f;
    mBottomBoundary = mOrigin.y + (mMapRows * mTileSize) / 2.0f;

    // Precompute texture areas for each tile
    for (int row = 0; row < mTextureRows; row++)
    {
        for (int col = 0; col < mTextureColumns; col++)
        {
            Rectangle textureArea = {
                static_cast<float>(col) * (mTextureAtlas.width / mTextureColumns),
                static_cast<float>(row) * (mTextureAtlas.height / mTextureRows),
                static_cast<float>(mTextureAtlas.width) / mTextureColumns,
                static_cast<float>(mTextureAtlas.height) / mTextureRows
            };

            mTextureAreas.push_back(textureArea);
        }
    }
}

void Map::render()
{
    // Draw each tile in the map
    for (int row = 0; row < mMapRows; row++)
    {
        // Draw each column in the row
        for (int col = 0; col < mMapColumns; col++)
        {
            // Get the tile index at the current row and column
            int tile = mLevelData[row * mMapColumns + col];

            // If the tile index is 0, we do not draw anything
            if (tile == 0) continue;

            Rectangle destinationArea = {
                mLeftBoundary + col * mTileSize,
                mTopBoundary + row * mTileSize, // y-axis is inverted
                mTileSize,
                mTileSize
            };

            // Draw the tile
            DrawTexturePro(
                mTextureAtlas,
                mTextureAreas[tile - 1], // -1 because tile indices start at 1
                destinationArea,
                { 0.0f, 0.0f }, // origin
                0.0f,           // rotation
                WHITE           // tint
            );
        }
    }
}

int Map::getColumnAt(float x) const
{
    return static_cast<int>(floor((x - mLeftBoundary) / mTileSize));
}

int Map::getRowAt(float y) const
{
    return static_cast<int>(floor((y - mTopBoundary) / mTileSize));
}

bool Map::isSolidTile(int column, int row) const
{
    if (column < 0 || column >= mMapColumns || row < 0 || row >= mMapRows)
        return true;

    int tile = mLevelData[row * mMapColumns + column];

    return tile >= mFirstSolidTile;
}

Vector2 Map::getTileCentre(int column, int row) const
{
    return {
        mLeftBoundary + (column + 0.5f) * mTileSize,
        mTopBoundary  + (row    + 0.5f) * mTileSize
    };
}

bool Map::isSolidTileAt(Vector2 position, float *xOverlap, float *yOverlap)
{
    *xOverlap = 0.0f;
    *yOverlap = 0.0f;

    if (position.x < mLeftBoundary || position.x > mRightBoundary ||
        position.y < mTopBoundary || position.y > mBottomBoundary)
        return false;

    int tileXIndex = getColumnAt(position.x);
    int tileYIndex = getRowAt(position.y);

    if (tileXIndex < 0 || tileXIndex >= mMapColumns || tileYIndex < 0 ||
        tileYIndex >= mMapRows)
        return false;

    if (!isSolidTile(tileXIndex, tileYIndex)) return false;

    Vector2 tileCentre = getTileCentre(tileXIndex, tileYIndex);

    *xOverlap = fmaxf(
        0.0f, (mTileSize / 2.0f) - fabs(position.x - tileCentre.x)
    );
    *yOverlap = fmaxf(
        0.0f, (mTileSize / 2.0f) - fabs(position.y - tileCentre.y)
    );

    return true;
}

bool Map::hasLineOfSight(Vector2 start, Vector2 end) const
{
    Vector2 difference = Vector2Subtract(end, start);
    int     steps      = static_cast<int>(GetLength(difference) / SIGHT_STEP) + 1;

    for (int i = 1; i < steps; i++)
    {
        Vector2 probe = Vector2Add(
            start, Vector2Scale(difference, i / static_cast<float>(steps))
        );

        if (isSolidTile(getColumnAt(probe.x), getRowAt(probe.y))) return false;
    }

    return true;
}

Vector2 Map::getNextStep(Vector2 start, Vector2 goal) const
{
    int startColumn = getColumnAt(start.x), startRow = getRowAt(start.y);
    int goalColumn  = getColumnAt(goal.x),  goalRow  = getRowAt(goal.y);

    bool isStartInside = startColumn >= 0 && startColumn < mMapColumns &&
                         startRow >= 0 && startRow < mMapRows;
    bool isGoalInside  = goalColumn >= 0 && goalColumn < mMapColumns &&
                         goalRow >= 0 && goalRow < mMapRows;

    if (!isStartInside || !isGoalInside) return goal;
    if (startColumn == goalColumn && startRow == goalRow) return goal;

    int startIndex = startRow * mMapColumns + startColumn;
    int goalIndex  = goalRow * mMapColumns + goalColumn;

    std::vector<int> cameFrom(mMapColumns * mMapRows, UNVISITED);
    std::vector<int> frontier;

    cameFrom[goalIndex] = goalIndex;
    frontier.push_back(goalIndex);

    const int columnOffsets[4] = { 1, -1, 0,  0 };
    const int rowOffsets[4]    = { 0,  0, 1, -1 };

    for (size_t head = 0; head < frontier.size(); head++)
    {
        int current = frontier[head];

        if (current == startIndex) break;

        int column = current % mMapColumns;
        int row    = current / mMapColumns;

        for (int i = 0; i < 4; i++)
        {
            int nextColumn = column + columnOffsets[i];
            int nextRow    = row + rowOffsets[i];

            if (nextColumn < 0 || nextColumn >= mMapColumns || nextRow < 0 ||
                nextRow >= mMapRows)
                continue;

            int next = nextRow * mMapColumns + nextColumn;

            if (cameFrom[next] != UNVISITED) continue;
            if (isSolidTile(nextColumn, nextRow) && next != startIndex) continue;

            cameFrom[next] = current;
            frontier.push_back(next);
        }
    }

    if (cameFrom[startIndex] == UNVISITED) return goal;

    int nextIndex = cameFrom[startIndex];

    if (nextIndex == goalIndex) return goal;

    return getTileCentre(nextIndex % mMapColumns, nextIndex / mMapColumns);
}
