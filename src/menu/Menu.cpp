/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** Menu
*/

#include <iostream>
#include <fstream>
#include <filesystem>
#include <algorithm>
#include "../include/menu/Menu.hpp"

namespace Menu
{
    const int SCREEN_WIDTH = 40;
    const int TITLE_Y = 0;
    const int SECTION_SPACING = 5;
    const int GAME_SECTION_X = 7;
    const int LIB_SECTION_X = 17;
    const int TITLE_HEIGHT = 2;
    const int ITEM_SPACING = 1;

    const unsigned int COLOR_RED = 0xFF0000;
    const unsigned int COLOR_GREEN = 0x00FF00;
    const unsigned int COLOR_YELLOW = 0xFFFF00;
    const unsigned int COLOR_BLUE = 0x0000FF;
    const unsigned int COLOR_MAGENTA = 0xFF00FF;
    const unsigned int COLOR_CYAN = 0x00FFFF;
    const unsigned int COLOR_WHITE = 0xFFFFFF;
    
    Menu::Menu() : _selectedIndex(0), _activeSection(GAMES_SECTION), _gameSelected(false), 
           _graphicLibSelected(false), _currentSelectedGame(""), _currentSelectedLib("")
    {
        scanAvailableGames();
        scanAvailableGraphicLibs();
        readHighScores();
        updateEntities();
    }

    void Menu::readHighScores()
    {
        _highScores.clear();
        
        for (const auto& game : _gameFiles) {
            std::string gameName = game.name;
            std::transform(gameName.begin(), gameName.end(), gameName.begin(), ::tolower);
            
            int score = getHighScore(gameName);
            _highScores[gameName] = score;
        }
    }

    int Menu::getHighScore(const std::string& gameName)
    {
        std::string filename = "src/" + gameName + "/" + gameName + ".txt";
        std::ifstream file(filename);
        
        if (!file.is_open()) {
            return 0;
        }
        
        int score = 0;
        file >> score;
        
        return score;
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
                        libName = libName.substr(prefixPos + 7);
                    }
                    size_t extPos = libName.find(".so");
                    if (extPos != std::string::npos) {
                        libName = libName.substr(0, extPos);
                    }

                    if (!libName.empty()) {
                        libName[0] = std::toupper(libName[0]);
                    }

                    _graphicLibFiles.push_back({libName, entry.path().string()});
                }
            }
        }
    }

    void Menu::scanAvailableGames()
    {
        _gameFiles.clear();

        if (!std::filesystem::exists(GAMES_PATH) || !std::filesystem::is_directory(GAMES_PATH)) {
            std::cerr << "Directory " << GAMES_PATH << " not found or is not a directory" << std::endl;
            return;
        }

        for (const auto& entry : std::filesystem::directory_iterator(GAMES_PATH)) {
            if (entry.is_regular_file()) {
                std::string filename = entry.path().filename().string();
                if (filename.size() > 3 && filename.substr(filename.size() - 3) == ".so") {
                    std::string gameName = filename;
                    size_t prefixPos = gameName.find("arcade_");
                    if (prefixPos != std::string::npos) {
                        gameName = gameName.substr(prefixPos + 7);
                    }
                    size_t extPos = gameName.find(".so");
                    if (extPos != std::string::npos) {
                        gameName = gameName.substr(0, extPos);
                    }

                    if (!gameName.empty()) {
                        gameName[0] = std::toupper(gameName[0]);
                    }

                    _gameFiles.push_back({gameName, entry.path().string()});
                }
            }
        }
    }

    void Menu::updateEntities()
    {
        _entities.clear();
        
        std::string mainTitle = "ARCADE";
        int titleX = SCREEN_WIDTH / 2 - mainTitle.length() / 2;
        arcade::Position mainTitlePos = {titleX, TITLE_Y};
        auto mainTitleEntity = std::make_shared<arcade::entity_t>(arcade::initEntity("main_title", {}, mainTitlePos));
        mainTitleEntity->text = mainTitle;
        mainTitleEntity->color = COLOR_BLUE;
        _entities.push_back(mainTitleEntity);
        
        std::string gamesTitle = "GAMES";
        int gamesTitleX = GAME_SECTION_X - gamesTitle.length() / 2;
        arcade::Position gamesTitlePos = {gamesTitleX, TITLE_Y + 2};
        auto gamesTitleEntity = std::make_shared<arcade::entity_t>(arcade::initEntity("games_title", {}, gamesTitlePos));
        gamesTitleEntity->text = gamesTitle;
        gamesTitleEntity->color = (_activeSection == GAMES_SECTION) ? COLOR_YELLOW : COLOR_WHITE;
        _entities.push_back(gamesTitleEntity);
        
        std::string libsTitle = "GRAPHICS";
        int libsTitleX = LIB_SECTION_X - libsTitle.length() / 2;
        arcade::Position libsTitlePos = {libsTitleX, TITLE_Y + 2};
        auto libsTitleEntity = std::make_shared<arcade::entity_t>(arcade::initEntity("libs_title", {}, libsTitlePos));
        libsTitleEntity->text = libsTitle;
        libsTitleEntity->color = (_activeSection == LIBS_SECTION) ? COLOR_YELLOW : COLOR_WHITE;
        _entities.push_back(libsTitleEntity);
        
        const int GAME_ENTRY_SPACING = 2; 
        int gameListStartY = TITLE_Y + 4;
        
        for (size_t i = 0; i < _gameFiles.size(); ++i) {
            std::string gameName = _gameFiles[i].name;
            std::string displayText = gameName;
            
            if (i == _selectedIndex && _activeSection == GAMES_SECTION) {
                displayText = "> " + displayText;
            } else {
                displayText = "  " + displayText;
            }
            
            int gameX = GAME_SECTION_X - displayText.length() / 2;
            arcade::Position gamePos = {gameX, gameListStartY + static_cast<int>(i * GAME_ENTRY_SPACING)};
            
            auto gameEntity = std::make_shared<arcade::entity_t>(arcade::initEntity("game_" + std::to_string(i), {}, gamePos));
            gameEntity->text = displayText;
            gameEntity->color = (i == _selectedIndex && _activeSection == GAMES_SECTION) ? COLOR_GREEN : COLOR_WHITE;
            _entities.push_back(gameEntity);
            
            std::string lowerGameName = gameName;
            std::transform(lowerGameName.begin(), lowerGameName.end(), lowerGameName.begin(), ::tolower);
            
            if (_highScores.find(lowerGameName) != _highScores.end()) {
                std::string scoreText = "HS: " + std::to_string(_highScores[lowerGameName]);
                int scoreX = GAME_SECTION_X - scoreText.length() / 2;
                arcade::Position scorePos = {scoreX, gameListStartY + static_cast<int>(i * GAME_ENTRY_SPACING) + 1};
                
                auto scoreEntity = std::make_shared<arcade::entity_t>(arcade::initEntity("score_" + std::to_string(i), {}, scorePos));
                scoreEntity->text = scoreText;
                scoreEntity->color = COLOR_CYAN;
                _entities.push_back(scoreEntity);
            }
        }
        
        if (_gameFiles.empty()) {
            std::string errorMsg = "No games found!";
            int errorX = GAME_SECTION_X - errorMsg.length() / 2;
            arcade::Position noGamesPos = {errorX, gameListStartY};
            auto noGamesEntity = std::make_shared<arcade::entity_t>(arcade::initEntity("no_games", {}, noGamesPos));
            noGamesEntity->text = errorMsg;
            noGamesEntity->color = COLOR_RED;
            _entities.push_back(noGamesEntity);
        }
        
        int libsListStartY = TITLE_Y + 4;
        
        for (size_t i = 0; i < _graphicLibFiles.size(); ++i) {
            std::string displayText = _graphicLibFiles[i].name;
            
            if (i == _selectedIndex && _activeSection == LIBS_SECTION) {
                displayText = "> " + displayText;
            } else {
                displayText = "  " + displayText;
            }
            
            int libX = LIB_SECTION_X - displayText.length() / 2;
            arcade::Position libPos = {libX, libsListStartY + static_cast<int>(i * GAME_ENTRY_SPACING)};
            
            auto libEntity = std::make_shared<arcade::entity_t>(arcade::initEntity("lib_" + std::to_string(i), {}, libPos));
            libEntity->text = displayText;
            libEntity->color = (i == _selectedIndex && _activeSection == LIBS_SECTION) ? COLOR_GREEN : COLOR_WHITE;
            _entities.push_back(libEntity);
        }
        
        if (_graphicLibFiles.empty()) {
            std::string errorMsg = "No graphics libraries found!";
            int errorX = LIB_SECTION_X - errorMsg.length() / 2;
            arcade::Position noLibsPos = {errorX, libsListStartY};
            auto noLibsEntity = std::make_shared<arcade::entity_t>(arcade::initEntity("no_libs", {}, noLibsPos));
            noLibsEntity->text = errorMsg;
            noLibsEntity->color = COLOR_RED;
            _entities.push_back(noLibsEntity);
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
                    if (_activeSection == GAMES_SECTION && !_gameFiles.empty()) {
                        _selectedIndex = (_selectedIndex > 0) ? _selectedIndex - 1 : _gameFiles.size() - 1;
                        needUpdate = true;
                    } else if (_activeSection == LIBS_SECTION && !_graphicLibFiles.empty()) {
                        _selectedIndex = (_selectedIndex > 0) ? _selectedIndex - 1 : _graphicLibFiles.size() - 1;
                        needUpdate = true;
                    }
                    break;
                case arcade::Keys::DOWN:
                    if (_activeSection == GAMES_SECTION && !_gameFiles.empty()) {
                        _selectedIndex = (_selectedIndex + 1) % _gameFiles.size();
                        needUpdate = true;
                    } else if (_activeSection == LIBS_SECTION && !_graphicLibFiles.empty()) {
                        _selectedIndex = (_selectedIndex + 1) % _graphicLibFiles.size();
                        needUpdate = true;
                    }
                    break;
                case arcade::Keys::LEFT:
                    if (_activeSection == LIBS_SECTION) {
                        _activeSection = GAMES_SECTION;
                        _selectedIndex = 0;
                        needUpdate = true;
                    }
                    break;
                case arcade::Keys::RIGHT:
                    if (_activeSection == GAMES_SECTION) {
                        _activeSection = LIBS_SECTION;
                        _selectedIndex = 0;
                        needUpdate = true;
                    }
                    break;
                case arcade::Keys::MAIN_ACTION:
                    if (_activeSection == GAMES_SECTION && !_gameFiles.empty()) {
                        _gameSelected = true;
                        _currentSelectedGame = _gameFiles[_selectedIndex].path;
                    } else if (_activeSection == LIBS_SECTION && !_graphicLibFiles.empty()) {
                        _graphicLibSelected = true;
                        _currentSelectedLib = _graphicLibFiles[_selectedIndex].path;
                    }
                    break;
            }
        }
    
        if (needUpdate) {
            updateEntities();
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