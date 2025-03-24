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
    #include "entity.hpp"
    #include "keys.hpp"
    #include "Clock.hpp"

namespace arcade
{
    class IGameModule {
        public:
            virtual ~IGameModule() = default;

            virtual std::vector<std::shared_ptr<arcade::entity_t>> getMap() const = 0;
            virtual std::string getName() const = 0;

            virtual void update(std::vector<arcade::Keys> keys) = 0;

        protected:
        private:
    };
} // namespace arcade


#endif /* !IGAMEMODULE_HPP_ */
