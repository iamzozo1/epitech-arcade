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
            Core() = default;
            ~Core();
            void run(std::string defaultGraphLib);

        private:
            void loadMenuGame();
            std::vector<std::string> getDirectroyList(std::string dirpath) const;
            std::vector<arcade::Keys> handleKeys(std::vector<arcade::Keys> keys);
            int getGameIndex(std::string gameName) const;
            int getGraphicLibIndex(std::string graphicLibName) const;
            void setNextGame();
            void setNextGraphicLib();

            std::shared_ptr<IDisplayModule> _currentDisplay;
            std::shared_ptr<IGameModule> _currentGame;
            std::shared_ptr<IGameModule> _menuGame;
            std::unique_ptr<DLLoader<IGameModule>> _gameLoader;
            std::unique_ptr<DLLoader<IGameModule>> _menuLoader;
            std::unique_ptr<DLLoader<IDisplayModule>> _graphicLibLoader;
            std::vector<std::string> _gamesList;
            std::vector<std::string> _graphicLibList;
            bool _isRunning = false;
    };

} // namespace arcade

#endif /* !CORE_HPP_ */
