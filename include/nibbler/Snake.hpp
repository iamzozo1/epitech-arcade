/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** Snake
*/

#ifndef SNAKE_HPP_
    #define SNAKE_HPP_

    #include <vector>
    #include <functional>
    #include <memory>
    #include "Core.hpp"
    #include "Maze.hpp"
    #include "Error.hpp"
    #include "mapElements.hpp"

    #define DEFAULT_SNAKE_SIZE 4
    #define MIN_MAP_HEIGHT 4
    #define MIN_MAP_WIDTH 7

namespace nibbler
{
    class Snake {
        public:
            Snake(std::shared_ptr<Maze> map);
            ~Snake() = default;

            Position getHeadPos() const { return _body.front(); }
            unsigned int getSize() const { return _body.size(); }

            void moveSnake(arcade::Keys _direction);

        private:
            std::shared_ptr<Maze> _map;
            std::vector<Position> _body;
            arcade::Keys _currentDirection;
    };

} // namespace nibbler


#endif /* !SNAKE_HPP_ */
