/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** Entity
*/

#ifndef ENTITY_HPP_
    #define ENTITY_HPP_
    #include <string>

    #define FOOD_SPRITE_NAME "food.png"
    #define SNAKE_SPRITE_NAME "snake.png"

namespace arcade
{
    enum ElementType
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

    class Entity
    {
        public:
            Entity(std::string elementName, Position pos = {0, 0});
            Entity(ElementType type, Position pos = {0, 0});
            ~Entity() = default;

            std::string getSpriteName() const { return _spriteName; }
            // unsigned int getOpacity() const { return _opacity; }
            Position &getPosition() const { return _pos; }
            std::string getText() const { return _text; }
            ElementType getType() const { return _type; }
            unsigned int getId() const { return _id; }

            void setPosition(arcade::Position &pos);
            void setSpriteName(std::string newName) { _spriteName = newName; };
            void setType(arcade::ElementType newType) { _type = newType; };

            bool isAtPosition(arcade::Position &pos) const;

        private:
            static int counter;
            unsigned int _id;
            std::string _spriteName;
            // unsigned int _opacity;
            Position &_pos;
            unsigned int _color; // either #RRGGBB or #RRGGBBOO
            std::string _text;
            ElementType _type;
    };
} // namespace nibbler

#endif /* !ENTITY_HPP_ */
