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
        bool foundEmptySpot = false;
        arcade::Position pos = {std::rand() % ((int)_width - 2), std::rand() % ((int)_height - 2)};

        while (!foundEmptySpot) {
            foundEmptySpot = true;
            for (auto el : _elements) {
                if (el->pos->x == pos.x && el->pos->y == pos.y)
                    foundEmptySpot = false;
            }
            if (!foundEmptySpot)
                pos = (arcade::Position){std::rand() % ((int)_width - 2), std::rand() % ((int)_height - 2)};
        }
        addElement(std::make_shared<arcade::entity_t>(initEntity(FOOD_SPRITE, ASCII_FOOD_DISPLAY, pos)));
    }

    Maze::Maze(unsigned int height, unsigned int width) : _height(height), _width(width)
    {
        createMapBorder(height, width);
        createFood();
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
        arcade::entity_t e = arcade::initEntity("", {}, p);

        _elements.clear();
        createMapBorder(GAME_OVER_MAP_HEIGHT, GAME_OVER_MAP_WIDTH);
        e.text = GAME_OVER_TEXT;
        addElement(std::make_shared<arcade::entity_t>(e));
    }

} // namespace nibbler
