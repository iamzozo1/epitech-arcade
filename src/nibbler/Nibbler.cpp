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
    Nibbler::Nibbler() : _points(0), _gameOver(false)
    {

        srand((unsigned int)(time(nullptr)));
        try {
            _map = std::make_shared<Maze>();
            _snake = std::make_unique<Snake>(_map);
            _keyClock = std::make_unique<arcade::Clock>();
            _keyClock->start();
            _levelClock = std::make_unique<arcade::Clock>();
            _levelClock->start();

            // Center the status text elements
            int centerX = _map->getMapWidth() / 2;

            arcade::Position timePos = {centerX - 6, (int)_map->getMapHeight() + 1};
            _timeEntity = std::make_shared<arcade::entity_t>(arcade::initEntity("", {}, timePos));
            _timeEntity->text = std::string("Time: ") + std::to_string(TIME_PER_LEVEL);
            _map->addElement(_timeEntity);

            arcade::Position scorePos = {centerX + 6, (int)_map->getMapHeight() + 1};
            _scoreEntity = std::make_shared<arcade::entity_t>(arcade::initEntity("", {}, scorePos));
            _scoreEntity->text = std::string("Score: ") + std::to_string(_points);
            _map->addElement(_scoreEntity);
        } catch (const std::exception& e) {
            std::cerr << e.what() << std::endl;
        }
    }

    void Nibbler::update(std::vector<arcade::Keys> keys)
    {
        int sizeBefore = _snake->getSize();

        _timeEntity->text = std::string("Time: ") + std::to_string(TIME_PER_LEVEL -  (int)(_levelClock->getElapsedTimeInMilliSeconds() / 1000));
        _scoreEntity->text = std::string("Score: ") + std::to_string(_points);
        if (keys.empty() && _gameOver)
            return;
        if (_gameOver || _levelClock->getElapsedTimeInMilliSeconds() / 1000 > TIME_PER_LEVEL) {
            for (auto key : keys) {
                if (key == arcade::Keys::MAIN_ACTION || key == arcade::Keys::SPACE) {
                    _gameOver = false;
                    retsartGame();
                    return;
                }
            }
        }
        if (keys.size() > 1 && keys[0] == arcade::Keys::MENU && keys[1] == arcade::Keys::LEFT) {
            retsartGame();
            return;
        }
        if (_map->levelIsOver() && _gameOver == false) {
            _map->createNextLevel();
            _levelClock->restart();
            _map->addElement(_timeEntity);
            _map->addElement(_scoreEntity);
            _snake = std::make_unique<Snake>(_map);
        }
        try {
            if (!keys.empty()) {
                for (auto key : keys)
                    _snake->moveSnake(key);
                _keyClock->restart();
            } else if (_keyClock->getElapsedTimeInMilliSeconds() > (1000 / BLOCK_PER_SECOND)) {
                _snake->moveSnake(arcade::NO_KEY_PRESSED);
                _keyClock->restart();
            }
        } catch (const arcade::CollisionWithBodyError& e) {
            _gameOver = true;
            _map->createGameOverMap();
        } catch (const std::exception& e) {
            std::cerr << e.what() << std::endl;
        }
        if (_snake->getSize() > sizeBefore)
            _points += POINTS_PER_FRUIT;
        if (_levelClock->getElapsedTimeInMilliSeconds() > TIME_PER_LEVEL * 1000) {
            _gameOver = true;
            _map->createGameOverMap();
        }
    }

    void Nibbler::retsartGame()
    {
        try {
            _map = std::make_shared<Maze>();
            _snake = std::make_unique<Snake>(_map);
            _keyClock->restart();
            _levelClock->restart();
            _points = 0;
            _map->addElement(_timeEntity);
            _map->addElement(_scoreEntity);
            _gameOver = false;
        } catch (const std::exception& e) {
            std::cerr << e.what() << std::endl;
        }
    }
} // namespace nibbler

extern "C" {
    nibbler::Nibbler* entryPoint()
    {
        return new nibbler::Nibbler();
    }
}

