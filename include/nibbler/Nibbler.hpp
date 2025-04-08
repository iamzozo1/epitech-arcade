/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** Nibbler
*/

#ifndef NIBBLER_HPP_
    #define NIBBLER_HPP_
    #include <memory>
    #include <chrono>
    #include "Snake.hpp"
    #include "Clock.hpp"
    #include "IGameModule.hpp"

    #define BLOCK_PER_SECOND 1.5
    #define INCREASE_PER_LEVEL 1.3
    #define TIME_PER_LEVEL 120
    #define POINTS_PER_FRUIT 10

    #define SCORE_FILE_PATH "src/nibbler/nibbler.txt"

namespace nibbler
{
    class Nibbler : public arcade::IGameModule
    {
    public:
        Nibbler();
        ~Nibbler();

        std::vector<std::shared_ptr<arcade::entity_t>> getMap() const { return _map->getElements(); }
        virtual std::string getName() const { return std::string("arcade_nibbler.so"); };

        void update(std::vector<arcade::Keys> key);

    private:
        void retsartGame();

        std::unique_ptr<Snake> _snake;
        std::shared_ptr<Maze> _map;
        std::unique_ptr<arcade::Clock> _keyClock;
        std::unique_ptr<arcade::Clock> _levelClock;
        std::shared_ptr<arcade::entity_t> _timeEntity;
        std::shared_ptr<arcade::entity_t> _scoreEntity;
        std::shared_ptr<arcade::entity_t> _highScoreEntity;

        void setHighestScore(std::string filepath);
        void writeHighestScore(std::string filepath) const;

        int _highScore;
        unsigned int _points;
        bool _gameOver;
    };
} // namespace nibbler

#endif /* !NIBBLER_HPP_ */
