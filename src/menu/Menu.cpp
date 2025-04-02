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
    const int TITLE_X = 1;
    const int TITLE_Y = 0;
    const int TITLE_GAME_LIST_SPACING = 1;
    const int GAME_LIST_INDENT = 1;
    const int GAME_LIST_SPACING = 1;
    
    const int TITLE_WIDTH = 0;     // Taille du texte "ARCADE"
    const int TITLE_HEIGHT = 1;    // Hauteur du titre (une ligne)
    const int GAME_ITEM_HEIGHT = 1; // Hauteur d'un élément du jeu
    const int MAX_GAME_ITEM_WIDTH = 2;

    Menu::Menu() : _selectedIndex(0), _gameSelected(false), _currentSelectedGame("")
    {
        arcade::Position titlePos = {TITLE_X, TITLE_Y}; 
        auto titleEntity = std::make_shared<arcade::entity_t>(arcade::initEntity("title", {}, titlePos));
        titleEntity->text = "ARCADE";
        titleEntity->color = 4;
        _entities.push_back(titleEntity);

        scanAvailableGames();
        updateGameList();
    }

    void Menu::scanAvailableGames()
    {
        _gameFiles.clear();
        
        if (!std::filesystem::exists("./lib/game") || !std::filesystem::is_directory("./lib/game")) {
            std::cerr << "Directory ./lib/game not found or is not a directory" << std::endl;
            return;
        }
        
        for (const auto& entry : std::filesystem::directory_iterator("./lib/game")) {
            if (entry.is_regular_file()) {
                std::string filename = entry.path().filename().string();
                if (filename.size() > 3 && filename.substr(filename.size() - 3) == ".so") {
                    std::string gameName = filename;
                    size_t prefixPos = gameName.find("arcade_");
                    if (prefixPos != std::string::npos) {
                        gameName = gameName.substr(prefixPos + 7); // Enlever "arcade_"
                    }
                    size_t extPos = gameName.find(".so");
                    if (extPos != std::string::npos) {
                        gameName = gameName.substr(0, extPos); // Enlever ".so"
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
            
            if (i == _selectedIndex) {
                gameEntity->text = "> " + _gameFiles[i].name;
                gameEntity->color = 3;
            } else {
                gameEntity->text = "  " + _gameFiles[i].name;
                gameEntity->color = 0;
            }
            int itemWidth = std::min(static_cast<int>(_gameFiles[i].name.length() + 2), MAX_GAME_ITEM_WIDTH);
            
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
        bool needUpdate = false;
        
        for (auto key : keys) {
            switch (key) {
                case arcade::Keys::UP:
                    if (!_gameFiles.empty()) {
                        _selectedIndex = (_selectedIndex > 0) ? _selectedIndex - 1 : _gameFiles.size() - 1;
                        needUpdate = true;
                    }
                    break;
                case arcade::Keys::DOWN:
                    if (!_gameFiles.empty()) {
                        _selectedIndex = (_selectedIndex + 1) % _gameFiles.size();
                        needUpdate = true;
                    }
                    break;
                case arcade::Keys::MAIN_ACTION:
                    if (!_gameFiles.empty()) {
                        _gameSelected = true;
                        _currentSelectedGame = _gameFiles[_selectedIndex].path;
                        loadSelectedGame();
                    }
                    break;
                case arcade::Keys::QUIT:
                    break;
                default:
                    break;
            }
        }
        
        if (needUpdate) {
            updateGameList();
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
        if (!_gameFiles.empty()) {
            _gameSelected = true;
            _currentSelectedGame = _gameFiles[_selectedIndex].path;
        }
        
    }
}

extern "C" {
    Menu::Menu* createMenuInstance()
    {
        return new Menu::Menu();
    }
}