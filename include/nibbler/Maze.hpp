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
    #include "mapElements.hpp"
    #include "Error.hpp"

    #define DEFAULT_MAP_WIDTH 10
    #define DEFAULT_MAP_HEIGHT 14

namespace nibbler
{
    struct Position
    {
        unsigned int x;
        unsigned int y;
    };

    class Maze {
        public:
            Maze();

            // Snake& getSnake() { return *_snake; }
            MapElements getMapElement(Position pos) const { return _map[pos.y][pos.x]; };
            void udpatePosElement(Position &pos, MapElements el);
            unsigned int getMapHeight() const { _map.size(); };
            unsigned int getMapWidth() const { _map[0].size(); };
            std::vector<std::vector<MapElements>> getMap() const { return _map; }
            void createFood();

        private:
            std::vector<std::vector<MapElements>> _map;
            // std::unique_ptr<Snake> _snake;

    };

} // namespace nibbler

#endif /* !MAZE_HPP_ */
