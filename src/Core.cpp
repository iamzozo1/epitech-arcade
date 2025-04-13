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
    /**
     * @brief Constructs a Core object.
     *
     * The constructor initializes the Core class, setting up the necessary data structures
     * and variables required for managing games and graphic libraries. It prepares the
     * environment for loading and switching between games and graphic libraries.
     */
    Core::Core() : _isRunning(false), _gameLoader(nullptr), _graphicLibLoader(nullptr), _currentDisplay(nullptr), _currentGame(nullptr) {}

    /**
     * @brief Destroys the Core object.
     *
     * The destructor ensures proper cleanup of resources, including unloading any
     * dynamically loaded games or graphic libraries. It releases memory and handles
     * any necessary teardown operations to avoid resource leaks.
     */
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
            _currentGame.reset();
            if (_currentDisplay)
                _currentDisplay->setMap({});
            _gameLoader = std::make_unique<DLLoader<IGameModule>>(std::string(GAMES_PATH) + std::string("/") + _gamesList[nextIndex]);
            _currentGame = std::shared_ptr<IGameModule>(_gameLoader->getInstance("entryPoint"));
            _currentDisplay->setMap(_currentGame->getMap());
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
            _currentDisplay.reset();
            _graphicLibLoader = std::make_unique<DLLoader<IDisplayModule>>(std::string(GRAPHIC_LIBS_PATH) + std::string("/") + _graphicLibList[nextIndex]);
            _currentDisplay = std::shared_ptr<IDisplayModule>(_graphicLibLoader->getInstance("entryPoint"));
            _currentDisplay->setMap(_currentGame->getMap());
        } catch (const std::exception& e) {
            std::cerr << "Error loading next graphic library: " << e.what() << " that is " << _graphicLibList[nextIndex] << std::endl;
        }
    }

    std::vector<arcade::Keys> Core::handleKeys(std::vector<arcade::Keys> keys)
    {
        for (auto key : keys) {
            if (key == arcade::Keys::QUIT) {
                _currentGame.reset();
                _menuGame.reset();
                _currentDisplay.reset();
                _gameLoader.reset();
                _menuLoader.reset();
                _graphicLibLoader.reset();
                _isRunning = false;
                break;
            }
            if (key == arcade::Keys::MENU && keys.size() == 1) {
                loadMenuGame();
                break;
            }
        }
        if (keys.size() > 1 && keys[0] == arcade::Keys::MENU) {
            if (keys[1] == arcade::Keys::UP) {
                setNextGraphicLib();
            } else if (keys[1] == arcade::Keys::RIGHT) {
                std::cout << _currentGame->getName() << std::endl;
                if (_currentGame->getName() != "Menu")
                    setNextGame();
            } else {
                return keys;
            }
            keys.clear();
        }
        return keys;
    }

    void Core::loadMenuGame()
    {
        try {
            std::string menuPath = "";
            for (const auto& game : _gamesList) {
                if (game.find("menu") != std::string::npos) {
                    menuPath = std::string(GAMES_PATH) + std::string("/") + game;
                    break;
                }
            }

            if (menuPath.empty()) {
                std::cerr << "Menu game not found in games directory" << std::endl;
                return;
            }

            _menuLoader = std::make_unique<DLLoader<IGameModule>>(menuPath);
            _menuGame = std::shared_ptr<IGameModule>(_menuLoader->getInstance("entryPoint"));

            if (_menuGame) {
                _currentGame = _menuGame;
                if (_currentDisplay) {
                    _currentDisplay->setMap(_currentGame->getMap());
                }
            }
        } catch (const std::exception& e) {
            std::cerr << "Error loading menu game: " << e.what() << std::endl;
        }
    }

    void Core::loadMenuGame()
    {
        try {
            std::string menuPath = "";
            for (const auto& game : _gamesList) {
                if (game.find("menu") != std::string::npos) {
                    menuPath = std::string(GAMES_PATH) + std::string("/") + game;
                    break;
                }
            }

            if (menuPath.empty()) {
                std::cerr << "Menu game not found in games directory" << std::endl;
                return;
            }

            _menuLoader = std::make_unique<DLLoader<IGameModule>>(menuPath);
            _menuGame = std::shared_ptr<IGameModule>(_menuLoader->getInstance("entryPoint"));

            if (_menuGame) {
                _currentGame = _menuGame;
                if (_currentDisplay) {
                    _currentDisplay->setMap(_currentGame->getMap());
                }
            }
        } catch (const std::exception& e) {
            std::cerr << "Error loading menu game: " << e.what() << std::endl;
        }
    }

    /**
     * @brief Main execution loop for the Core class.
     *
     * This function initializes the list of available games and graphic libraries by scanning their respective directories.
     * It then loads the default graphic library and sets up the menu as the initial game.
     * The function enters a loop that continues running as long as `_isRunning` is true.
     *
     * Within the loop:
     * - It polls events from the current display module.
     * - Handles the input keys using the `handleKeys` function.
     * - Updates the current game state based on the input keys.
     * - Retrieves and processes the map entities from the current game.
     * - If the menu game is active and a game is selected, it validates the selected game's file path.
     *
     * If the selected game file does not exist, an error is logged, and the game selection is reset.
     *
     * @param defaultGraphLib The path to the default graphic library to load.
     * @throws GraphicLibNotFoundError If the specified graphic library is not found.
     */
    void Core::run(std::string defaultGraphLib)
    {
        _gamesList = getDirectroyList(GAMES_PATH);
        _graphicLibList = getDirectroyList(GRAPHIC_LIBS_PATH);

        if (getGraphicLibIndex(defaultGraphLib.substr(defaultGraphLib.find_last_of('/') + 1)) == NOT_FOUND)
            throw GraphicLibNotFoundError();

        _graphicLibLoader = std::make_unique<DLLoader<IDisplayModule>>(defaultGraphLib);
        _currentDisplay = std::shared_ptr<IDisplayModule>(_graphicLibLoader->getInstance("entryPoint"));
        loadMenuGame();

        if (!_currentGame) {
            if (!_gamesList.empty()) {
                try {
                    _gameLoader = std::make_unique<DLLoader<IGameModule>>(std::string(GAMES_PATH) + "/" + _gamesList[0]);
                    _currentGame = std::shared_ptr<IGameModule>(_gameLoader->getInstance("entryPoint"));
                } catch (const std::exception& e) {
                    std::cerr << "Failed to load first game: " << e.what() << std::endl;
                    throw GameNotFoundError();
                }
            } else {
                throw GameNotFoundError();
            }
        }

        _isRunning = true;

        while (_isRunning) {
            std::vector<arcade::Keys> keys = _currentDisplay->pollEvents();

            keys = handleKeys(keys);

            if (_isRunning) {
                _currentGame->update(keys);
                auto mapEntities = _currentGame->getMap();

                if (_currentGame == _menuGame) {
                    auto menuGame = std::dynamic_pointer_cast<Menu::Menu>(_currentGame);
                    if (menuGame && menuGame->isGameSelected()) {
                        std::string selectedGamePath = menuGame->getSelectedGamePath();
                        if (!std::filesystem::exists(selectedGamePath)) {
                            std::cerr << "Error: Game file does not exist: " << selectedGamePath << std::endl;
                            menuGame->resetGameSelection();
                        } else {
                            try {
                                _gameLoader = std::make_unique<DLLoader<IGameModule>>(selectedGamePath);
                                _currentGame = std::shared_ptr<IGameModule>(_gameLoader->getInstance("entryPoint"));
                                menuGame->resetGameSelection();
                            } catch (const std::exception& e) {
                                std::cerr << "Error loading game: " << e.what() << std::endl;
                                menuGame->resetGameSelection();
                            }
                        }
                    }

                    if (menuGame && menuGame->isGraphicLibSelected()) {
                        std::string selectedLibPath = menuGame->getSelectedGraphicLibPath();
                        if (!std::filesystem::exists(selectedLibPath)) {
                            std::cerr << "Error: Graphic library file does not exist: " << selectedLibPath << std::endl;
                        } else {
                            try {
                                auto currentGame = _currentGame;
                                _currentDisplay.reset();
                                _graphicLibLoader = std::make_unique<DLLoader<IDisplayModule>>(selectedLibPath);
                                _currentDisplay = std::shared_ptr<IDisplayModule>(_graphicLibLoader->getInstance("entryPoint"));
                                _currentDisplay->setMap(currentGame->getMap());
                            } catch (const std::exception& e) {
                                std::cerr << "Error loading graphic library: " << e.what() << std::endl;
                            }
                        }
                        menuGame->resetGraphicLibSelection();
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
    }
} // namespace arcade