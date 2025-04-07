/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** Minesweeper
*/

#ifndef MINESWEEPER_HPP_
#define MINESWEEPER_HPP_

#include <vector>
#include <memory>
#include <random>
#include <ctime>
#include "../IGameModule.hpp"
#include "../entity.hpp"
#include "../keys.hpp"
#include "../Error.hpp"
#include "../Clock.hpp"

#define MINE_SPRITE "assets/minesweeper/mine.png"
#define FLAG_SPRITE "assets/minesweeper/flag.png"
#define HIDDEN_SPRITE "assets/minesweeper/hidden.png"
#define REVEALED_SPRITE "assets/minesweeper/revealed.png"
#define EXPLODED_SPRITE "assets/minesweeper/exploded.png"
#define NUM1_SPRITE "assets/minesweeper/num1.png"
#define NUM2_SPRITE "assets/minesweeper/num2.png"
#define NUM3_SPRITE "assets/minesweeper/num3.png"
#define NUM4_SPRITE "assets/minesweeper/num4.png"
#define NUM5_SPRITE "assets/minesweeper/num5.png"
#define NUM6_SPRITE "assets/minesweeper/num6.png"
#define NUM7_SPRITE "assets/minesweeper/num7.png"
#define NUM8_SPRITE "assets/minesweeper/num8.png"

#define COLOR_RED    0xFF0000
#define COLOR_GREEN  0x00FF00
#define COLOR_BLUE   0x0000FF
#define COLOR_YELLOW 0xFFFF00
#define COLOR_CYAN   0x00FFFF
#define COLOR_WHITE  0xFFFFFF
#define COLOR_GRAY   0xC8C8C8

namespace minesweeper
{
    enum class CellState {
        HIDDEN,
        REVEALED,
        FLAGGED
    };

    enum class CellType {
        EMPTY,
        NUMBER,
        MINE
    };

    struct Cell {
        CellType type;
        CellState state;
        int value;
    };

    class Minesweeper : public arcade::IGameModule {
        public:
            Minesweeper();
            ~Minesweeper() override = default;

            std::vector<std::shared_ptr<arcade::entity_t>> getMap() const override;
            std::string getName() const override;
            void update(std::vector<arcade::Keys> keys) override;

        private:
            static constexpr int BOARD_WIDTH = 16;
            static constexpr int BOARD_HEIGHT = 16;
            static constexpr int MINE_COUNT = 40;
            static constexpr int MAX_TIME = 300; // 5 minutes in seconds

            std::vector<std::vector<Cell>> _board;
            std::vector<std::shared_ptr<arcade::entity_t>> _entities;
            bool _initialized;
            bool _gameOver;
            bool _win;
            int _score;
            int _highScore;
            int _flagsPlaced;
            int _cellsRevealed;
            int _cursorX;
            int _cursorY;
            int _explosionX;
            int _explosionY;
            bool _firstClick;
            std::unique_ptr<arcade::Clock> _gameClock;
            std::mt19937 _rng;

            void initializeBoard();
            void placeMines(int excludeX, int excludeY);
            void calculateNumbers();
            int countAdjacentMines(int x, int y);
            void revealCell(int x, int y);
            void cascadeReveal(int x, int y);
            void toggleFlag(int x, int y);
            void checkWinCondition();
            void endGame(bool win);
            void updateEntities();
            void moveCursor(arcade::Keys key);
            char getDisplayChar(const Cell &cell) const;
            int getRemainingTime() const;
            int loadHighScore();
            void saveHighScore();
    };
}

extern "C" {
    minesweeper::Minesweeper *createMinesweeperGameInstance();
}

#endif /* !MINESWEEPER_HPP_ */
