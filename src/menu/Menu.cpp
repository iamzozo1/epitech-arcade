/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** Menu
*/

#include <iostream>
#include <filesystem>
#include <algorithm>
#include "../include/menu/Menu.hpp"

namespace Menu
{
    const int TITLE_X = 4;  // Centré au lieu de 0
    const int TITLE_Y = 0;
    const int TITLE_GAME_LIST_SPACING = 2;  // Plus d'espace sous le titre
    const int GAME_LIST_INDENT = 2;  // Indenté au lieu de 0
    const int GAME_LIST_SPACING = 1;  // Plus d'espace entre les jeux

    const int TITLE_WIDTH = 0;
    const int TITLE_HEIGHT = 1;
    const int GAME_ITEM_HEIGHT = 1;
    const int MAX_GAME_ITEM_WIDTH = 15;
    
    // Centrer la section des bibliothèques
    const int LIBS_TITLE_X = 16;    // Ajusté à 20 au lieu de 15
    const int LIBS_TITLE_Y = 0;
    const int LIBS_LIST_INDENT = 15; // Réduire de 19 à 16
    const int LIBS_LIST_SPACING = 0; 

    Menu::Menu() : _selectedIndex(0), _activeSection(GAMES_SECTION), _gameSelected(false), 
           _graphicLibSelected(false), _currentSelectedGame(""), _currentSelectedLib("")
    {
        arcade::Position titlePos = {TITLE_X, TITLE_Y};
        auto titleEntity = std::make_shared<arcade::entity_t>(arcade::initEntity("title", {}, titlePos));
        titleEntity->text = "ARCADE";
        titleEntity->color = 4;
        _entities.push_back(titleEntity);

        arcade::Position libsTitlePos = {LIBS_TITLE_X, LIBS_TITLE_Y};
        auto libsTitleEntity = std::make_shared<arcade::entity_t>(arcade::initEntity("libs_title", {}, libsTitlePos));
        libsTitleEntity->text = "GRAPHICS LIBS";
        libsTitleEntity->color = 4;
        _entities.push_back(libsTitleEntity);

        scanAvailableGames();
        scanAvailableGraphicLibs();
        updateGameList();
        updateGraphicLibsList();
    }

    void Menu::scanAvailableGraphicLibs()
    {
        _graphicLibFiles.clear();

        if (!std::filesystem::exists(GRAPHIC_LIBS_PATH) || !std::filesystem::is_directory(GRAPHIC_LIBS_PATH)) {
            std::cerr << "Directory " << GRAPHIC_LIBS_PATH << " not found or is not a directory" << std::endl;
            return;
        }

        for (const auto& entry : std::filesystem::directory_iterator(GRAPHIC_LIBS_PATH)) {
            if (entry.is_regular_file()) {
                std::string filename = entry.path().filename().string();
                if (filename.size() > 3 && filename.substr(filename.size() - 3) == ".so") {
                    std::string libName = filename;
                    size_t prefixPos = libName.find("arcade_");
                    if (prefixPos != std::string::npos) {
                        libName = libName.substr(prefixPos + 7); // Enleve "arcade_"
                    }
                    size_t extPos = libName.find(".so");
                    if (extPos != std::string::npos) {
                        libName = libName.substr(0, extPos); // Enleve ".so"
                    }

                    if (!libName.empty()) {
                        libName[0] = std::toupper(libName[0]);
                    }

                    _graphicLibFiles.push_back({libName, entry.path().string()});
                }
            }
        }
    }

    void Menu::updateGraphicLibsList()
    {
        _entities.erase(
            std::remove_if(_entities.begin(), _entities.end(),
                [](const std::shared_ptr<arcade::entity_t>& entity) {
                    return entity->assetName.find("lib_") == 0;
                }
            ),
            _entities.end()
        );
        int libsListStartY = LIBS_TITLE_Y + TITLE_HEIGHT + TITLE_GAME_LIST_SPACING;

        for (size_t i = 0; i < _graphicLibFiles.size(); ++i) {
            arcade::Position libPos = {
                LIBS_LIST_INDENT,
                libsListStartY + static_cast<int>(i * (GAME_ITEM_HEIGHT + LIBS_LIST_SPACING))
            };
            std::vector<char> libChars = {};
            auto libEntity = std::make_shared<arcade::entity_t>(
                arcade::initEntity("lib_" + std::to_string(i), libChars, libPos)
            );

            if (i == _selectedIndex && _activeSection == LIBS_SECTION) {
                libEntity->text = "> " + _graphicLibFiles[i].name;
                libEntity->color = 2;
            } else {
                libEntity->text = "  " + _graphicLibFiles[i].name;
                libEntity->color = 7;
            }

            _entities.push_back(libEntity);
        }

        if (_graphicLibFiles.empty()) {
            arcade::Position noLibsPos = {LIBS_LIST_INDENT, libsListStartY};
            std::vector<char> noLibsChars = {};
            auto noLibsEntity = std::make_shared<arcade::entity_t>(
                arcade::initEntity("lib_none", noLibsChars, noLibsPos)
            );
            noLibsEntity->text = "No graphic libs found!";
            noLibsEntity->color = 1;
            _entities.push_back(noLibsEntity);
        }
    }

    void Menu::scanAvailableGames()
    {
        _gameFiles.clear();

        if (!std::filesystem::exists(GAMES_PATH) || !std::filesystem::is_directory(GAMES_PATH)) {
            std::cerr << "Directory ./lib/game not found or is not a directory" << std::endl;
            return;
        }

        for (const auto& entry : std::filesystem::directory_iterator(GAMES_PATH)) {
            if (entry.is_regular_file()) {
                std::string filename = entry.path().filename().string();
                if (filename.size() > 3 && filename.substr(filename.size() - 3) == ".so") {
                    std::string gameName = filename;
                    size_t prefixPos = gameName.find("arcade_");
                    if (prefixPos != std::string::npos) {
                        gameName = gameName.substr(prefixPos + 7); // Enleve "arcade_"
                    }
                    size_t extPos = gameName.find(".so");
                    if (extPos != std::string::npos) {
                        gameName = gameName.substr(0, extPos); // Enleve ".so"
                    }

                    if (!gameName.empty()) {
                        gameName[0] = std::toupper(gameName[0]);
                    }

                    _gameFiles.push_back({gameName, entry.path().string()});
                }
            }
        }
    }

    void Menu::updateGameList()
    {
        _entities.erase(
            std::remove_if(_entities.begin(), _entities.end(),
                [](const std::shared_ptr<arcade::entity_t>& entity) {
                    return entity->assetName.find("game_") == 0;
                }
            ),
            _entities.end()
        );
        int gameListStartY = TITLE_Y + TITLE_HEIGHT + TITLE_GAME_LIST_SPACING;

        for (size_t i = 0; i < _gameFiles.size(); ++i) {
            arcade::Position gamePos = {
                GAME_LIST_INDENT,
                gameListStartY + static_cast<int>(i * (GAME_ITEM_HEIGHT + GAME_LIST_SPACING))
            };
            std::vector<char> gameChars = {};
            auto gameEntity = std::make_shared<arcade::entity_t>(
                arcade::initEntity("game_" + std::to_string(i), gameChars, gamePos)
            );

            if (i == _selectedIndex && _activeSection == GAMES_SECTION) {
                gameEntity->text = "> " + _gameFiles[i].name;
                gameEntity->color = 3;
            } else {
                gameEntity->text = "  " + _gameFiles[i].name;
                gameEntity->color = 7;
            }

            _entities.push_back(gameEntity);
        }

        if (_gameFiles.empty()) {
            arcade::Position noGamesPos = {GAME_LIST_INDENT, gameListStartY};
            std::vector<char> noGamesChars = {};
            auto noGamesEntity = std::make_shared<arcade::entity_t>(
                arcade::initEntity("game_none", noGamesChars, noGamesPos)
            );
            noGamesEntity->text = "No games found in ./lib/game directory!";
            noGamesEntity->color = 1;
            _entities.push_back(noGamesEntity);
        }
    }

    std::string Menu::getName() const
    {
        return "Menu";
    }

    std::vector<std::shared_ptr<arcade::entity_t>> Menu::getMap() const
    {
        return _entities;
    }

    void Menu::update(std::vector<arcade::Keys> keys)
    {
        bool needGameUpdate = false;
        bool needLibUpdate = false;
    
        for (auto key : keys) {
            switch (key) {
                case arcade::Keys::UP:
                    if (_activeSection == GAMES_SECTION && !_gameFiles.empty()) {
                        _selectedIndex = (_selectedIndex > 0) ? _selectedIndex - 1 : _gameFiles.size() - 1;
                        needGameUpdate = true;
                    } else if (_activeSection == LIBS_SECTION && !_graphicLibFiles.empty()) {
                        _selectedIndex = (_selectedIndex > 0) ? _selectedIndex - 1 : _graphicLibFiles.size() - 1;
                        needLibUpdate = true;
                    }
                    break;
                case arcade::Keys::DOWN:
                    if (_activeSection == GAMES_SECTION && !_gameFiles.empty()) {
                        _selectedIndex = (_selectedIndex + 1) % _gameFiles.size();
                        needGameUpdate = true;
                    } else if (_activeSection == LIBS_SECTION && !_graphicLibFiles.empty()) {
                        _selectedIndex = (_selectedIndex + 1) % _graphicLibFiles.size();
                        needLibUpdate = true;
                    }
                    break;
                case arcade::Keys::LEFT:
                    if (_activeSection == LIBS_SECTION) {
                        _activeSection = GAMES_SECTION;
                        _selectedIndex = 0; // Reset index when switching sections
                        needGameUpdate = true;
                        needLibUpdate = true;
                    }
                    break;
                case arcade::Keys::RIGHT:
                    if (_activeSection == GAMES_SECTION) {
                        _activeSection = LIBS_SECTION;
                        _selectedIndex = 0; // Reset index when switching sections
                        needGameUpdate = true;
                        needLibUpdate = true;
                    }
                    break;
                case arcade::Keys::MAIN_ACTION:
                    if (_activeSection == GAMES_SECTION && !_gameFiles.empty()) {
                        _gameSelected = true;
                        _currentSelectedGame = _gameFiles[_selectedIndex].path;
                        loadSelectedGame();
                    } else if (_activeSection == LIBS_SECTION && !_graphicLibFiles.empty()) {
                        _graphicLibSelected = true;
                        _currentSelectedLib = _graphicLibFiles[_selectedIndex].path;
                    }
                    break;
                // Supprimer le case SECONDARY_ACTION puisqu'on utilise MAIN_ACTION pour les deux
                
                // ... autre cas...
            }
        }
    
        if (needGameUpdate) {
            updateGameList();
        }
        if (needLibUpdate) {
            updateGraphicLibsList();
        }
    }
    bool Menu::isGameSelected() const
    {
        return _gameSelected;
    }
    std::string Menu::getSelectedGamePath() const
    {
        return _currentSelectedGame;
    }
    void Menu::resetGameSelection()
    {
        _gameSelected = false;
        _currentSelectedGame = "";
    }
    void Menu::loadSelectedGame()
    {
        if (_activeSection == GAMES_SECTION && !_gameFiles.empty()) {
            _gameSelected = true;
            _currentSelectedGame = _gameFiles[_selectedIndex].path;
        }
    }
}

extern "C" {
    Menu::Menu* entryPoint()
    {
        return new Menu::Menu();
    }
}