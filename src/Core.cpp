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
#include <iostream>

namespace arcade
{
    void Core::run()
    {
        ncurses::Ncurses ncurse;
        nibbler::Nibbler nibbler;

        std::shared_ptr<IDisplayModule> graphLib = std::make_shared<ncurses::Ncurses>();
        std::shared_ptr<IGameModule> game = std::make_shared<nibbler::Nibbler>();
        std::shared_ptr<IGameModule> game2 = std::make_shared<minesweeper::Minesweeper>();

        bool isRunning = true;

        while (isRunning) {
            std::vector<arcade::Keys> keys = graphLib->pollEvents();

            game2->update(keys);

            graphLib->setMap(game2->getMap());
            graphLib->display();

            for (auto key : keys) {
                if (key == arcade::Keys::QUIT) {
                    isRunning = false;
                }
            }
        }
    }
} // namespace arcade
