/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** Core
*/

#include "Core.hpp"

#include "ncurses/Ncurses.hpp"
#include "nibbler/Nibbler.hpp"

namespace arcade
{
    void Core::run()
    {
        ncurses::Ncurses graphLib;
        nibbler::Nibbler game;

        bool isRunning = true;

        while (isRunning) {
            // Poll for user input
            arcade::Keys key = graphLib.pollEvents();

            // Update game state
            game.update(key);

            // Render the game
            graphLib.setMap(game.getMap());
            graphLib.display();

            // Check for quit condition
            if (key == arcade::Keys::QUIT) {
                isRunning = false;
            }
        }
    }
} // namespace arcade
