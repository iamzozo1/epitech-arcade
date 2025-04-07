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
#include <unordered_map>
#include <map>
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
            ~Menu() = default;
            
            std::vector<std::shared_ptr<arcade::entity_t>> getMap() const override;
            std::string getName() const override;
            void update(std::vector<arcade::Keys> keys) override;

            bool isGameSelected() const;
            std::string getSelectedGamePath() const;
            void resetGameSelection();
            void loadSelectedGame();

            bool isGraphicLibSelected() const { return _graphicLibSelected; }
            std::string getSelectedGraphicLibPath() const { return _currentSelectedLib; }
            void resetGraphicLibSelection() { _graphicLibSelected = false; _currentSelectedLib = ""; }

        private:
            std::vector<std::shared_ptr<arcade::entity_t>> _entities;
            
            std::vector<GameInfo> _gameFiles;
            void scanAvailableGames();
            bool _gameSelected;
            std::string _currentSelectedGame;
            
            std::map<std::string, int> _highScores;
            void readHighScores();
            int getHighScore(const std::string& gameName);
            
            std::vector<GameInfo> _graphicLibFiles;
            void scanAvailableGraphicLibs();
            bool _graphicLibSelected;
            std::string _currentSelectedLib;
            
            size_t _selectedIndex;
            MenuSection _activeSection;
            
            void updateEntities();
    };
}

#endif /* !MENU_HPP_ */