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

    #define BLOCK_PER_SECOND 1.0

namespace nibbler
{
    class Nibbler : public arcade::IGameModule
    {
    public:
        Nibbler();
        ~Nibbler() = default;

        std::vector<std::shared_ptr<arcade::entity_t>> getMap() const { return _map->getElements(); }
        virtual std::string getName() const { return std::string("Nibbler"); };

        void update(std::vector<arcade::Keys> key);

    private:
        void retsartGame();

        std::unique_ptr<Snake> _snake;
        std::shared_ptr<Maze> _map;
        std::unique_ptr<arcade::Clock> _clock;
        unsigned int _points;
        bool _gameOver;
    };
} // namespace nibbler

#endif /* !NIBBLER_HPP_ */
