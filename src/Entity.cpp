/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** Entity
*/

#include "Entity.hpp"

namespace arcade
{
    int arcade::Entity::counter = 0;

    Entity::Entity(std::string elementName, Position pos) : _spriteName(elementName), _pos(pos), _type(PLAYER), _id(counter++)
    {
    }

    Entity::Entity(ElementType type, Position pos) : _type(type), _pos(pos), _id(counter++)
    {
    }

    bool Entity::isAtPosition(Position &pos) const
    {
        return _pos.x == pos.x && _pos.y == pos.y;
    }

    void Entity::setPosition(Position &pos)
    {
        _pos.x = pos.x;
        _pos.y = pos.y;
    }

} // namespace arcade
