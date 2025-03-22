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

            std::vector<std::shared_ptr<arcade::IEntity>> getMap() const { return _map->getElements(); }
            virtual unsigned int getPoints() const { return _points; };
            virtual arcade::Clock& getClock() const { return *_clock; }; //pas sûr que ce soit necesaire
            virtual int getLifeNb() const { return 1; };
            virtual std::string getName() const { return std::string("Nibbler"); };

            void update(arcade::Keys key = arcade::NO_KEY_PRESSED);

        private:
            std::unique_ptr<Snake> _snake;
            std::shared_ptr<Maze> _map;
            std::unique_ptr<arcade::Clock> _clock;
            unsigned int _points;
    };
} // namespace nibbler

#endif /* !NIBBLER_HPP_ */
