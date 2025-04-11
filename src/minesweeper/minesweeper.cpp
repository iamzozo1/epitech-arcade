/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** Minesweeper
*/

#include <iostream>
#include "minesweeper/Minesweeper.hpp"

#define COLOR_RED 0xFF0000
#define COLOR_BLUE 0x0000FF
#define COLOR_YELLOW 0xFFFF00
#define COLOR_GRAY 0xC8C8C8
#define COLOR_GREEN 0x00FF00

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
          _rng(std::time(nullptr)),
          _explosionX(-1),
          _explosionY(-1)
    {
        try {
            _gameClock = std::make_unique<arcade::Clock>();
            if (!_gameClock) {
                throw std::runtime_error("Failed to create game clock");
            }

            initializeBoard();
            updateEntities();
        } catch (const std::exception &e) {
            std::cerr << "Error initializing Minesweeper: " << e.what() << std::endl;
            throw;
        }
    }

    void Minesweeper::initializeBoard()
    {
        try {
            _board.resize(BOARD_HEIGHT, std::vector<Cell>(BOARD_WIDTH));
            for (int y = 0; y < BOARD_HEIGHT; y++) {
                for (int x = 0; x < BOARD_WIDTH; x++) {
                    _board[y][x] = {CellType::EMPTY, CellState::HIDDEN, 0};
                }
            }
            _initialized = true;
        } catch (const std::exception &e) {
            std::cerr << "Error initializing board: " << e.what() << std::endl;
            _initialized = false;
            throw;
        }
    }

    void Minesweeper::placeMines(int excludeX, int excludeY)
    {
        try {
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
        } catch (const std::exception &e) {
            std::cerr << "Error placing mines: " << e.what() << std::endl;
            throw;
        }
    }

    void Minesweeper::calculateNumbers()
    {
        try {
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
        } catch (const std::exception &e) {
            std::cerr << "Error calculating numbers: " << e.what() << std::endl;
            throw;
        }
    }

    int Minesweeper::countAdjacentMines(int x, int y)
    {
        try {
            int count = 0;

            for (int dy = -1; dy <= 1; dy++) {
                for (int dx = -1; dx <= 1; dx++) {
                    if (dx == 0 && dy == 0)
                        continue;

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
        } catch (const std::exception &e) {
            std::cerr << "Error counting adjacent mines: " << e.what() << std::endl;
            return 0;
        }
    }

    void Minesweeper::revealCell(int x, int y)
    {
        try {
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
                    _explosionX = x;
                    _explosionY = y;
                    endGame(false);
                } else if (cell.type == CellType::EMPTY) {
                    cascadeReveal(x, y);
                }
                checkWinCondition();
            }
        } catch (const std::exception &e) {
            std::cerr << "Error revealing cell: " << e.what() << std::endl;
        }
    }

    void Minesweeper::cascadeReveal(int x, int y)
    {
        try {
            for (int dy = -1; dy <= 1; dy++) {
                for (int dx = -1; dx <= 1; dx++) {
                    if (dx == 0 && dy == 0)
                        continue;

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
        } catch (const std::exception &e) {
            std::cerr << "Error in cascade reveal: " << e.what() << std::endl;
        }
    }

    void Minesweeper::toggleFlag(int x, int y)
    {
        try {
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
        } catch (const std::exception &e) {
            std::cerr << "Error toggling flag: " << e.what() << std::endl;
        }
    }

    void Minesweeper::checkWinCondition()
    {
        try {
            if (_cellsRevealed == (BOARD_WIDTH * BOARD_HEIGHT) - MINE_COUNT) {
                endGame(true);
            }
        } catch (const std::exception &e) {
            std::cerr << "Error checking win condition: " << e.what() << std::endl;
        }
    }

    void Minesweeper::endGame(bool win)
    {
        try {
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
        } catch (const std::exception &e) {
            std::cerr << "Error ending game: " << e.what() << std::endl;
        }
    }

    int Minesweeper::getRemainingTime() const
    {
        try {
            if (!_gameClock->isClockRunning()) {
                return 0;
            }

            int elapsedSeconds = static_cast<int>(_gameClock->getElapsedTimeInMilliSeconds() / 1000);
            return std::max(0, MAX_TIME - elapsedSeconds);
        } catch (const std::exception &e) {
            std::cerr << "Error getting remaining time: " << e.what() << std::endl;
            return 0;
        }
    }

    char Minesweeper::getDisplayChar(const Cell &cell) const
    {
        try {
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
        } catch (const std::exception &e) {
            std::cerr << "Error getting display character: " << e.what() << std::endl;
            return '?';
        }
    }

    void Minesweeper::updateEntities()
    {
        try {
            _entities.clear();

            for (int y = 0; y < BOARD_HEIGHT; y++) {
                for (int x = 0; x < BOARD_WIDTH; x++) {
                    arcade::Position pos = {x, y};
                    char displayChar = getDisplayChar(_board[y][x]);
                    std::vector<char> ascii = {displayChar};
                    std::string assetName = "";

                    if (_board[y][x].state == CellState::HIDDEN) {
                        assetName = HIDDEN_SPRITE;
                    } else if (_board[y][x].state == CellState::FLAGGED) {
                        assetName = FLAG_SPRITE;
                    } else {
                        if (_board[y][x].type == CellType::MINE) {
                            assetName = MINE_SPRITE;
                        } else if (_board[y][x].type == CellType::NUMBER) {
                            switch (_board[y][x].value) {
                                case 1:
                                    assetName = NUM1_SPRITE;
                                    break;
                                case 2:
                                    assetName = NUM2_SPRITE;
                                    break;
                                case 3:
                                    assetName = NUM3_SPRITE;
                                    break;
                                case 4:
                                    assetName = NUM4_SPRITE;
                                    break;
                                case 5:
                                    assetName = NUM5_SPRITE;
                                    break;
                                case 6:
                                    assetName = NUM6_SPRITE;
                                    break;
                                case 7:
                                    assetName = NUM7_SPRITE;
                                    break;
                                case 8:
                                    assetName = NUM8_SPRITE;
                                    break;
                                default:
                                    assetName = REVEALED_SPRITE;
                                    break;
                            }
                        } else {
                            assetName = REVEALED_SPRITE;
                        }
                    }

                    auto entity = std::make_shared<arcade::entity_t>(arcade::initEntity(assetName, ascii, pos));
                    if (!entity) {
                        throw std::runtime_error("Failed to create entity");
                    }

                    if (_board[y][x].state == CellState::REVEALED) {
                        if (_board[y][x].type == CellType::MINE) {
                            entity->color = COLOR_RED;
                        } else if (_board[y][x].type == CellType::NUMBER) {
                            entity->color = COLOR_BLUE;
                        }
                    } else if (_board[y][x].state == CellState::FLAGGED) {
                        entity->color = COLOR_YELLOW;
                    } else {
                        entity->color = COLOR_GRAY;
                    }

                    _entities.push_back(entity);
                }
            }

            arcade::Position cursorPos = {_cursorX, _cursorY};
            std::vector<char> cursorAscii = {'@'};
            std::string cursorAsset = "";
            if (_gameOver && !_win && _explosionX == _cursorX && _explosionY == _cursorY) {
                cursorAsset = EXPLODED_SPRITE;
            }

            auto cursor = std::make_shared<arcade::entity_t>(arcade::initEntity(cursorAsset, cursorAscii, cursorPos));
            if (!cursor) {
                throw std::runtime_error("Failed to create cursor entity");
            }

            cursor->color = COLOR_GREEN;
            _entities.push_back(cursor);

            int centerX = BOARD_WIDTH / 2;

            std::string mineText = "Mines: " + std::to_string(MINE_COUNT - _flagsPlaced);
            std::string timeText = "Time: " + std::to_string(getRemainingTime());
            std::string scoreText = "Score: " + std::to_string(_score);

            arcade::Position mineCountPos = {centerX - 12, BOARD_HEIGHT + 1};
            auto mineInfo = std::make_shared<arcade::entity_t>(arcade::initEntity("", {}, mineCountPos));
            if (!mineInfo) {
                throw std::runtime_error("Failed to create mine info entity");
            }

            mineInfo->text = mineText;
            _entities.push_back(mineInfo);

            arcade::Position timePos = {centerX - 3, BOARD_HEIGHT + 1};
            auto timeInfo = std::make_shared<arcade::entity_t>(arcade::initEntity("", {}, timePos));
            if (!timeInfo) {
                throw std::runtime_error("Failed to create time info entity");
            }

            timeInfo->text = timeText;
            _entities.push_back(timeInfo);

            arcade::Position scorePos = {centerX + 6, BOARD_HEIGHT + 1};
            auto scoreInfo = std::make_shared<arcade::entity_t>(arcade::initEntity("", {}, scorePos));
            if (!scoreInfo) {
                throw std::runtime_error("Failed to create score info entity");
            }

            scoreInfo->text = scoreText;
            _entities.push_back(scoreInfo);

            if (_gameOver) {
                std::string message = _win ? "YOU WIN!" : "GAME OVER";

                int trueCenterX = BOARD_WIDTH / 2;
                int trueCenterY = BOARD_HEIGHT / 2 - 1;

                int messageLength = message.length();
                int halfMessageLength = messageLength / 2;
                int messageX = trueCenterX - halfMessageLength;

                arcade::Position messagePos = {messageX, trueCenterY};
                auto messageEntity = std::make_shared<arcade::entity_t>(arcade::initEntity("", {}, messagePos));
                if (!messageEntity) {
                    throw std::runtime_error("Failed to create message entity");
                }

                messageEntity->text = message;
                messageEntity->color = COLOR_RED;
                _entities.push_back(messageEntity);

                std::string restartMsg = "Press R to restart";
                int restartMsgLength = restartMsg.length();
                int restartX = trueCenterX - (restartMsgLength / 2);

                arcade::Position restartPos = {restartX, trueCenterY + 1};
                auto restartEntity = std::make_shared<arcade::entity_t>(arcade::initEntity("", {}, restartPos));
                if (!restartEntity) {
                    throw std::runtime_error("Failed to create restart message entity");
                }

                restartEntity->text = restartMsg;
                restartEntity->color = COLOR_RED;
                _entities.push_back(restartEntity);
            }
        } catch (const std::exception &e) {
            std::cerr << "Error updating entities: " << e.what() << std::endl;
            _entities.clear();

            arcade::Position errorPos = {0, 0};
            auto errorEntity = std::make_shared<arcade::entity_t>(arcade::initEntity("", {}, errorPos));

            errorEntity->text = "Error: " + std::string(e.what());
            errorEntity->color = COLOR_RED;
            _entities.push_back(errorEntity);
        }
    }

    void Minesweeper::moveCursor(arcade::Keys key)
    {
        try {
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
        } catch (const std::exception &e) {
            std::cerr << "Error moving cursor: " << e.what() << std::endl;
        }
    }

    std::vector<std::shared_ptr<arcade::entity_t>> Minesweeper::getMap() const
    {
        return _entities;
    }

    std::string Minesweeper::getName() const
    {
        return "arcade_minesweeper.so";
    }

    void Minesweeper::update(std::vector<arcade::Keys> keys)
    {
        try {
            if (!_gameOver && !_firstClick && getRemainingTime() <= 0) {
                endGame(false);
            }

            if (keys.size() > 1 && keys[0] == arcade::Keys::MENU && keys[1] == arcade::Keys::LEFT) {
                _gameOver = false;
                _win = false;
                _score = 0;
                _flagsPlaced = 0;
                _cellsRevealed = 0;
                _cursorX = BOARD_WIDTH / 2;
                _cursorY = BOARD_HEIGHT / 2;
                _firstClick = true;
                _explosionX = -1;
                _explosionY = -1;
                initializeBoard();
                updateEntities();
                return;
            }

            for (auto key : keys) {
                if (_gameOver) {
                    if (key == arcade::Keys::QUIT) {
                    }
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
        } catch (const std::exception &e) {
            std::cerr << "Error in update: " << e.what() << std::endl;
            try {
                _entities.clear();
                arcade::Position errorPos = {0, 0};
                auto errorEntity = std::make_shared<arcade::entity_t>(arcade::initEntity("", {}, errorPos));
                errorEntity->text = "Error: " + std::string(e.what());
                errorEntity->color = COLOR_RED;
                _entities.push_back(errorEntity);
            } catch (...) {
                std::cerr << "Critical error: Unable to create error message entity" << std::endl;
            }
        }
    }
}

extern "C" {
    minesweeper::Minesweeper *entryPoint()
    {
        try {
            return new minesweeper::Minesweeper();
        } catch (const std::exception &e) {
            std::cerr << "Failed to initialize Minesweeper module: " << e.what() << std::endl;
            return nullptr;
        }
    }
}
