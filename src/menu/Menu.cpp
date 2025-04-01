/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** Menu
*/

#include <iostream>
#include "../include/menu/Menu.hpp"

namespace Menu
{
    Menu::Menu() {}

    std::string Menu::getName() const
    {
        return "Menu";
    }

    std::vector<std::shared_ptr<arcade::entity_t>> Menu::getMap() const
    {
        return _entities;
    }
    void Menu::update(std::vector<arcade::Keys> keys)
    {
        return;
    }
}