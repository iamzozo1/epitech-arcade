/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** IEntity
*/

#ifndef IENTITY_HPP_
    #define IENTITY_HPP_
    #include <string>

namespace arcade
{
    enum EntityType
    {
        WALL,
        PLAYER,
        EMPTY,
        FOOD,
        TEXT,
        ENEMY
    };

    struct Position
    {
        int x;
        int y;
    };

    class IEntity
    {
        public:
            virtual ~IEntity() = default;

            virtual std::string getSpriteName() const = 0;
            virtual unsigned int getOpacity() const = 0;
            virtual Position &getPosition() const = 0;
            virtual std::string getText() const = 0;
            virtual EntityType getType() const = 0;
            virtual unsigned int getId() const = 0;

            virtual void setPosition(arcade::Position &pos) = 0;
            virtual void setSpriteName(std::string newName) = 0;
            virtual void setType(arcade::EntityType newType) = 0;
            virtual void setOpacity(unsigned int newOpacity) = 0;
            virtual void setText(std::string newText) = 0;

            virtual bool isAtPosition(arcade::Position &pos) const = 0;
    };
} // namespace nibbler

#endif /* !ENTITY_HPP_ */
