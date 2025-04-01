/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** Core
*/

#include "Core.hpp"
#include "ncurses/Ncurses.hpp"
#include "opengl/OpenGL.hpp"
#include "nibbler/Nibbler.hpp"
#include "minesweeper/Minesweeper.hpp"
#include "menu/Menu.hpp"
#include "DLLoader.hpp"
#include <iostream>
#include "DLLoader.hpp"

namespace arcade
{
    void Core::run()
    {
        auto ncursesLoader = std::make_unique<DLLoader<IDisplayModule>>("./lib/arcade_ncurses.so");
        auto openglLoader = std::make_unique<DLLoader<IDisplayModule>>("./lib/arcade_opengl.so");

        auto ncursesLib = std::shared_ptr<IDisplayModule>(ncursesLoader->getInstance("createNcursesDisplayInstance"));
        auto openglLib = std::shared_ptr<IDisplayModule>(openglLoader->getInstance("createOpenGLDisplayInstance"));

        auto nibblerGame = std::make_shared<nibbler::Nibbler>();
        auto minesweeperGame = std::make_shared<minesweeper::Minesweeper>();
        auto menuGame = std::make_shared<Menu::Menu>();

        std::shared_ptr<IDisplayModule> currentDisplay = openglLib;  // Changed to OpenGL
        std::shared_ptr<IGameModule> currentGame = menuGame;

        bool isRunning = true;

        std::cout << "Arcade starting with OpenGL display." << std::endl;
        std::cout << "Press 'n' for Ncurses, 'o' for OpenGL" << std::endl;

        while (isRunning) {
            std::vector<arcade::Keys> keys = currentDisplay->pollEvents();

            for (auto key : keys) {
                if (key == arcade::Keys::QUIT) {
                    isRunning = false;
                    break;
                } else if (key == arcade::Keys::N && currentDisplay != ncursesLib) {
                    currentDisplay = ncursesLib;
                } else if (key == arcade::Keys::O && currentDisplay != openglLib) {
                    currentDisplay = openglLib;
                }
            }

            if (isRunning) {
                currentGame->update(keys);
                currentDisplay->setMap(currentGame->getMap());
                currentDisplay->display();
            }
        }
    }
} // namespace arcade
