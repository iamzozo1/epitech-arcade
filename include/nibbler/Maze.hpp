/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** Maze
*/

#ifndef MAZE_HPP_
#define MAZE_HPP_

#include <memory>
#include <vector>
#include "Entity.hpp"
#include "Error.hpp"

#define DEFAULT_MAP_WIDTH 10
#define DEFAULT_MAP_HEIGHT 14

namespace nibbler
{
    class Maze
    {
    public:
        Maze(unsigned int height = DEFAULT_MAP_HEIGHT, unsigned int width = DEFAULT_MAP_WIDTH);

        // Snake& getSnake() { return *_snake; }
        void udpatePosElement(arcade::Position &pos, std::shared_ptr<arcade::IEntity> el);
        unsigned int getMapHeight() const { return _height; };
        unsigned int getMapWidth() const { return _width; };
        std::vector<std::shared_ptr<arcade::IEntity>> getElements() const { return _elements; }
        unsigned int getElementIndex(unsigned int elementId) const;
        std::shared_ptr<arcade::IEntity> getElementAtPos(arcade::Position &pos) const;

        void createFood();

    private:
        std::vector<std::shared_ptr<arcade::IEntity>> _elements;
        unsigned int _height;
        unsigned int _width;
        // std::unique_ptr<Snake> _snake;
    };

} // namespace nibbler

#endif /* !MAZE_HPP_ */
