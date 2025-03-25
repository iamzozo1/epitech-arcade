/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** entity_t
*/

#ifndef IENTITY_HPP_
    #define IENTITY_HPP_
    #include <string>
    #include <memory>
    #include <vector>

namespace arcade
{
    struct Position
    {
        int x;
        int y;
    };

    typedef struct entity_s
    {
        static int counter;
        unsigned int id;
        std::string assetName;
        unsigned int opacity;
        std::shared_ptr<Position> pos;
        unsigned int color;
        std::string text;
        unsigned int points;
        int life;
        int rotation;
        std::vector<char> asciiDisplay;
    } entity_t;

    entity_t initEntity(std::string assetName, std::vector<char> asciiDisplay, Position &pos);
} // namespace nibbler

#endif /* !ENTITY_HPP_ */
