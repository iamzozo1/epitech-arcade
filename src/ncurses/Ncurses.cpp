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
    Ncurses::Ncurses()
    {
        initscr();
        cbreak();
        noecho();
        keypad(stdscr, TRUE);
        curs_set(0);
        _window.reset(newwin(0, 0, 0, 0));
    }

    Ncurses::~Ncurses()
    {
        endwin();
        delwin(_window.get());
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
            default:
                break;
        }
        return keys;
    }

    void Ncurses::display()
    {
        clear();
        std::cout << "displaying map" << std::endl;
        for (const auto &element : _map) {
            mvaddch(element->pos->y, element->pos->x, element->asciiDisplay);
        }
        std::cout << "before refreshing" << std::endl;
        refresh();
    }

} // namespace ncurses
