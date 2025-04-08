/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** Snake
*/

#include "nibbler/Snake.hpp"
#include <iostream>

namespace nibbler
{
    Snake::Snake(std::shared_ptr<Maze> map) : _body({}), _map({})
    {
        arcade::entity_t e = {0};
        unsigned int mapHeight = map->getMapHeight();
        unsigned int mapWidth = map->getMapWidth();

        if (mapHeight < MIN_MAP_HEIGHT || mapWidth < MIN_MAP_WIDTH) {
            throw arcade::MapSizeError();
        }
        for (int i = 0; i < DEFAULT_SNAKE_SIZE; i++) {
            arcade::Position pos = (arcade::Position){(int)mapWidth / 2 + DEFAULT_SNAKE_SIZE / 2 - i, (int)mapHeight - 2};

            if (i == 0) {
                e = arcade::initEntity(SNAKE_HEAD_SPRITE, ASCII_HEAD_DISPLAY, pos);
            } else {
                e = arcade::initEntity(SNAKE_BODY_SPRITE, ASCII_BODY_DISPLAY, pos);
            }
            e.color = SNAKE_HEX_COLOR;
            _body.push_back(std::make_shared<arcade::entity_t>(e));
        }
        _currentDirection = arcade::RIGHT;
        for (auto part : _body) {
            map->addElement(part);
        }
        _body.back()->assetName = SNAKE_TAIL_SPRITE;
        _map = map;
    }

    void setElementRotationFromDirection(std::shared_ptr<arcade::entity_t> el, arcade::Keys direction)
    {
        if (direction == arcade::UP) {
            el->rotation = 0;
        } else if (direction == arcade::DOWN) {
            el->rotation = 90 * 2;
        } else if (direction == arcade::LEFT) {
            el->rotation = 90 * 3;
        } else if (direction == arcade::RIGHT) {
            el->rotation = 90;
        }
    }

    arcade::Keys nibbler::Snake::getSnakeTailDirection() const
    {
        std::shared_ptr<arcade::Position> tail = _body.back()->pos;
        std::shared_ptr<arcade::Position> prev = _body[_body.size() - 2]->pos;

        if (tail->x == prev->x) {
            return (tail->y > prev->y) ? arcade::Keys::DOWN : arcade::Keys::UP;
        } else if (tail->y == prev->y) {
            return (tail->x > prev->x) ? arcade::Keys::RIGHT : arcade::Keys::LEFT;
        }
        return arcade::NO_KEY_PRESSED;
    }

    void Snake::moveSnake(arcade::Keys direction)
    {
        bool ateFood = false;
        bool defaultDirection = direction == arcade::NO_KEY_PRESSED;
        std::vector<arcade::Keys> randomDirectionHorizontalDefault = {arcade::UP, arcade::DOWN};
        std::vector<arcade::Keys> randomDirectionVerticalDefault = {arcade::LEFT, arcade::RIGHT};

        if (defaultDirection) {
            direction = _currentDirection;
        }

        std::unordered_map<arcade::Keys, std::function<arcade::Position(std::shared_ptr<arcade::entity_t>)>> getNewPosMap = {
            {arcade::UP, [](std::shared_ptr<arcade::entity_t> elem)
            {
                arcade::Position pos = *elem->pos;
                pos.y -= 1;
                return pos;
            }},
            {arcade::DOWN, [](std::shared_ptr<arcade::entity_t> elem)
            {
                arcade::Position pos = *elem->pos;
                pos.y += 1;
                return pos;
            }},
            {arcade::LEFT, [](std::shared_ptr<arcade::entity_t> elem)
            {
                arcade::Position pos = *elem->pos;
                pos.x -= 1;
                return pos;
            }},
            {arcade::RIGHT, [](std::shared_ptr<arcade::entity_t> elem)
            {
                arcade::Position pos = *elem->pos;
                pos.x += 1;
                return pos;
            }}};

        arcade::Position tail = *_body.back()->pos;
        arcade::Position newPos = getNewPosMap[direction](_body.front());

        if (!_map->moveIsPossible(newPos, _body[0])) {
            if (!defaultDirection)
                return;
            std::vector<arcade::Keys> possibleDirections;
            if (_currentDirection == arcade::RIGHT || _currentDirection == arcade::LEFT) {
                for (auto dir : randomDirectionHorizontalDefault) {
                    arcade::Position altPos = getNewPosMap[dir](_body.front());
                    if (_map->moveIsPossible(altPos, _body[0], true))
                        possibleDirections.push_back(dir);
                }
            } else if (_currentDirection == arcade::UP || _currentDirection == arcade::DOWN) {
                for (auto dir : randomDirectionVerticalDefault) {
                    arcade::Position altPos = getNewPosMap[dir](_body.front());
                    if (_map->moveIsPossible(altPos, _body[0], true))
                        possibleDirections.push_back(dir);
                }
            }

            if (possibleDirections.size() == 1) {
                direction = possibleDirections[0];
                newPos = getNewPosMap[direction](_body.front());
            } else {
                return;
            }
        }

        try {
            arcade::entity_t oldEntity = *_map->getElementAtPos(newPos);
            ateFood = (oldEntity.assetName == FOOD_SPRITE);
        } catch (const arcade::NoElementAtPositionError& e) {
            // No food at the new position
        }

        for (unsigned int i = _body.size() - 1; i > 0; i--) {
            try {
                if (_body[i]->pos->x == _body[i - 1]->pos->x) {
                    _body[i]->rotation = VERTICAL_MOVE_ROTATION;
                } else {
                    _body[i]->rotation = HORIZONTAL_MOVE_ROTATION;
                }
                _map->udpatePosElement(*_body[i - 1]->pos, _body[i]);
            } catch (const arcade::CollisionWithBodyError& e) {
                throw arcade::CollisionWithBodyError();
            } catch (const std::exception& e) {
                // Unable to move
            }
        }

        setElementRotationFromDirection(_body.back(), getSnakeTailDirection());
        try {
            _map->udpatePosElement(newPos, _body[0], true);
            setElementRotationFromDirection(_body[0], direction);
        } catch (const arcade::CollisionWithBodyError& e) {
            throw arcade::CollisionWithBodyError();
        } catch (const std::exception& e) {
            // Unable to move
        }

        if (ateFood) {
            std::shared_ptr<arcade::entity_t> newPart = std::make_shared<arcade::entity_t>(arcade::initEntity(SNAKE_TAIL_SPRITE, ASCII_BODY_DISPLAY, tail));
            newPart->color = SNAKE_HEX_COLOR;
            _body.back()->assetName = SNAKE_BODY_SPRITE;
            _body.push_back(newPart);
            _map->addElement(newPart);
        }

        _currentDirection = direction;
    }
} // namespace nibbler
