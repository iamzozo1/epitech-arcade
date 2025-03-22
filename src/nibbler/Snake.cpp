/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** Snake
*/

#include "nibbler/Snake.hpp"

namespace nibbler
{
    Snake::Snake(std::shared_ptr<Maze> map)
    {
        unsigned int mapHeight = map->getMapHeight();
        unsigned int mapWidth = map->getMapWidth();

        if (mapHeight < MIN_MAP_HEIGHT || mapWidth < MIN_MAP_WIDTH)
            throw MapSizeError();
        _map = map;
        for (int i = 0; i < DEFAULT_SNAKE_SIZE; i++)
        {
            std::shared_ptr<arcade::Entity> el = std::make_shared<arcade::Entity>(SNAKE_SPRITE_NAME, (arcade::Position){(int)mapWidth / 2 + DEFAULT_SNAKE_SIZE / 2 - i, (int)mapHeight - 1});
            _body.push_back(el);
        }
        _currentDirection = arcade::RIGHT;
        for (auto part : _body)
            _map->udpatePosElement(part->getPosition(), part);
    }

    void Snake::moveSnake(arcade::Keys direction)
    {
        if (direction == arcade::NO_KEY_PRESSED)
            direction = _currentDirection;
        std::unordered_map<arcade::Keys, std::function<arcade::Position(std::shared_ptr<arcade::Entity>)>> getNewPosMap = {
            {arcade::UP, [](std::shared_ptr<arcade::Entity> elem)
             {
                 arcade::Position pos = elem->getPosition();
                 pos.y -= 1;
                 return pos;
             }},
            {arcade::DOWN, [](std::shared_ptr<arcade::Entity> elem)
             {
                 arcade::Position pos = elem->getPosition();
                 pos.y += 1;
                 return pos;
             }},
            {arcade::LEFT, [](std::shared_ptr<arcade::Entity> elem)
             {
                 arcade::Position pos = elem->getPosition();
                 pos.x -= 1;
                 return pos;
             }},
            {arcade::RIGHT, [](std::shared_ptr<arcade::Entity> elem)
             {
                 arcade::Position pos = elem->getPosition();
                 pos.x += 1;
                 return pos;
             }}};

        arcade::Position tail = _body.back()->getPosition();
        arcade::Position newPos = getNewPosMap[direction](_body.front());
        arcade::ElementType previousHeadType = _map->getElementAtPos(newPos)->getType();

        for (auto part : _body)
        {
            arcade::Position newPos = getNewPosMap[direction](part);
            part->setPosition(newPos);
        }
        if (previousHeadType == arcade::FOOD)
        {
            _map->createFood();
            auto newPart = std::make_shared<arcade::Entity>(SNAKE_SPRITE_NAME, tail);
            newPart->setType(arcade::PLAYER);
            newPart->setPosition(tail);
            _body.push_back(newPart);
        }
        //  else {
        // _map->udpatePosElement(tail, arcade::EMPTY);
        // }
        // _map->udpatePosElement(_body.front(), SNAKE);
        _currentDirection = direction;
    }
} // namespace nibbler
