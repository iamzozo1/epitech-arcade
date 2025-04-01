/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** Menu
*/

#ifndef MENU_HPP_
#define MENU_HPP_

#include <vector>
#include <memory>
#include <random>
#include <ctime>
#include "../IGameModule.hpp"
#include "../entity.hpp"
#include "../keys.hpp"
#include "../Error.hpp"
#include "../Clock.hpp"

namespace Menu
{
    class Menu : public arcade::IGameModule {
        public:
            Menu();
            std::vector<std::shared_ptr<arcade::entity_t>> getMap() const override;
            std::string getName() const override;
            void update(std::vector<arcade::Keys> keys) override;
        private:
            std::vector<std::shared_ptr<arcade::entity_t>> _entities;
    };
}

extern "C" {
}

#endif