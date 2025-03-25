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
        ncurses::Ncurses ncurse;
        nibbler::Nibbler nibbler;

        std::shared_ptr<IDisplayModule> graphLib = std::make_shared<ncurses::Ncurses>();
        std::shared_ptr<IGameModule> game = std::make_shared<nibbler::Nibbler>();

        bool isRunning = true;

        while (isRunning) {
            std::vector<arcade::Keys> keys = graphLib->pollEvents();

            game->update(keys);

            graphLib->setMap(game->getMap());
            graphLib->display();

            for (auto key : keys) {
                if (key == arcade::Keys::QUIT) {
                    isRunning = false;
                }
            }
        }
    }
} // namespace arcade
