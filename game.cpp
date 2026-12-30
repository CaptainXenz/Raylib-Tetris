#include "game.h"

#include <algorithm>
#include <cstdlib>

Game::Game()
    : grid(),
      gameOver(false),
      blocks(GetAllBlocks()),
      score(0),
      currentBlock(GetRandomBlock()),
      nextBlock(GetRandomBlock()) {
    InitAudioDevice();
    music = LoadMusicStream("Assets/music.mp3");
    PlayMusicStream(music);
    rotateSound = LoadSound("Assets/rotate.mp3");
    clearSound = LoadSound("Assets/clear.mp3");
}

Game::~Game() {
    UnloadSound(clearSound);
    UnloadSound(rotateSound);
    UnloadMusicStream(music);
    CloseAudioDevice();
}

Block Game::GetRandomBlock() {
    if (blocks.empty()) {
        blocks = GetAllBlocks();
    }
    int randomIndex = rand() % blocks.size();
    Block block = blocks[randomIndex];
    blocks.erase(blocks.begin() + randomIndex);
    return block;
}

std::vector<Block> Game::GetAllBlocks()
{
    std::vector<Block> allBlocks;
    allBlocks.reserve(static_cast<size_t>(BlockType::Count));
    for (int i = 0; i < static_cast<int>(BlockType::Count); ++i)
    {
        allBlocks.emplace_back(static_cast<BlockType>(i));
    }
    return allBlocks;
}

void Game::Draw() {
    grid.Draw();
    currentBlock.Draw(11, 11);
    switch (nextBlock.GetId()) {
        case 3:
            nextBlock.Draw(255, 290);
            break;
        case 4:
            nextBlock.Draw(255, 280);
            break;
        default:
            nextBlock.Draw(270, 270);
            break;
    }
}

void Game::HandleInput() {
    int keyPressed{GetKeyPressed()};
    if (gameOver && keyPressed != 0) {
        gameOver = false;
        Reset();
    }
    switch (keyPressed) {

        case KEY_LEFT:
            MoveBlockLeft();
            break;

        case KEY_RIGHT:
            MoveBlockRight();
            break;

        case KEY_DOWN:
            MoveBlockDown();
            UpdateScore(0, 1);
            break;

        case KEY_UP:
            RotateBlock();
            break;

    }
}

void Game::MoveBlockLeft() {
    if (!gameOver) {
        currentBlock.Move(0, -1);
        if (IsBlockOutside() || BlockFits() == false) {
            currentBlock.Move(0, 1);
        }
    }
}

void Game::MoveBlockRight() {
    if (!gameOver) {
        currentBlock.Move(0, 1);
        if (IsBlockOutside() || BlockFits() == false) {
            currentBlock.Move(0, -1);
        }
    }
}

void Game::MoveBlockDown() {
    if (!gameOver) {
        currentBlock.Move(1, 0);
        if (IsBlockOutside() || BlockFits() == false) {
            currentBlock.Move(-1, 0);
            LockBlock();
        }
    }
}

bool Game::IsBlockOutside() {
    std::array<Position, 4> tiles = currentBlock.GetCellPositions();
    for (Position item : tiles) {
        if (grid.IsCellOutside(item.row, item.column)) {
            return true;
        }
    }
    return false;
}

void Game::RotateBlock() {
    if (!gameOver) {
        currentBlock.Rotate();
        if (IsBlockOutside() || BlockFits() == false) {
            currentBlock.UndoRotation();
        } else {
            PlaySound(rotateSound);
        }
    }
}

void Game::LockBlock() {
    std::array<Position, 4> tiles = currentBlock.GetCellPositions();
    for (Position item : tiles) {
        grid.grid [item.row][item.column] = currentBlock.GetId();
    }
    currentBlock = nextBlock;
    if (BlockFits() == false) {
        gameOver = true;
    }
    nextBlock = GetRandomBlock();
    int rowsCleared = grid.ClearFullRows();
    if (rowsCleared > 0) {
        PlaySound(clearSound);
        UpdateScore(rowsCleared, 0);
    }
}

bool Game::BlockFits() {
    std::array<Position, 4> tiles = currentBlock.GetCellPositions();
    for (Position item : tiles) {
        if (grid.IsCellEmpty(item.row, item.column) == false) {
            return false;
        }
    }
    return true;
}

void Game::Reset() {
    grid.Initialize();
    blocks = GetAllBlocks();
    currentBlock = GetRandomBlock();
    nextBlock = GetRandomBlock();
    score = 0;
}

void Game::UpdateScore(int linesCleared, int moveDownPoints) {
    switch (linesCleared) {
        case 1:
            score += 100;
            break;
        case 2:
            score += 300;
            break;
        case 3:
            score += 500;
            break;
        default:
            break;
    }

    score += moveDownPoints;
}
