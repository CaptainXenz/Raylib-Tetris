//
// Created by hp on 29/12/2026.
//

#ifndef RAYLIBTETRIS_BLOCK_H
#define RAYLIBTETRIS_BLOCK_H

#include <array>
#include <vector>
#include "position.h"
#include "colors.h"

enum class BlockType : int {
    L = 0, J, I, O, S, T, Z,
    Count
};

class Block {
public:
    explicit Block(BlockType type);
    void Draw(int offsetX, int offsetY);
    void Move(int rows, int columns);
    std::array<Position, 4> GetCellPositions() const;
    void Rotate();
    void UndoRotation();
    int GetId() const;

private:
    BlockType type;
    int cellSize;
    int rotationState;
    int rowOffset;
    int columnOffset;
    std::vector<Color> colors;
};

#endif //RAYLIBTETRIS_BLOCK_H
