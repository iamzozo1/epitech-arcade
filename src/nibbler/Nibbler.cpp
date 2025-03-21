/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** Nibbler
*/

#include <iostream>
#include "Nibbler.hpp"

namespace nibbler
{
    Nibbler::Nibbler() : _points(0)
    {
        _map = std::make_shared<Maze>();
        _snake = std::make_unique<Snake>(_map);
        _clock = std::make_unique<arcade::Clock>();
        _clock->start();
    }

    void Nibbler::update(arcade::Keys key = arcade::NO_KEY_PRESSED)
    {
        try {
            if (_clock->getElapsedTimeInMilliSeconds() > 1 / (1000 * BLOCK_PER_SECOND)) {
                _snake->moveSnake(key);
            }
        } catch (const CollisionWithBodyError& e) {
            std::cout << "Snake colliding" << std::endl;
        } catch (const std::exception& e) {
            std::cerr << e.what() << std::endl;
        }
        _points = _snake->getSize() - DEFAULT_SNAKE_SIZE;
    }

} // namespace nibbler

