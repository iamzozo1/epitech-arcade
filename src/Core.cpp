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
#include <thread>
#include <chrono>

namespace arcade
{
    Core::~Core() {}
    void Core::run()
    {
        auto ncursesLoader = std::make_unique<DLLoader<IDisplayModule>>("./lib/arcade_ncurses.so");
        auto openglLoader = std::make_unique<DLLoader<IDisplayModule>>("./lib/arcade_opengl.so");

        auto ncursesLib = std::shared_ptr<IDisplayModule>(ncursesLoader->getInstance("createNcursesDisplayInstance"));
        auto openglLib = std::shared_ptr<IDisplayModule>(openglLoader->getInstance("createOpenGLDisplayInstance"));

        auto nibblerGame = std::make_shared<nibbler::Nibbler>();
        auto minesweeperGame = std::make_shared<minesweeper::Minesweeper>();
        auto menuGame = std::make_shared<Menu::Menu>();

        std::shared_ptr<IDisplayModule> currentDisplay = openglLib;
        std::shared_ptr<IGameModule> currentGame = menuGame;
        std::shared_ptr<Menu::Menu> menuReference = menuGame;
        std::vector<std::unique_ptr<DLLoader<IGameModule>>> gameLoaders;
        
        bool isRunning = true;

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
                } else if (key == arcade::Keys::M) {
                    currentGame = menuGame;
                }
            }

            if (isRunning) {
                currentGame->update(keys);
                auto mapEntities = currentGame->getMap();
                if (currentGame == menuGame && menuReference->isGameSelected()) {
                    std::string selectedGamePath = menuReference->getSelectedGamePath();
                    if (!std::filesystem::exists(selectedGamePath)) {
                        std::cerr << "Error: Game file does not exist: " << selectedGamePath << std::endl;
                        menuReference->resetGameSelection();
                    } else {
                        try {
                            auto gameLoader = std::make_unique<DLLoader<IGameModule>>(selectedGamePath);
                            std::string entryPointName;
                            
                            if (selectedGamePath.find("nibbler") != std::string::npos) {
                                entryPointName = "createNibblerGameInstance";
                            } else if (selectedGamePath.find("minesweeper") != std::string::npos) {
                                entryPointName = "createMinesweeperGameInstance";
                            } else {
                                entryPointName = "createGameInstance";
                            }
                            std::shared_ptr<IGameModule> gameInstance(gameLoader->getInstance(entryPointName));
                            auto gameEntities = gameInstance->getMap();
                            currentGame = gameInstance;
                            gameLoaders.push_back(std::move(gameLoader));
                            menuReference->resetGameSelection();
                            
                        } catch (const std::exception& e) {
                            std::cerr << "Error loading game: " << e.what() << std::endl;
                            menuReference->resetGameSelection();
                        }
                    }
                }
                
                if (currentDisplay && !currentGame->getMap().empty()) {
                    currentDisplay->setMap(currentGame->getMap());
                    currentDisplay->display();
                } else {
                    std::cerr << "Warning: Cannot display - display module or map is empty" << std::endl;
                }
            }
        }
        try {
            std::cout << "Cleaning up resources..." << std::endl;
            if (currentDisplay) {
                currentDisplay->setMap({});
            }
            currentGame.reset();
            gameLoaders.clear();
            menuGame.reset();
            minesweeperGame.reset();
            nibblerGame.reset();
            currentDisplay.reset();
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
            ncursesLib.reset();
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
            openglLib.reset();
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
            openglLoader.reset();
            ncursesLoader.reset();
            std::cout << "Cleanup complete" << std::endl;
        } catch (const std::exception& e) {
            std::cerr << "Error during cleanup: " << e.what() << std::endl;
        } catch (...) {
            std::cerr << "Unknown error during cleanup" << std::endl;
        }
    }
} // namespace arcade