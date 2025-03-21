/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** Snake
*/

#include "Snake.hpp"

namespace nibbler
{
    Snake::Snake(std::shared_ptr<Maze> map)
    {
        unsigned int mapHeight = map->getMapHeight();
        unsigned int mapWidth = map->getMapWidth();

        if (mapHeight < MIN_MAP_HEIGHT || mapWidth < MIN_MAP_WIDTH)
            throw MapSizeError();
        for (unsigned int i = 0; i < DEFAULT_SNAKE_SIZE; i++)
            _body.push_back({mapWidth / 2 + DEFAULT_SNAKE_SIZE / 2 - i, mapHeight - 1});
        _currentDirection = arcade::RIGHT;
        for (auto part : _body)
            _map->udpatePosElement(part, SNAKE);
        _map = map;
    }

    void Snake::moveSnake(arcade::Keys direction)
    {
        if (direction == arcade::NO_KEY_PRESSED)
            direction = _currentDirection;
        std::unordered_map<arcade::Keys, std::function<void(Position&)>> updatePosMap = {
            {arcade::UP, [](Position &pos) { pos.y -= 1; }},
            {arcade::DOWN, [](Position &pos) { pos.y += 1; }},
            {arcade::LEFT, [](Position &pos) { pos.x -= 1; }},
            {arcade::RIGHT, [](Position &pos) { pos.x += 1; }}
        };
        Position tail = _body.back();

        for (auto part : _body)
            updatePosMap[direction](part);
        if (_map->getMapElement(_body.front()) == FOOD) {
            _map->createFood();
            _body.push_back(tail);
        } else {
            _map->udpatePosElement(tail , EMPTY);
        }
        _map->udpatePosElement(_body.front(), SNAKE);
        _currentDirection = direction;

    }
} // namespace nibbler

