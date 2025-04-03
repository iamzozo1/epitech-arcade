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

    class Menu : public arcade::IGameModule {
        public:
            Menu();
            std::vector<std::shared_ptr<arcade::entity_t>> getMap() const override;
            std::string getName() const override;
            void update(std::vector<arcade::Keys> keys) override;

            bool isGameSelected() const;
            std::string getSelectedGamePath() const;
            void resetGameSelection();

        private:
            std::vector<std::shared_ptr<arcade::entity_t>> _entities;
            std::vector<GameInfo> _gameFiles;
            size_t _selectedIndex;

            bool _gameSelected;
            std::string _currentSelectedGame;

            void scanAvailableGames();
            void updateGameList();
            void loadSelectedGame();
    };
}

extern "C" {
}

#endif