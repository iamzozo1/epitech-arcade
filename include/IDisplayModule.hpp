/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** IDisplayModule
*/

#ifndef IDISPLAYMODULE_HPP_
    #define IDISPLAYMODULE_HPP_

    #include <string>
    #include <vector>
    #include <memory>
    #include "keys.hpp"
    #include "IEntity.hpp"

namespace arcade
{
    class IDisplayModule {
        public:
            virtual ~IDisplayModule() = default;

            virtual const std::string getName() const = 0; // necessaire ? vient du BS

            virtual void setScore(int newScore) = 0;
            virtual void setLifes(int newLifes) = 0;
            virtual void setMap(std::vector<std::shared_ptr<arcade::IEntity>> map) = 0;

            virtual arcade::Keys pollEvents() = 0;
            virtual void display() = 0;
    };
} // namespace arcade


#endif /* !IDISPLAYMODULE_HPP_ */
