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

    #define BLOCK_PER_SECOND 1.0

namespace nibbler
{
    class Nibbler {
        public:
            Nibbler();
            ~Nibbler() = default;

            void update(arcade::Keys key = arcade::NO_KEY_PRESSED);

        private:
            std::unique_ptr<Snake> _snake;
            std::shared_ptr<Maze> _map;
            std::unique_ptr<arcade::Clock> _clock;
            unsigned int _points;
    };
} // namespace nibbler


#endif /* !NIBBLER_HPP_ */
