/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** main
*/

#include "Core.hpp"
#include <exception>
#include <iostream>

int main() {

    arcade::Core c = arcade::Core();

    try {
        c.run();
    } catch (const std::exception& e) {
        std::cerr << e.what() << std::endl;
    }
    return 0;
}