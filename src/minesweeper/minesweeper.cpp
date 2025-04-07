/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** Minesweeper
*/

#include <iostream>
#include <fstream>
#include <string>
#include "minesweeper/Minesweeper.hpp"

namespace minesweeper
{
    Minesweeper::Minesweeper()
        : _initialized(false),
          _gameOver(false),
          _win(false),
          _score(0),
          _highScore(loadHighScore()),
          _flagsPlaced(0),
          _cellsRevealed(0),
          _cursorX(BOARD_WIDTH / 2),
          _cursorY(BOARD_HEIGHT / 2),
          _firstClick(true),
          _rng(std::time(nullptr)),
          _explosionX(-1),
          _explosionY(-1)
    {
        _gameClock = std::make_unique<arcade::Clock>();
        initializeBoard();
        updateEntities();
    }

    int Minesweeper::loadHighScore()
    {
        std::ifstream file("src/minesweeper/minesweeper.txt");
        int highScore = 0;

        if (file.is_open()) {
            file >> highScore;
            file.close();
        } else {
            std::cerr << "Failed to open high score file" << std::endl;
        }

        return highScore;
    }

    void Minesweeper::saveHighScore()
    {
        if (_score > _highScore) {
            _highScore = _score;
            std::ofstream file("src/minesweeper/minesweeper.txt");

            if (file.is_open()) {
                file << _highScore;
                file.close();
            } else {
                std::cerr << "Failed to save high score" << std::endl;
            }
        }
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
                _explosionX = x;
                _explosionY = y;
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

        saveHighScore();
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

        int offsetX = 5;

        for (int y = 0; y < BOARD_HEIGHT; y++) {
            for (int x = 0; x < BOARD_WIDTH; x++) {
                arcade::Position pos = {x + offsetX, y};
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
                            case 1: assetName = NUM1_SPRITE; break;
                            case 2: assetName = NUM2_SPRITE; break;
                            case 3: assetName = NUM3_SPRITE; break;
                            case 4: assetName = NUM4_SPRITE; break;
                            case 5: assetName = NUM5_SPRITE; break;
                            case 6: assetName = NUM6_SPRITE; break;
                            case 7: assetName = NUM7_SPRITE; break;
                            case 8: assetName = NUM8_SPRITE; break;
                            default: assetName = REVEALED_SPRITE; break;
                        }
                    } else {
                        assetName = REVEALED_SPRITE;
                    }
                }

                auto entity = std::make_shared<arcade::entity_t>(arcade::initEntity(assetName, ascii, pos));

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

        arcade::Position cursorPos = {_cursorX + offsetX, _cursorY};
        std::vector<char> cursorAscii = {'@'};
        std::string cursorAsset = "";
        if (_gameOver && !_win && _explosionX == _cursorX && _explosionY == _cursorY) {
            cursorAsset = EXPLODED_SPRITE;
        }

        auto cursor = std::make_shared<arcade::entity_t>(arcade::initEntity(cursorAsset, cursorAscii, cursorPos));
        cursor->color = COLOR_GREEN;
        _entities.push_back(cursor);

        int centerX = BOARD_WIDTH / 2 + 5;

        std::string mineText = "Mines: " + std::to_string(MINE_COUNT - _flagsPlaced);
        std::string timeText = "Time: " + std::to_string(getRemainingTime());
        std::string scoreText = "Score: " + std::to_string(_score);
        std::string highScoreText = "High Score: " + std::to_string(_highScore);

        arcade::Position mineCountPos = {centerX - 16, BOARD_HEIGHT + 1};
        auto mineInfo = std::make_shared<arcade::entity_t>(arcade::initEntity("", {}, mineCountPos));
        mineInfo->text = mineText;
        _entities.push_back(mineInfo);

        arcade::Position timePos = {centerX - 3, BOARD_HEIGHT + 1};
        auto timeInfo = std::make_shared<arcade::entity_t>(arcade::initEntity("", {}, timePos));
        timeInfo->text = timeText;
        _entities.push_back(timeInfo);

        arcade::Position scorePos = {centerX + 10, BOARD_HEIGHT + 1};
        auto scoreInfo = std::make_shared<arcade::entity_t>(arcade::initEntity("", {}, scorePos));
        scoreInfo->text = scoreText;
        _entities.push_back(scoreInfo);

        int highScoreTextLength = highScoreText.length();
        int highScoreX = centerX - (highScoreTextLength / 2) + 4;
        arcade::Position highScorePos = {highScoreX, BOARD_HEIGHT + 3};
        auto highScoreInfo = std::make_shared<arcade::entity_t>(arcade::initEntity("", {}, highScorePos));
        highScoreInfo->text = highScoreText;
        highScoreInfo->color = COLOR_CYAN;
        _entities.push_back(highScoreInfo);

        if (_gameOver) {
            std::string message = _win ? "YOU WIN!" : "GAME OVER";
            int trueCenterX = centerX;  // Use the new center
            int trueCenterY = BOARD_HEIGHT / 2 - 1;

            int messageLength = message.length();
            int halfMessageLength = messageLength / 2;
            int messageX = trueCenterX - halfMessageLength;

            arcade::Position messagePos = {messageX, trueCenterY};
            auto messageEntity = std::make_shared<arcade::entity_t>(arcade::initEntity("", {}, messagePos));
            messageEntity->text = message;
            messageEntity->color = _win ? COLOR_GREEN : COLOR_RED;
            _entities.push_back(messageEntity);

            std::string restartMsg = "Press R to restart";
            int restartMsgLength = restartMsg.length();
            int restartX = trueCenterX - (restartMsgLength / 2);

            arcade::Position restartPos = {restartX, trueCenterY + 1};
            auto restartEntity = std::make_shared<arcade::entity_t>(arcade::initEntity("", {}, restartPos));
            restartEntity->text = restartMsg;
            restartEntity->color = COLOR_RED;
            _entities.push_back(restartEntity);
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
        return "arcade_minesweeper.so";
    }

    void Minesweeper::update(std::vector<arcade::Keys> keys)
    {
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
    minesweeper::Minesweeper *entryPoint()
    {
        return new minesweeper::Minesweeper();
    }
}
