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
#include "DLLoader.hpp"

namespace arcade
{
    void Core::run()
    {
        // Create DLLoader for display modules
        DLLoader<IDisplayModule> displayLoader;
        
        // Load display modules
        auto ncurseLib = displayLoader.getInstance("./lib/arcade_ncurses.so");
        auto openglLib = displayLoader.getInstance("./lib/arcade_opengl.so");
        
        // Load game modules
        std::shared_ptr<IGameModule> game = std::make_shared<nibbler::Nibbler>();
        std::shared_ptr<IGameModule> game2 = std::make_shared<minesweeper::Minesweeper>();

        // Start with OpenGL as default
        std::shared_ptr<IDisplayModule> currentDisplay = openglLib;
        
        bool isRunning = true;

        while (isRunning) {
            std::vector<arcade::Keys> keys = currentDisplay->pollEvents();

            game2->update(keys);
            currentDisplay->setMap(game2->getMap());
            currentDisplay->display();

            for (auto key : keys) {
                if (key == arcade::Keys::QUIT) {
                    isRunning = false;
                } else if (key == arcade::Keys::N) {
                    currentDisplay = ncurseLib;
                } else if (key == arcade::Keys::O) {
                    currentDisplay = openglLib;
                }
            }
        }
    }
} // namespace arcade
