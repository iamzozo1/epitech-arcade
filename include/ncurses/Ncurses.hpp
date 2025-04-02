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
    #include "Clock.hpp"
    #include "entity.hpp"

    #define UNKNOWN_ASCII_DIPSLAY '?'
    #define HALF_TURN 180
    #define FULL_TURN 360
    #define QUARTER_TURN 90

    #define MILLISECONDS_BETWEEN_DISPLAY 33

namespace ncurses
{
    struct WindowDeleter {
        void operator()(WINDOW* window) const {
            if (window) delwin(window);
        }
    };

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
        std::unique_ptr<WINDOW, WindowDeleter> _window;
        std::unique_ptr<arcade::Clock> _clock;
        bool _initialized;

        char getAsciiToDisplay(const std::shared_ptr<arcade::entity_t> element) const;
    };
} // namespace ncurses

#endif /* !NCURSES_HPP_ */
