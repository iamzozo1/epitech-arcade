/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** Menu
*/

#ifndef MENU_HPP_
#define MENU_HPP_

#include <vector>
#include <memory>
#include <string>
#include <random>
#include <ctime>
#include <filesystem>
#include "../IGameModule.hpp"
#include "../entity.hpp"
#include "../keys.hpp"
#include "../Error.hpp"
#include "../Clock.hpp"

#define GAMES_PATH "./lib/games"
#define GRAPHIC_LIBS_PATH "./lib/graphics"

namespace Menu
{
    struct GameInfo {
        std::string name;
        std::string path;
    };
    
    enum MenuSection {
        GAMES_SECTION,
        LIBS_SECTION
    };

    class Menu : public arcade::IGameModule {
        public:
            Menu();
            std::vector<std::shared_ptr<arcade::entity_t>> getMap() const override;
            std::string getName() const override;
            void update(std::vector<arcade::Keys> keys) override;

            bool isGameSelected() const;
            std::string getSelectedGamePath() const;
            void resetGameSelection();

            bool isGraphicLibSelected() const { return _graphicLibSelected; }
            std::string getSelectedGraphicLibPath() const { return _currentSelectedLib; }
            void resetGraphicLibSelection() { _graphicLibSelected = false; _currentSelectedLib = ""; }

        private:
            std::vector<std::shared_ptr<arcade::entity_t>> _entities;
            std::vector<GameInfo> _gameFiles;
            size_t _selectedIndex;

            bool _gameSelected;
            std::string _currentSelectedGame;

            void scanAvailableGames();
            void updateGameList();
            void loadSelectedGame();

            void updateGraphicLibsList();
            void scanAvailableGraphicLibs();

            std::string _currentSelectedLib;
            size_t _selectedLibIndex;
            bool _graphicLibSelected;
            std::vector<GameInfo> _graphicLibFiles;
            MenuSection _activeSection;
    };
}

extern "C" {
}

#endif