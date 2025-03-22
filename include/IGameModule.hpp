/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** IGameModule
*/

#ifndef IGAMEMODULE_HPP_
    #define IGAMEMODULE_HPP_

    #include <vector>
    #include <memory>
    #include "IEntity.hpp"
    #include "keys.hpp"
    #include "Clock.hpp"

namespace arcade
{
    class IGameModule {
        public:
            virtual ~IGameModule() = default;

            virtual std::vector<std::shared_ptr<arcade::IEntity>> getMap() const = 0;
            virtual unsigned int getPoints() const = 0;
            virtual arcade::Clock& getClock() const = 0; //pas sûr que ce soit necesaire
            virtual int getLifeNb() const = 0;
            virtual std::string getName() const = 0;

            virtual void update(arcade::Keys key = arcade::NO_KEY_PRESSED) = 0;

        protected:
        private:
    };
} // namespace arcade


#endif /* !IGAMEMODULE_HPP_ */
