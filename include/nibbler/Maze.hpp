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
    #include <fstream>
    #include "entity.hpp"
    #include "Error.hpp"


    #define DEFAULT_SNAKE_SIZE 4
    #define MIN_MAP_HEIGHT 4
    #define MIN_MAP_WIDTH 7
    #define DEFAULT_MAP_WIDTH 14
    #define DEFAULT_MAP_HEIGHT 14
    #define GAME_OVER_MAP_HEIGHT 10
    #define GAME_OVER_MAP_WIDTH 25
    #define DEFAULT_FOOD_NUMBER 8
    #define MIN_OBSTACLE_NUMBER 5

    #define ASCII_BODY_DISPLAY {'-', '|'}
    #define ASCII_HEAD_DISPLAY {'H'}
    #define ASCII_WALL_DISPLAY {'#'}
    #define ASCII_EMPTY_DISPLAY {' '}
    #define ASCII_FOOD_DISPLAY {'@'}

    #define FILE_WALL '#'
    #define FILE_FOOD '@'
    #define FILE_EMPTY ' '

    #define GAME_OVER_TEXT "Game Over"

    #define SNAKE_HEAD_SPRITE "assets/nibbler/snake-head.png"
    #define SNAKE_BODY_SPRITE "assets/nibbler/snake-body.png"
    #define SNAKE_TAIL_SPRITE "assets/nibbler/snake-tail.png"
    #define WALL_SPRITE "assets/nibbler/wall.png"
    #define EMPTY_SPRITE "assets/nibbler/empty.png"
    #define FOOD_SPRITE "assets/nibbler/apple.png"

    #define LEVELS_PATH "assets/nibbler/levels/lvl"

    #define FOOD_HEX_COLOR 0xFF0000
    #define SNAKE_HEX_COLOR 0x00FF00

namespace nibbler
{
    class Maze
    {
    public:
        Maze();

        void udpatePosElement(arcade::Position &pos, std::shared_ptr<arcade::entity_t> el, bool eraseOldElement = false);
        unsigned int getMapHeight() const { return _height; };
        unsigned int getMapWidth() const { return _width; };
        std::vector<std::shared_ptr<arcade::entity_t>> getElements() const { return _elements; }
        unsigned int getElementIndex(unsigned int elementId) const;
        std::shared_ptr<arcade::entity_t> getElementAtPos(arcade::Position &pos) const;
        unsigned int getLevel() const { return _levelNb; };

        void createFood();
        void addElement(std::shared_ptr<arcade::entity_t> e);
        bool moveIsPossible(arcade::Position &pos, std::shared_ptr<arcade::entity_t> el, bool bodyBlocking = false);

        void createGameOverMap();
        bool levelIsOver() const;
        void createNextLevel();

    private:
        void initRandomMap();
        void createMapBorder(unsigned int height, unsigned int witdth);

        std::vector<std::shared_ptr<arcade::entity_t>> _elements;
        unsigned int _height;
        unsigned int _width;
        unsigned int _levelNb;
        // std::unique_ptr<Snake> _snake;
    };

} // namespace nibbler

#endif /* !MAZE_HPP_ */
