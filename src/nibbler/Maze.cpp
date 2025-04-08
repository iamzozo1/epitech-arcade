/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** Maze
*/

#include "nibbler/Maze.hpp"
#include <cstdlib>
#include <iostream>
#include <cstring>

namespace nibbler
{
    std::shared_ptr<arcade::entity_t> Maze::getElementAtPos(arcade::Position &pos) const
    {
        for (auto el : _elements) {
            if (el->pos->x == pos.x && el->pos->y == pos.y)
                return el;
        }
        throw arcade::NoElementAtPositionError();
    }

    unsigned int Maze::getElementIndex(unsigned int elementId) const
    {
        for (unsigned int i = 0; i < _elements.size(); i++)
        {
            if (_elements[i]->id == elementId)
                return i;
        }
        throw arcade::ElementNotFoundError();
    }

    bool Maze::moveIsPossible(arcade::Position &pos, std::shared_ptr<arcade::entity_t> el, bool bodyBlocking)
    {
        if (pos.y >= _height || pos.y < 0 || _width <= pos.x || _width < 0)
            return false;
        try {
            std::shared_ptr<arcade::entity_t> oldPosEl = getElementAtPos(pos);

            if (oldPosEl->assetName.compare(WALL_SPRITE) == 0)
                return false;
            if (bodyBlocking && (oldPosEl->assetName.compare(SNAKE_BODY_SPRITE) == 0 || oldPosEl->assetName.compare(SNAKE_HEAD_SPRITE) == 0))
                return false;
        } catch (const arcade::NoElementAtPositionError &e) {
            return true;
        }
        return true;
    }

    void Maze::udpatePosElement(arcade::Position &pos, std::shared_ptr<arcade::entity_t> el, bool eraseOldElement)
    {
        if (pos.y >= _height || pos.y < 0 || _width <= pos.x || _width < 0)
            throw arcade::UpdatePosElementOutofRangeError();
        try {
            std::shared_ptr<arcade::entity_t> oldPosEl = getElementAtPos(pos);

            if (eraseOldElement && (oldPosEl->assetName.compare(SNAKE_BODY_SPRITE) == 0 || oldPosEl->assetName.compare(SNAKE_HEAD_SPRITE) == 0))
                throw arcade::CollisionWithBodyError();
            if (oldPosEl->assetName.compare(WALL_SPRITE) == 0)
                throw arcade::UpdatePosElementForbiddenError();
            if (eraseOldElement)
                _elements.erase(_elements.begin() + getElementIndex(oldPosEl->id));
        } catch (const arcade::NoElementAtPositionError &e) {
            // Do nothing
        }
        el->pos->x = pos.x;
        el->pos->y = pos.y;
    }

    void Maze::createFood()
    {
        std::vector<std::pair<int, int>> emptySpots;

        for (int line = 1; line < (int)_height - 1; line++) {
            for (int col = 1; col < (int)_width - 1; col++) {
                bool isOccupied = false;
                for (auto el : _elements) {
                    if (el->pos->x == col && el->pos->y == line) {
                        isOccupied = true;
                        break;
                    }
                }
                if (!isOccupied) {
                    emptySpots.emplace_back(col, line);
                }
            }
        }

        if (!emptySpots.empty()) {
            auto randomSpot = emptySpots[std::rand() % emptySpots.size()];
            arcade::Position pos = {randomSpot.first, randomSpot.second};
            addElement(std::make_shared<arcade::entity_t>(initEntity(FOOD_SPRITE, ASCII_FOOD_DISPLAY, pos)));
        }
    }

    Maze::Maze() : _height(0), _width(0), _levelNb(1)
    {
        createNextLevel();
    }

    void Maze::createMapBorder(unsigned int height, unsigned int width)
    {
        for (int i = 0; i < (int)width; i++) {
            arcade::Position pos1 = {i, 0};
            arcade::Position pos2 = {i, (int)height - 1};
            _elements.push_back(std::make_shared<arcade::entity_t>(arcade::initEntity(WALL_SPRITE, ASCII_WALL_DISPLAY, pos1)));
            _elements.push_back(std::make_shared<arcade::entity_t>(arcade::initEntity(WALL_SPRITE, ASCII_WALL_DISPLAY, pos2)));
        }

        for (int y = 1; y < (int)height - 1; y++) {
            arcade::Position pos1 = {0, y};
            arcade::Position pos2 = {(int)width - 1, y};
            _elements.push_back(std::make_shared<arcade::entity_t>(arcade::initEntity(WALL_SPRITE, ASCII_WALL_DISPLAY, pos1)));
            _elements.push_back(std::make_shared<arcade::entity_t>(arcade::initEntity(WALL_SPRITE, ASCII_WALL_DISPLAY, pos2)));
        }
        _height = height;
        _width = width;
    }

    void Maze::addElement(std::shared_ptr<arcade::entity_t> e)
    {
        _elements.push_back(e);
    }

    void Maze::createGameOverMap(void)
    {
        arcade::Position p = {GAME_OVER_MAP_WIDTH / 2 - std::strlen(GAME_OVER_TEXT) / 2, GAME_OVER_MAP_HEIGHT / 2};
        arcade::entity_t gameOverEntity = arcade::initEntity("", {}, p);

        _elements.clear();
        createMapBorder(GAME_OVER_MAP_HEIGHT, GAME_OVER_MAP_WIDTH);
        gameOverEntity.text = GAME_OVER_TEXT;
        addElement(std::make_shared<arcade::entity_t>(gameOverEntity));
    }

    bool Maze::levelIsOver() const
    {
        for (const auto &element : _elements) {
            if (element->assetName == FOOD_SPRITE)
                return false;
        }
        return true;
    }

    void Maze::initRandomMap()
    {
        int obstacleNb = std::rand() % 3;
        createMapBorder(DEFAULT_MAP_HEIGHT, DEFAULT_MAP_WIDTH);
        for (unsigned int i = 0; i < DEFAULT_FOOD_NUMBER; i++)
            createFood();
        auto createRotatedObstacle = [this](int x, int y, int rotation) {
            if (x < 2 || x > _width - 3 || y < 2 || y > _height - 3)
            return;

            arcade::Position pos = {x, y};
            _elements.push_back(std::make_shared<arcade::entity_t>(arcade::initEntity(WALL_SPRITE, ASCII_WALL_DISPLAY, pos)));

            if (rotation == 0) {
                pos.x++;
                _elements.push_back(std::make_shared<arcade::entity_t>(arcade::initEntity(WALL_SPRITE, ASCII_WALL_DISPLAY, pos)));
                pos.y++;
            _elements.push_back(std::make_shared<arcade::entity_t>(arcade::initEntity(WALL_SPRITE, ASCII_WALL_DISPLAY, pos)));
            } else if (rotation == 90) {
                pos.y++;
                _elements.push_back(std::make_shared<arcade::entity_t>(arcade::initEntity(WALL_SPRITE, ASCII_WALL_DISPLAY, pos)));
                pos.x--;
                _elements.push_back(std::make_shared<arcade::entity_t>(arcade::initEntity(WALL_SPRITE, ASCII_WALL_DISPLAY, pos)));
            } else if (rotation == 180) {
                pos.x--;
                _elements.push_back(std::make_shared<arcade::entity_t>(arcade::initEntity(WALL_SPRITE, ASCII_WALL_DISPLAY, pos)));
                pos.y--;
                _elements.push_back(std::make_shared<arcade::entity_t>(arcade::initEntity(WALL_SPRITE, ASCII_WALL_DISPLAY, pos)));
            } else if (rotation == 270) {
                pos.y--;
                _elements.push_back(std::make_shared<arcade::entity_t>(arcade::initEntity(WALL_SPRITE, ASCII_WALL_DISPLAY, pos)));
                pos.x++;
                _elements.push_back(std::make_shared<arcade::entity_t>(arcade::initEntity(WALL_SPRITE, ASCII_WALL_DISPLAY, pos)));
            }
        };

        for (int i = 0; i < MIN_OBSTACLE_NUMBER + obstacleNb; i++) {
            int x = 2 + std::rand() % (_width - 4);
            int y = 2 + std::rand() % (_height - 4);
            int rotation = std::rand() % 4 * 90;
            createRotatedObstacle(x, y, rotation);
        }
    }

    void Maze::createNextLevel()
    {
        unsigned int width = 0;
        unsigned int height = 0;

        _elements.clear();
        std::string filePath = LEVELS_PATH + std::to_string(_levelNb) + ".txt";
        std::ifstream file(filePath);

        if (file.is_open()) {
            std::string line;
            int y = 0;

            while (std::getline(file, line)) {
                for (int x = 0; x < line.size(); x++) {
                    arcade::Position pos = {x, y};
                    char tile = line[x];

                    if (tile == FILE_WALL) {
                        _elements.push_back(std::make_shared<arcade::entity_t>(arcade::initEntity(WALL_SPRITE, ASCII_WALL_DISPLAY, pos)));
                    } else if (tile == FILE_FOOD) {
                        _elements.push_back(std::make_shared<arcade::entity_t>(arcade::initEntity(FOOD_SPRITE, ASCII_FOOD_DISPLAY, pos)));
                        _elements.back()->color = FOOD_HEX_COLOR;
                    }
                }
                y++;
            }
            file.close();
        } else {
            initRandomMap();
        }
        for (auto el : _elements) {
            if ((unsigned int)el->pos->x > width)
                width = (unsigned int)el->pos->x;
            if ((unsigned int)el->pos->y > height)
                height = (unsigned int)el->pos->y;
        }
        _height = height + 1;
        _width = width + 1;
        _levelNb++;
    }

} // namespace nibbler
