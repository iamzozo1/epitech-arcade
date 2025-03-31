/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** entity
*/

#include "entity.hpp"

namespace arcade
{
    int entity_t::counter = 1;

    entity_t initEntity(std::string assetName, std::vector<char> asciiDisplay, Position &pos)
    {
        entity_t e = {0};

        e.assetName = assetName;
        e.asciiDisplay = asciiDisplay;
        e.pos = std::make_shared<Position>(pos);
        e.id = entity_t::counter;
        e.opacity = 100;
        e.color = 0xFFFFFF;
        entity_t::counter++;

        return e;
    }
} // namespace arcade
