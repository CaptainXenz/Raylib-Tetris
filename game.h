//
// Created by hp on 29/12/2026.
//

#ifndef RAYLIBTETRIS_GAME_H
#define RAYLIBTETRIS_GAME_H

#include "block.h"
#include"Grid.h"

class Game {
public:
    Game();
    ~Game();
    Grid grid;
    std::vector<Block> GetAllBlocks();
    Block GetRandomBlock();
    void Draw();
    void HandleInput();
    void MoveBlockLeft();
    void MoveBlockRight();
    void MoveBlockDown();
    bool gameOver;
    int score;
    Music music;

private:
    bool IsBlockOutside();
    void RotateBlock();
    void LockBlock();
    bool BlockFits();
    void Reset();
    void UpdateScore(int linesCleared, int moveDownPoints);
    std::vector<Block> blocks;
    Block currentBlock;
    Block nextBlock;
    Sound rotateSound;
    Sound clearSound;
};

#endif //RAYLIBTETRIS_GAME_H
