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

            arcade::Position scorePos = {1, (int)_map->getMapHeight() + 1};
            _scoreEntity = std::make_shared<arcade::entity_t>(arcade::initEntity("", {}, scorePos));
            _scoreEntity->text = std::string("Score: ") + std::to_string(_points);
            _map->addElement(_scoreEntity);

            arcade::Position hightScorePos = {1, (int)_map->getMapHeight() + 2};
            setHighestScore(SCORE_FILE_PATH);
            _highScoreEntity = std::make_shared<arcade::entity_t>(arcade::initEntity("", {}, hightScorePos));
            _highScoreEntity->text = std::string("High score: ") + std::to_string(_highScore);
            _map->addElement(_highScoreEntity);

            arcade::Position timePos = {1, (int)_map->getMapHeight() + 3};
            _timeEntity = std::make_shared<arcade::entity_t>(arcade::initEntity("", {}, timePos));
            _timeEntity->text = std::string("Time: ") + std::to_string(TIME_PER_LEVEL);
            _map->addElement(_timeEntity);

        } catch (const std::exception& e) {
            std::cerr << e.what() << std::endl;
        }
    }

    Nibbler::~Nibbler()
    {
        writeHighestScore(SCORE_FILE_PATH);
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
            } else if (_keyClock->getElapsedTimeInMilliSeconds() > (1000 / (BLOCK_PER_SECOND * std::pow(_map->getLevel(), INCREASE_PER_LEVEL)))) {
                _snake->moveSnake(arcade::NO_KEY_PRESSED);
                _keyClock->restart();
            }
        } catch (const arcade::CollisionWithBodyError& e) {
            _gameOver = true;
            _map->createGameOverMap();
        } catch (const std::exception& e) {
            std::cerr << e.what() << std::endl;
        }
        if (_snake->getSize() > sizeBefore) {
            _points += POINTS_PER_FRUIT;
            if (_points > _highScore)
                _highScore = _points;
        }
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
            _highScoreEntity->text = std::string("High Score: ") + std::to_string(_highScore);
            _map->addElement(_highScoreEntity);
            _gameOver = false;
        } catch (const std::exception& e) {
            std::cerr << e.what() << std::endl;
        }
    }

    void Nibbler::setHighestScore(std::string filepath)
    {
        std::ifstream file(filepath);

        if (file.is_open()) {
            std::string line;
            if (std::getline(file, line)) {
                try {
                    _highScore = std::stoi(line);
                } catch (const std::invalid_argument&) {
                    _highScore = 0;
                }
            } else {
                _highScore = 0;
            }
            file.close();
        } else {
            _highScore = 0;
        }
    }

    void Nibbler::writeHighestScore(std::string filepath) const
    {
        std::ofstream file(filepath, std::ios::trunc);

        if (!file) {
            std::cerr << "Unable to open or create file for writing hit score" << std::endl;
            return;
        }
        file << _highScore;
        file.close();
    }

} // namespace nibbler

extern "C" {
    nibbler::Nibbler* entryPoint()
    {
        return new nibbler::Nibbler();
    }
}

