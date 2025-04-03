/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** main
*/

#include "Core.hpp"
#include <exception>
#include <iostream>

int main(int argc, char** argv) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <argument>" << std::endl;
        return 1;
    }

    arcade::Core c = arcade::Core();

    try {
        c.run(argv[1]);
    } catch (const std::exception& e) {
        std::cerr << e.what() << std::endl;
    }
    return 0;
}