#ifndef MAP_H
#define MAP_H

#include "cs3113.h"

class Map
{
private:
    int mMapColumns; // number of columns in map
    int mMapRows;    // number of rows in map

    unsigned int *mLevelData;    // array of tile indices
    Texture2D     mTextureAtlas; // texture atlas

    float mTileSize; // size of each tile in pixels

    int mTextureColumns; // number of columns in texture atlas
    int mTextureRows;    // number of rows in texture atlas

    int mFirstSolidTile; // tiles below this index are floor, the rest block

    std::vector<Rectangle> mTextureAreas; // texture areas for each tile
    Vector2                mOrigin;       // center of the map in world coordinates

    float mLeftBoundary;   // left boundary of the map in world coordinates
    float mRightBoundary;  // right boundary of the map in world coordinates
    float mTopBoundary;    // top boundary of the map in world coordinates
    float mBottomBoundary; // bottom boundary of the map in world coordinates

    int getColumnAt(float x) const;
    int getRowAt(float y) const;

public:
    static constexpr float SIGHT_STEP = 10.0f;

    Map(
        int           mapColumns,
        int           mapRows,
        unsigned int *levelData,
        const char   *textureFilePath,
        float         tileSize,
        int           textureColumns,
        int           textureRows,
        int           firstSolidTile,
        Vector2       origin
    );
    ~Map();

    void build();
    void render();
    bool isSolidTileAt(Vector2 position, float *xOverlap, float *yOverlap);

    bool    isSolidTile(int column, int row) const;
    bool    hasLineOfSight(Vector2 start, Vector2 end) const;
    Vector2 getTileCentre(int column, int row) const;
    Vector2 getNextStep(Vector2 start, Vector2 goal) const;

    int           getMapColumns()     const { return mMapColumns;     }
    int           getMapRows()        const { return mMapRows;        }
    float         getTileSize()       const { return mTileSize;       }
    unsigned int *getLevelData()      const { return mLevelData;      }
    Texture2D     getTextureAtlas()   const { return mTextureAtlas;   }
    int           getTextureColumns() const { return mTextureColumns; }
    int           getTextureRows()    const { return mTextureRows;    }
    float         getLeftBoundary()   const { return mLeftBoundary;   }
    float         getRightBoundary()  const { return mRightBoundary;  }
    float         getTopBoundary()    const { return mTopBoundary;    }
    float         getBottomBoundary() const { return mBottomBoundary; }
};

#endif // MAP_H
