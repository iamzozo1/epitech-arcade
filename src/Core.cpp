/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** Core
*/

#include <iostream>
#include <thread>
#include <chrono>
#include "Core.hpp"
#include "menu/Menu.hpp"

namespace arcade
{
    Core::~Core() {}

    std::vector<std::string> Core::getDirectroyList(std::string dirpath) const
    {
        SafeDirectoryLister lister;
        std::vector<std::string> fileList;

        try {
            lister.open(dirpath, false);
            while (true) {
                fileList.push_back(lister.get());
            }
        } catch (const NoMoreFileException&) {
            // End of directory reached
        } catch (const OpenDirectoryError& e) {
            std::cerr << "Error opening directory: " << e.what() << std::endl;
        }
        return fileList;
    }

    int Core::getGameIndex(std::string gameName) const
    {
        for (size_t i = 0; i < _gamesList.size(); ++i) {
            if (_gamesList[i] == gameName)
                return i;
        }
        return NOT_FOUND;
    }

    int Core::getGraphicLibIndex(std::string graphicLibName) const
    {
        for (size_t i = 0; i < _graphicLibList.size(); ++i) {
            if (_graphicLibList[i] == graphicLibName)
                return i;
        }
        return NOT_FOUND;
    }

    void Core::setNextGame()
    {
        if (_gamesList.empty())
            return;

        int currentIndex = getGameIndex(_currentGame ? _currentGame->getName() : "");
        if (currentIndex == NOT_FOUND)
            throw GameNotFoundError();
        int nextIndex = (currentIndex + 1) % _gamesList.size();

        try {
            _gameLoader = std::make_unique<DLLoader<IGameModule>>(std::string(GAMES_PATH) + std::string("/") + _gamesList[nextIndex]);
            _currentGame = std::shared_ptr<IGameModule>(_gameLoader->getInstance("entryPoint"));
        } catch (const std::exception& e) {
            std::cerr << "Error loading next game: " << e.what() << std::endl;
        }
    }

    void Core::setNextGraphicLib()
    {
        if (_graphicLibList.empty())
            return;

        int currentIndex = getGraphicLibIndex(_currentDisplay ? _currentDisplay->getName() : "");
        if (currentIndex == NOT_FOUND)
            throw GraphicLibNotFoundError();
        int nextIndex = (currentIndex + 1) % _graphicLibList.size();

        try {
            _graphicLibLoader = std::make_unique<DLLoader<IDisplayModule>>(std::string(GRAPHIC_LIBS_PATH) + std::string("/") + _graphicLibList[nextIndex]);
            _currentDisplay = std::shared_ptr<IDisplayModule>(_graphicLibLoader->getInstance("createDisplayInstance"));
        } catch (const std::exception& e) {
            std::cerr << "Error loading next graphic library: " << e.what() << " that is " << _graphicLibList[nextIndex] << std::endl;
        }
    }

    std::vector<arcade::Keys> Core::handleKeys(std::vector<arcade::Keys> keys)
    {
        for (auto key : keys) {
            if (key == arcade::Keys::QUIT) {
                _isRunning = false;
                break;
            }
        }
        if (keys.size() > 1 && keys[0] == arcade::Keys::MENU) {
            if (keys[1] == arcade::Keys::UP) {
                setNextGame();
            } else if (keys[1] == arcade::Keys::RIGHT) {
                setNextGraphicLib();
            }
            keys.clear();
        }
        return keys;
    }

    void Core::run(std::string defaultGraphLib)
    {
        _gamesList = getDirectroyList(GAMES_PATH);
        _graphicLibList = getDirectroyList(GRAPHIC_LIBS_PATH);

        if (getGraphicLibIndex(defaultGraphLib.substr(defaultGraphLib.find_last_of('/') + 1)) == NOT_FOUND)
            throw GraphicLibNotFoundError();

        _graphicLibLoader = std::make_unique<DLLoader<IDisplayModule>>(defaultGraphLib);
        auto menuGame = std::make_shared<Menu::Menu>();

        _currentDisplay = std::shared_ptr<IDisplayModule>(_graphicLibLoader->getInstance("createNcursesDisplayInstance"));
        _currentGame = menuGame;
        std::shared_ptr<Menu::Menu> menuReference = menuGame;

        _isRunning = true;

        while (_isRunning) {
            std::vector<arcade::Keys> keys = _currentDisplay->pollEvents();

            keys = handleKeys(keys);

            if (_isRunning) {
                _currentGame->update(keys);
                auto mapEntities = _currentGame->getMap();
                if (_currentGame == menuGame && menuReference->isGameSelected()) {
                    std::string selectedGamePath = menuReference->getSelectedGamePath();
                    std::cout << selectedGamePath << std::endl;
                    if (!std::filesystem::exists(selectedGamePath)) {
                        std::cerr << "Error: Game file does not exist: " << selectedGamePath << std::endl;
                        menuReference->resetGameSelection();
                    } else {
                        try {
                            _gameLoader = std::make_unique<DLLoader<IGameModule>>(selectedGamePath);
                            std::string entryPointName;

                            if (selectedGamePath.find("nibbler") != std::string::npos) {
                                entryPointName = "createNibblerGameInstance";
                            } else if (selectedGamePath.find("minesweeper") != std::string::npos) {
                                entryPointName = "createMinesweeperGameInstance";
                            } else {
                                entryPointName = "createGameInstance";
                            }
                            _currentGame = std::shared_ptr<IGameModule>(_gameLoader->getInstance(entryPointName));
                            menuReference->resetGameSelection();

                        } catch (const std::exception& e) {
                            std::cerr << "Error loading game: " << e.what() << std::endl;
                            menuReference->resetGameSelection();
                        }
                    }
                }

                if (_currentDisplay && !_currentGame->getMap().empty()) {
                    _currentDisplay->setMap(_currentGame->getMap());
                    _currentDisplay->display();
                } else {
                    std::cerr << "Warning: Cannot display - display module or map is empty" << std::endl;
                }
            }
        }
        // try {
        //     std::cout << "Cleaning up resources..." << std::endl;
        //     if (_currentDisplay) {
        //         _currentDisplay->setMap({});
        //     }
        //     _currentGame.reset();
        //     _gameLoaders.clear();
        //     menuGame.reset();
        //     _currentDisplay.reset();
        //     std::cout << "Cleanup complete" << std::endl;
        // } catch (const std::exception& e) {
        //     std::cerr << "Error during cleanup: " << e.what() << std::endl;
        // } catch (...) {
        //     std::cerr << "Unknown error during cleanup" << std::endl;
        // }
    }
} // namespace arcade