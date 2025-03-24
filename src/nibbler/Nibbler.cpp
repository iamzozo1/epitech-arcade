/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** Nibbler
*/

#include <iostream>
#include "nibbler/Nibbler.hpp"

namespace nibbler
{
    Nibbler::Nibbler() : _points(0)
    {
        try {
            _map = std::make_shared<Maze>();
            _snake = std::make_unique<Snake>(_map);
            _clock = std::make_unique<arcade::Clock>();
            _clock->start();
        } catch (const std::exception& e) {
            std::cerr << e.what() << std::endl;
        }
    }

    void Nibbler::update(std::vector<arcade::Keys> keys)
    {
        if (keys.empty())
            return;
        try {
            if (_clock->getElapsedTimeInMilliSeconds() > 1 / (1000 * BLOCK_PER_SECOND)) {
                for (auto key : keys)
                    _snake->moveSnake(key);
            }
        } catch (const arcade::CollisionWithBodyError& e) {
            std::cout << "Snake colliding" << std::endl;
        } catch (const std::exception& e) {
            std::cerr << e.what() << std::endl;
        }
        _points = _snake->getSize() - DEFAULT_SNAKE_SIZE;
    }

} // namespace nibbler

