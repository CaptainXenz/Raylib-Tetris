//
// Created by hp on 29/12/2026.
//

#ifndef RAYLIBTETRIS_GRID_H
#define RAYLIBTETRIS_GRID_H
#include <raylib.h>
#include <vector>

class Grid
{
public:
    Grid();
    void Initialize();
    void Print();
    void Draw();
    bool IsCellOutside(int row, int column);
    bool IsCellEmpty(int row, int column);
    int ClearFullRows();
    int grid[20][10];

private:
    bool IsRowFull(int row);
    void ClearRow(int row);
    void MoveRowDown(int row, int numRows);
    int numRows, numCols, cellSize;
    std::vector<Color> colors;
};

#endif //RAYLIBTETRIS_GRID_H
