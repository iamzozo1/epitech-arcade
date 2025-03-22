/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** Maze
*/

#include "nibbler/Maze.hpp"
#include <cstdlib>
#include <iostream>

namespace nibbler
{
    std::shared_ptr<arcade::Entity> Maze::getElementAtPos(arcade::Position &pos) const
    {
        for (auto el : _elements)
        {
            if (el->isAtPosition(pos))
                return el;
        }
        throw NoElementAtPositionError();
    }

    unsigned int Maze::getElementIndex(unsigned int elementId) const
    {
        for (unsigned int i = 0; i < _elements.size(); i++)
        {
            if (_elements[i]->getId() == elementId)
                return i;
        }
        throw ElementNotFoundError();
    }

    void Maze::udpatePosElement(arcade::Position &pos, std::shared_ptr<arcade::Entity> el)
    {
        if (pos.y >= _height || _width <= pos.x)
            throw UpdatePosElementOutofRangeError();
        try
        {
            std::shared_ptr<arcade::Entity> oldPosEl = getElementAtPos(pos);

            // if (oldPosEl->getType() == arcade::WALL)
            //     throw UpdatePosElementForbiddenError();
            _elements.erase(_elements.begin() + getElementIndex(oldPosEl->getId()));
        }
        catch (const NoElementAtPositionError &e)
        {
            std::cerr << e.what() << std::endl;
        }
        el->setPosition(pos);
    }

    void Maze::createFood()
    {
        std::vector<std::shared_ptr<arcade::Entity>> emptyPositions;

        for (auto el : _elements)
        {
            if (el->getType() == arcade::EMPTY)
            {
                emptyPositions.push_back(el);
            }
        }

        if (emptyPositions.empty())
        {
            throw NoEmptyPositionError();
        }
        std::shared_ptr<arcade::Entity> selectedEl = emptyPositions[(std::rand() % emptyPositions.size())];

        selectedEl->setSpriteName(FOOD_SPRITE_NAME);
        selectedEl->setType(arcade::FOOD);
    }

    Maze::Maze(unsigned int height, unsigned int width) : _height(height), _width(width)
    {
        for (int i = 0; i < (int)width; i++)
        {
            _elements.push_back(std::make_shared<arcade::Entity>(arcade::WALL, (arcade::Position){i, 0}));
            _elements.push_back(std::make_shared<arcade::Entity>(arcade::WALL, (arcade::Position){i, (int)height - 1}));
        }
        for (int y = 1; y < (int)height - 1; y++)
        {
            _elements.push_back(std::make_shared<arcade::Entity>(arcade::WALL, (arcade::Position){0, y}));
            _elements.push_back(std::make_shared<arcade::Entity>(arcade::WALL, (arcade::Position){(int)width - 1, y}));
            for (int x = 1; x < (int)width - 1; x++)
                _elements.push_back(std::make_shared<arcade::Entity>(arcade::EMPTY, (arcade::Position){x, y}));
        }
        // _snake = std::make_unique<Snake>(_map);
    }

} // namespace nibbler
