/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** Core
*/

#include "Core.hpp"

#include "ncurses/Ncurses.hpp"
#include "nibbler/Nibbler.hpp"
#include <iostream>

namespace arcade
{
    void Core::run()
    {
        std::cerr << "Initializing Ncurses and Nibbler" << std::endl;
        ncurses::Ncurses ncurse;

        std::cerr << "Ncurses initialized" << std::endl;
        nibbler::Nibbler nibbler;
        std::cerr << "Nibbler initialized" << std::endl;

        std::cerr << "Creating shared pointers for graphLib and game" << std::endl;
        std::shared_ptr<IDisplayModule> graphLib = std::make_shared<ncurses::Ncurses>();
        std::cerr << "Shared pointer for graphLib created" << std::endl;
        std::shared_ptr<IGameModule> game = std::make_shared<nibbler::Nibbler>();
        std::cerr << "Shared pointer for game created" << std::endl;
        std::cerr << "Initialization complete" << std::endl;

        bool isRunning = true;

        while (isRunning) {
            std::vector<arcade::Keys> keys = graphLib->pollEvents();
            std::cerr << "Polled events: ";
            for (auto key : keys) {
                std::cerr << static_cast<int>(key) << " ";
            }
            std::cerr << std::endl;

            game->update(keys);
            std::cerr << "Game updated" << std::endl;

            graphLib->setMap(game->getMap());
            std::cerr << "Map set" << std::endl;
            graphLib->display();
            std::cerr << "Display updated" << std::endl;

            for (auto key : keys) {
                if (key == arcade::Keys::QUIT) {
                    isRunning = false;
                    std::cerr << "Quit key pressed, exiting loop" << std::endl;
                }
            }
        }
    }
} // namespace arcade
