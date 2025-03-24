/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** Ncurses
*/

#ifndef NCURSES_HPP_
    #define NCURSES_HPP_
    #include <vector>
    #include <ncurses.h>
    #include <memory>
    #include "IDisplayModule.hpp"
    #include "Core.hpp"
    #include "entity.hpp"

    #define PLAYER_ASSETS "player"

namespace ncurses
{
    class Ncurses : public arcade::IDisplayModule
    {
    public:
        Ncurses();
        ~Ncurses();

        const std::string getName() const { return std::string("Ncurses"); }
        void setMap(std::vector<std::shared_ptr<arcade::entity_t>> map) { _map = map; }

        std::vector<arcade::Keys> pollEvents();
        void display();

    private:
        std::vector<std::shared_ptr<arcade::entity_t>> _map;
        std::unique_ptr<WINDOW> _window;

        char convertToASCII(const std::shared_ptr<arcade::entity_t> element) const;
    };
} // namespace ncurses

#endif /* !NCURSES_HPP_ */
