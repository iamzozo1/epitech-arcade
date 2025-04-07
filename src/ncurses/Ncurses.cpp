/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** Ncurses
*/

#include <unordered_map>
#include <iostream>
#include "ncurses/Ncurses.hpp"

namespace ncurses
{
    Ncurses::Ncurses() : _initialized(true)
    {
        initscr();
        cbreak();
        noecho();
        keypad(stdscr, TRUE);
        curs_set(0);
        nodelay(stdscr, TRUE);

        mousemask(ALL_MOUSE_EVENTS | REPORT_MOUSE_POSITION, NULL);

        _window.reset(newwin(0, 0, 0, 0));
        _clock = std::make_unique<arcade::Clock>();
        _clock->start();
    }

    Ncurses::~Ncurses()
    {
        try {
            _map.clear();
            _window.reset();
            if (_initialized) {
                endwin();
                _initialized = false;
            }
        } catch (...) {
            std::cerr << "Exception caught during Ncurses cleanup" << std::endl;
        }
    }

    std::vector<arcade::Keys> Ncurses::pollEvents()
    {
        std::vector<arcade::Keys> keys;
        int ch = getch();

        switch (ch) {
            case KEY_UP:
                keys.push_back(arcade::Keys::UP);
                break;
            case KEY_DOWN:
                keys.push_back(arcade::Keys::DOWN);
                break;
            case KEY_LEFT:
                keys.push_back(arcade::Keys::LEFT);
                break;
            case KEY_RIGHT:
                keys.push_back(arcade::Keys::RIGHT);
                break;
            case NEXT_GAME:
                keys.push_back(arcade::Keys::MENU);
                keys.push_back(arcade::Keys::RIGHT);
                break;
            case NEXT_GRAPHIC_LIB:
                keys.push_back(arcade::Keys::MENU);
                keys.push_back(arcade::Keys::UP);
                break;
            case RESTART_LEVEL:
                keys.push_back(arcade::Keys::MENU);
                keys.push_back(arcade::Keys::LEFT);
                break;
            case 'q':
                keys.push_back(arcade::Keys::QUIT);
                break;
            case 27:
                keys.push_back(arcade::Keys::QUIT);
                break;
            case ' ':
                keys.push_back(arcade::Keys::SECONDARY_ACTION);
                break;
            case '\n':
                keys.push_back(arcade::Keys::MAIN_ACTION);
                break;
            case GO_TO_MENU:
                keys.push_back(arcade::Keys::MENU);
                break;
            case KEY_MOUSE:
                MEVENT event;
                if (getmouse(&event) == OK)
                {
                    if (event.bstate & BUTTON1_CLICKED) {
                        keys.push_back(arcade::Keys::MAIN_ACTION);
                        break;
                    }
                    if (event.bstate & BUTTON3_CLICKED) {
                        keys.push_back(arcade::Keys::SECONDARY_ACTION);
                        break;
                    }
                }
                break;
            default:
                break;
        }
        return keys;
    }

    char Ncurses::getAsciiToDisplay(const std::shared_ptr<arcade::entity_t> element) const
    {
        std::vector<char> asciiChars = element->asciiDisplay;
        int rotation = std::abs(element->rotation) % FULL_TURN;

        if (asciiChars.empty())
            return UNKNOWN_ASCII_DIPSLAY;
        if (asciiChars.size() == 1)
            return asciiChars[0];
        if (asciiChars.size() == 2) {
            if (rotation > QUARTER_TURN && rotation < FULL_TURN / 3)
                return asciiChars[1];
            return asciiChars[0];
        }
        return asciiChars[rotation / QUARTER_TURN];
    }

    void Ncurses::display()
    {
        if (_clock->getElapsedTimeInMilliSeconds() > MILLISECONDS_BETWEEN_DISPLAY) {
            clear();
            for (const auto &element : _map) {
                if (element->opacity == 0)
                    continue;
                if (!element->text.empty()) {
                    mvprintw(element->pos->y, element->pos->x, "%s", element->text.c_str());
                } else {
                    mvaddch(element->pos->y, element->pos->x, getAsciiToDisplay(element));
                }
            }
            refresh();
            _clock->restart();
        }
    }

} // namespace ncurses

extern "C" {
    ncurses::Ncurses* entryPoint()
    {
        return new ncurses::Ncurses();
    }
}
