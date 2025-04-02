/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** Minesweeper
*/

#include <iostream>
#include "minesweeper/Minesweeper.hpp"

namespace minesweeper
{
    Minesweeper::Minesweeper()
        : _initialized(false),
          _gameOver(false),
          _win(false),
          _score(0),
          _flagsPlaced(0),
          _cellsRevealed(0),
          _cursorX(BOARD_WIDTH / 2),
          _cursorY(BOARD_HEIGHT / 2),
          _firstClick(true),
          _rng(std::time(nullptr))
    {
        _gameClock = std::make_unique<arcade::Clock>();
        initializeBoard();
        updateEntities();
    }

    void Minesweeper::initializeBoard()
    {
        _board.resize(BOARD_HEIGHT, std::vector<Cell>(BOARD_WIDTH));
        for (int y = 0; y < BOARD_HEIGHT; y++) {
            for (int x = 0; x < BOARD_WIDTH; x++) {
                _board[y][x] = {CellType::EMPTY, CellState::HIDDEN, 0};
            }
        }
        _initialized = true;
    }

    void Minesweeper::placeMines(int excludeX, int excludeY)
    {
        int minesPlaced = 0;
        std::uniform_int_distribution<int> distX(0, BOARD_WIDTH - 1);
        std::uniform_int_distribution<int> distY(0, BOARD_HEIGHT - 1);

        while (minesPlaced < MINE_COUNT) {
            int x = distX(_rng);
            int y = distY(_rng);

            bool isAdjacent = std::abs(x - excludeX) <= 1 && std::abs(y - excludeY) <= 1;

            if (!isAdjacent && _board[y][x].type != CellType::MINE) {
                _board[y][x].type = CellType::MINE;
                minesPlaced++;
            }
        }

        calculateNumbers();
        _gameClock->start();
    }

    void Minesweeper::calculateNumbers()
    {
        for (int y = 0; y < BOARD_HEIGHT; y++) {
            for (int x = 0; x < BOARD_WIDTH; x++) {
                if (_board[y][x].type != CellType::MINE) {
                    int count = countAdjacentMines(x, y);
                    if (count > 0) {
                        _board[y][x].type = CellType::NUMBER;
                        _board[y][x].value = count;
                    }
                }
            }
        }
    }

    int Minesweeper::countAdjacentMines(int x, int y)
    {
        int count = 0;

        for (int dy = -1; dy <= 1; dy++) {
            for (int dx = -1; dx <= 1; dx++) {
                if (dx == 0 && dy == 0) continue;

                int nx = x + dx;
                int ny = y + dy;

                if (nx >= 0 && nx < BOARD_WIDTH && ny >= 0 && ny < BOARD_HEIGHT) {
                    if (_board[ny][nx].type == CellType::MINE) {
                        count++;
                    }
                }
            }
        }

        return count;
    }

    void Minesweeper::revealCell(int x, int y)
    {
        if (x < 0 || x >= BOARD_WIDTH || y < 0 || y >= BOARD_HEIGHT) {
            return;
        }

        Cell &cell = _board[y][x];

        if (cell.state == CellState::HIDDEN) {
            if (_firstClick) {
                _firstClick = false;
                placeMines(x, y);
                cell.type = CellType::EMPTY;
                cell.value = 0;
            }

            cell.state = CellState::REVEALED;
            _cellsRevealed++;
            _score += 10;

            if (cell.type == CellType::MINE) {
                endGame(false);
            } else if (cell.type == CellType::EMPTY) {
                cascadeReveal(x, y);
            }
            checkWinCondition();
        }
    }

    void Minesweeper::cascadeReveal(int x, int y)
    {
        for (int dy = -1; dy <= 1; dy++) {
            for (int dx = -1; dx <= 1; dx++) {
                if (dx == 0 && dy == 0) continue;

                int nx = x + dx;
                int ny = y + dy;

                if (nx >= 0 && nx < BOARD_WIDTH && ny >= 0 && ny < BOARD_HEIGHT) {
                    if (_board[ny][nx].state == CellState::HIDDEN) {
                        if (_board[ny][nx].type != CellType::MINE) {
                            _board[ny][nx].state = CellState::REVEALED;
                            _cellsRevealed++;
                            _score += 10;

                            if (_board[ny][nx].type == CellType::EMPTY) {
                                cascadeReveal(nx, ny);
                            }
                        }
                    }
                }
            }
        }
    }

    void Minesweeper::toggleFlag(int x, int y)
    {
        if (x < 0 || x >= BOARD_WIDTH || y < 0 || y >= BOARD_HEIGHT) {
            return;
        }

        Cell &cell = _board[y][x];

        if (cell.state == CellState::HIDDEN) {
            cell.state = CellState::FLAGGED;
            _flagsPlaced++;
        } else if (cell.state == CellState::FLAGGED) {
            cell.state = CellState::HIDDEN;
            _flagsPlaced--;
        }
    }

    void Minesweeper::checkWinCondition()
    {
        if (_cellsRevealed == (BOARD_WIDTH * BOARD_HEIGHT) - MINE_COUNT) {
            endGame(true);
        }
    }

    void Minesweeper::endGame(bool win)
    {
        _gameOver = true;
        _win = win;


        for (int y = 0; y < BOARD_HEIGHT; y++) {
            for (int x = 0; x < BOARD_WIDTH; x++) {
                if (_board[y][x].type == CellType::MINE) {
                    _board[y][x].state = CellState::REVEALED;
                }
            }
        }

        if (win) {
            int remainingTime = getRemainingTime();
            if (remainingTime > 0) {
                _score += remainingTime * 2;
            }
        }

        _gameClock->stop();
    }

    int Minesweeper::getRemainingTime() const
    {
        if (!_gameClock->isClockRunning()) {
            return 0;
        }

        int elapsedSeconds = static_cast<int>(_gameClock->getElapsedTimeInMilliSeconds() / 1000);
        return std::max(0, MAX_TIME - elapsedSeconds);
    }

    char Minesweeper::getDisplayChar(const Cell &cell) const
    {
        if (cell.state == CellState::HIDDEN) {
            return '#';
        } else if (cell.state == CellState::FLAGGED) {
            return 'F';
        } else {
            if (cell.type == CellType::MINE) {
                return '*';
            } else if (cell.type == CellType::EMPTY) {
                return ' ';
            } else {
                return '0' + cell.value;
            }
        }
    }

    void Minesweeper::updateEntities()
    {
        _entities.clear();

        for (int y = 0; y < BOARD_HEIGHT; y++) {
            for (int x = 0; x < BOARD_WIDTH; x++) {
                arcade::Position pos = {x, y};
                char displayChar = getDisplayChar(_board[y][x]);
                std::vector<char> ascii = {displayChar};

                auto entity = std::make_shared<arcade::entity_t>(arcade::initEntity("cell", ascii, pos));

                if (_board[y][x].state == CellState::REVEALED) {
                    if (_board[y][x].type == CellType::MINE) {
                        entity->color = 1;
                    } else if (_board[y][x].type == CellType::NUMBER) {
                        entity->color = 2;
                    }
                } else if (_board[y][x].state == CellState::FLAGGED) {
                    entity->color = 3;
                }

                _entities.push_back(entity);
            }
        }

        arcade::Position cursorPos = {_cursorX, _cursorY};
        std::vector<char> cursorAscii = {'@'};
        auto cursor = std::make_shared<arcade::entity_t>(arcade::initEntity("cursor", cursorAscii, cursorPos));
        cursor->color = 4;
        _entities.push_back(cursor);
        
        // Add status info
        arcade::Position mineCountPos = {0, BOARD_HEIGHT + 1};
        std::string mineText = "Mines: " + std::to_string(MINE_COUNT - _flagsPlaced);
        std::vector<char> mineAscii = {'I'};
        auto mineInfo = std::make_shared<arcade::entity_t>(arcade::initEntity("mineInfo", mineAscii, mineCountPos));
        mineInfo->text = mineText;
        _entities.push_back(mineInfo);
        
        arcade::Position timePos = {0, BOARD_HEIGHT + 2};
        std::string timeText = "Time: " + std::to_string(getRemainingTime());
        std::vector<char> timeAscii = {'T'};
        auto timeInfo = std::make_shared<arcade::entity_t>(arcade::initEntity("timeInfo", timeAscii, timePos));
        timeInfo->text = timeText;
        _entities.push_back(timeInfo);
        
        arcade::Position scorePos = {0, BOARD_HEIGHT + 3};
        std::string scoreText = "Score: " + std::to_string(_score);
        std::vector<char> scoreAscii = {'S'};
        auto scoreInfo = std::make_shared<arcade::entity_t>(arcade::initEntity("scoreInfo", scoreAscii, scorePos));
        scoreInfo->text = scoreText;
        _entities.push_back(scoreInfo);
        
        if (_gameOver) {
            arcade::Position messagePos = {BOARD_WIDTH / 2 - 4, BOARD_HEIGHT / 2};
            std::string message = _win ? "YOU WIN!" : "GAME OVER";
            std::vector<char> messageAscii = {'M'};
            auto messageEntity = std::make_shared<arcade::entity_t>(arcade::initEntity("message", messageAscii, messagePos));
            messageEntity->text = message;
            messageEntity->color = _win ? 2 : 1;
            _entities.push_back(messageEntity);
        }
    }

    void Minesweeper::moveCursor(arcade::Keys key)
    {
        switch (key) {
            case arcade::Keys::UP:
                _cursorY = std::max(0, _cursorY - 1);
                break;
            case arcade::Keys::DOWN:
                _cursorY = std::min(BOARD_HEIGHT - 1, _cursorY + 1);
                break;
            case arcade::Keys::LEFT:
                _cursorX = std::max(0, _cursorX - 1);
                break;
            case arcade::Keys::RIGHT:
                _cursorX = std::min(BOARD_WIDTH - 1, _cursorX + 1);
                break;
            default:
                break;
        }
    }

    std::vector<std::shared_ptr<arcade::entity_t>> Minesweeper::getMap() const
    {
        return _entities;
    }

    std::string Minesweeper::getName() const
    {
        return "Minesweeper";
    }

    void Minesweeper::update(std::vector<arcade::Keys> keys)
    {
        if (!_gameOver && !_firstClick && getRemainingTime() <= 0) {
            endGame(false);
        }

        for (auto key : keys) {
            if (_gameOver) {
                if (key == arcade::Keys::QUIT) {}
                continue;
            }
            switch (key) {
                case arcade::Keys::UP:
                case arcade::Keys::DOWN:
                case arcade::Keys::LEFT:
                case arcade::Keys::RIGHT:
                    moveCursor(key);
                    break;
                case arcade::Keys::MAIN_ACTION:
                    revealCell(_cursorX, _cursorY);
                    break;
                case arcade::Keys::SECONDARY_ACTION:
                    toggleFlag(_cursorX, _cursorY);
                    break;
                default:
                    break;
            }
        }

        updateEntities();
    }
}

extern "C" {
    minesweeper::Minesweeper *createMinesweeperGameInstance()
    {
        return new minesweeper::Minesweeper();
    }
}
