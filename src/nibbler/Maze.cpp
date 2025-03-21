/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** Maze
*/

#include "Maze.hpp"
#include <cstdlib>

namespace nibbler {

    void Maze::udpatePosElement(Position &pos, MapElements el)
    {
        if (pos.y > _map.size() || _map[0].size() < pos.x)
            throw UpdatePosElementOutofRangeError();
        if (_map[pos.y][pos.x] == WALL)
            throw UpdatePosElementForbiddenError();
        _map[pos.y][pos.x] = el;
    }

    void Maze::createFood()
    {
        std::vector<Position> emptyPositions;

        for (unsigned int y = 0; y < _map.size(); y++) {
            for (unsigned int x = 0; x < _map[y].size(); x++) {
                if (_map[y][x] == EMPTY) {
                    emptyPositions.push_back({x, y});
                }
            }
        }

        if (emptyPositions.empty()) {
            throw NoEmptyPositionError();
        }
        udpatePosElement(emptyPositions[(std::rand() % emptyPositions.size())], FOOD);
    }

    Maze::Maze()
    {
        std::vector<MapElements> newLine;

        auto addElement = [&](unsigned int size, MapElements element) {
            std::vector<MapElements> newLine;

            for (unsigned int width = 0; width < size; width++) {
                newLine.push_back(element);
            }
            return newLine;
        };

        _map.push_back(addElement(DEFAULT_MAP_WIDTH, WALL));
        for (unsigned int height = 1; height < DEFAULT_MAP_HEIGHT - 1; height++) {
            newLine = addElement(DEFAULT_MAP_WIDTH - 1, EMPTY);
            newLine[0] = WALL;
            newLine.push_back(WALL);
            _map.push_back(newLine);
        }
        _map.push_back(addElement(DEFAULT_MAP_WIDTH, WALL));

        // _snake = std::make_unique<Snake>(_map);
    }

} // namespace nibbler
