#include "block.h"

namespace {
    using RotationStates = std::array<std::array<Position, 4>, 4>;

    const std::array<RotationStates, static_cast<size_t>(BlockType::Count)> BLOCK_SHAPES = {{
        // L
        {{
            {{{0,2}, {1,0}, {1,1}, {1,2}}},
            {{{0,1}, {1,1}, {2,1}, {2,2}}},
            {{{1,0}, {1,1}, {1,2}, {2,0}}},
            {{{0,0}, {0,1}, {1,1}, {2,1}}}
        }},
        // J
        {{
            {{{0,0}, {1,0}, {1,1}, {1,2}}},
            {{{0,1}, {0,2}, {1,1}, {2,1}}},
            {{{1,0}, {1,1}, {1,2}, {2,2}}},
            {{{0,1}, {1,1}, {2,0}, {2,1}}}
        }},
        // I
        {{
            {{{1,0}, {1,1}, {1,2}, {1,3}}},
            {{{0,2}, {1,2}, {2,2}, {3,2}}},
            {{{2,0}, {2,1}, {2,2}, {2,3}}},
            {{{0,1}, {1,1}, {2,1}, {3,1}}}
        }},
        // O
        {{
            {{{0,0}, {0,1}, {1,0}, {1,1}}},
            {{{0,0}, {0,1}, {1,0}, {1,1}}},
            {{{0,0}, {0,1}, {1,0}, {1,1}}},
            {{{0,0}, {0,1}, {1,0}, {1,1}}}
        }},
        // S
        {{
            {{{0,1}, {0,2}, {1,0}, {1,1}}},
            {{{0,1}, {1,1}, {1,2}, {2,2}}},
            {{{1,1}, {1,2}, {2,0}, {2,1}}},
            {{{0,0}, {1,0}, {1,1}, {2,1}}}
        }},
        // T
        {{
            {{{0,1}, {1,0}, {1,1}, {1,2}}},
            {{{0,1}, {1,1}, {1,2}, {2,1}}},
            {{{1,0}, {1,1}, {1,2}, {2,1}}},
            {{{0,1}, {1,0}, {1,1}, {2,1}}}
        }},
        // Z
        {{
            {{{0,0}, {0,1}, {1,1}, {1,2}}},
            {{{0,2}, {1,1}, {1,2}, {2,1}}},
            {{{1,0}, {1,1}, {2,1}, {2,2}}},
            {{{0,1}, {1,0}, {1,1}, {2,0}}}
        }}
    }};
}

Block::Block(BlockType type)
    : type(type),
      cellSize(30),
      rotationState(0),
      rowOffset(type == BlockType::I ? -1 : 0),
      columnOffset(type == BlockType::O ? 4 : 3),
      colors(GetCellColors()) {}

void Block::Draw(int offsetX, int offsetY) {
    std::array<Position, 4> tiles = GetCellPositions();
    for (const Position& item : tiles) {
        DrawRectangle(item.column * cellSize + offsetX, item.row * cellSize + offsetY, cellSize - 1, cellSize - 1, colors[GetId()]);
    }
}

void Block::Move(int rows, int columns) {
    rowOffset += rows;
    columnOffset += columns;
}

std::array<Position, 4> Block::GetCellPositions() const {
    const auto& baseCells = BLOCK_SHAPES[static_cast<size_t>(type)][rotationState];
    std::array<Position, 4> movedCells = baseCells;
    for (Position& item : movedCells) {
        item.row += rowOffset;
        item.column += columnOffset;
    }
    return movedCells;
}

void Block::Rotate() {
    rotationState = (rotationState + 1) % 4;
}

void Block::UndoRotation() {
    rotationState = (rotationState + 3) % 4;
}

int Block::GetId() const {
    return static_cast<int>(type) + 1;
}