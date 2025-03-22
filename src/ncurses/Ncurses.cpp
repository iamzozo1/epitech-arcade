/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** Ncurses
*/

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
        delwin(_window.get());
        endwin();
    }

    arcade::Keys Ncurses::pollEvents()
    {
        int ch = getch();

        switch (ch)
        {
        case KEY_UP:
            return arcade::Keys::UP;
        case KEY_DOWN:
            return arcade::Keys::DOWN;
        case KEY_LEFT:
            return arcade::Keys::LEFT;
        case KEY_RIGHT:
            return arcade::Keys::RIGHT;
        case 'q':
            return arcade::Keys::QUIT;
        case 27:
            return arcade::Keys::QUIT;
        case ' ':
            return arcade::Keys::MAIN_ACTION;
        case '\n':
            return arcade::Keys::MAIN_ACTION;
        case KEY_MOUSE:
            MEVENT event;
            if (getmouse(&event) == OK)
            {
                if (event.bstate & BUTTON1_CLICKED)
                {
                    return arcade::Keys::MAIN_ACTION;
                }
                if (event.bstate & BUTTON3_CLICKED)
                {
                    return arcade::Keys::SECONDARY_ACTION;
                }
            }
        default:
            return arcade::Keys::NO_KEY_PRESSED;
        }
    }

    char Ncurses::convertToASCII(const std::shared_ptr<arcade::Entity> &element) const
    {
        if (element->getType() == arcade::PLAYER)
        {
            return 'o';
        }
        else if (element->getType() == arcade::ENEMY)
        {
            return 'X';
        }
        else if (element->getType() == arcade::WALL)
        {
            return '#';
        }
        else if (element->getType() == arcade::FOOD)
        {
            return '@';
        }
        else if (element->getType() == arcade::EMPTY)
        {
            return ' ';
        }
        else
        {
            return '?';
        }
    }

    void Ncurses::display()
    {
        clear();
        for (const auto &element : _map)
        {
            char displayChar = convertToASCII(element);
            mvaddch(element->getPosition().y, element->getPosition().x, displayChar);
        }
        refresh();
    }

} // namespace ncurses
