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
    #include "entity.hpp"

    #define VERTICAL_MOVE_ROTATION 90
    #define HORIZONTAL_MOVE_ROTATION 90

namespace nibbler
{
    class Snake
    {
    public:
        Snake(std::shared_ptr<Maze> map);
        ~Snake() = default;

        arcade::Position getHeadPos() const { return *_body.front()->pos; }
        unsigned int getSize() const { return _body.size(); }

        void moveSnake(arcade::Keys _direction);

    private:
        std::shared_ptr<Maze> _map;
        std::vector<std::shared_ptr<arcade::entity_t>> _body;
        arcade::Keys _currentDirection;
    };

} // namespace nibbler

#endif /* !SNAKE_HPP_ */
