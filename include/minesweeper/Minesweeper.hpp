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
            int _flagsPlaced;
            int _cellsRevealed;
            int _cursorX;
            int _cursorY;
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
    };
}

extern "C" {
    minesweeper::Minesweeper *createMinesweeperGameInstance();
}

#endif /* !MINESWEEPER_HPP_ */
