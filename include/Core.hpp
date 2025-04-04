/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** Core
*/

#ifndef CORE_HPP_
    #define CORE_HPP_

    #include <string>
    #include <memory>
    #include <vector>
    #include <filesystem>
    #include "keys.hpp"
    #include "DLLoader.hpp"
    #include "IDisplayModule.hpp"
    #include "IGameModule.hpp"
    #include "SafeDirectoryLister.hpp"
    #include "menu/Menu.hpp"
    #define NOT_FOUND -1

namespace arcade
{
    class Core {
        public:
            Core() : _isRunning(false), _gameLoader(nullptr), _graphicLibLoader(nullptr), _currentDisplay(nullptr), _currentGame(nullptr) {};
            ~Core();
            void run(std::string defaultGraphLib);

        protected:
        private:
            std::vector<arcade::Keys> handleKeys(std::vector<arcade::Keys> keys);

            std::vector<std::string> getDirectroyList(std::string dir) const;
            int getGameIndex(std::string str) const;
            int getGraphicLibIndex(std::string str) const;

            void setNextGame();
            void setNextGraphicLib();

            bool _isRunning;
            std::vector<std::string> _gamesList;
            std::vector<std::string> _graphicLibList;
            std::unique_ptr<DLLoader<IDisplayModule>> _graphicLibLoader;
            std::unique_ptr<DLLoader<IGameModule>> _gameLoader;

            std::shared_ptr<IDisplayModule> _currentDisplay;
            std::shared_ptr<IGameModule> _currentGame;
            std::shared_ptr<Menu::Menu> _menuGame;
    };

} // namespace arcade

#endif /* !CORE_HPP_ */
