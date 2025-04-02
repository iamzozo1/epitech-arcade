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
        srand((unsigned int)(time(nullptr)));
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
        if (keys.empty() && _gameOver)
            return;
        if (_gameOver) {
            for (auto key : keys) {
                if (key == arcade::Keys::MAIN_ACTION || key == arcade::Keys::SPACE) {
                    _gameOver = false;
                    retsartGame();
                    return;
                }
            }
        }
        try {
            if (!keys.empty()) {
                for (auto key : keys)
                    _snake->moveSnake(key);
                _clock->restart();
            } else if (_clock->getElapsedTimeInMilliSeconds() > (1000 / BLOCK_PER_SECOND)) {
                _snake->moveSnake(arcade::NO_KEY_PRESSED);
                _clock->restart();
            }
        } catch (const arcade::CollisionWithBodyError& e) {
            _gameOver = true;
            _map->createGameOverMap();
        } catch (const std::exception& e) {
            std::cerr << e.what() << std::endl;
        }
        _points = _snake->getSize() - DEFAULT_SNAKE_SIZE;
    }

    void Nibbler::retsartGame()
    {
        try {
            _map = std::make_shared<Maze>();
            _snake = std::make_unique<Snake>(_map);
            _clock->restart();
        } catch (const std::exception& e) {
            std::cerr << e.what() << std::endl;
        }
    }
} // namespace nibbler

extern "C" {
    nibbler::Nibbler* createNibblerGameInstance()
    {
        return new nibbler::Nibbler();
    }
}

