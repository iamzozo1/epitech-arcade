/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** Core
*/

#include "Core.hpp"

#include "ncurses/Ncurses.hpp"
#include "nibbler/Nibbler.hpp"
#include "minesweeper/Minesweeper.hpp"
#include "sdl2/SDL2.hpp"
#include <iostream>

namespace arcade
{
    void Core::run()
    {
        ncurses::Ncurses ncurse;
        nibbler::Nibbler nibbler;

        std::shared_ptr<IDisplayModule> graphLib = std::make_shared<ncurses::Ncurses>();
        std::shared_ptr<IDisplayModule> graphLib2 = std::make_shared<sdl::SDL2>();
        std::shared_ptr<IGameModule> game = std::make_shared<nibbler::Nibbler>();
        std::shared_ptr<IGameModule> game2 = std::make_shared<minesweeper::Minesweeper>();

        bool isRunning = true;

        while (isRunning) {
            std::vector<arcade::Keys> keys = graphLib2->pollEvents();

            game->update(keys);

            graphLib2->setMap(game->getMap());
            graphLib2->display();

            for (auto key : keys) {
                if (key == arcade::Keys::QUIT) {
                    isRunning = false;
                }
            }
        }
    }
} // namespace arcade
