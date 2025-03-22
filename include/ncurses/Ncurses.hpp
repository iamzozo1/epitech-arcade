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
#include "Entity.hpp"

namespace ncurses
{
    class Ncurses : public arcade::IDisplayModule
    {
    public:
        Ncurses();
        ~Ncurses();

        const std::string getName() const { return std::string("Ncurses"); }
        void setScore(int newScore) { _score = newScore; }
        void setLifes(int newLifes) { _lifes = newLifes; }
        void setMap(std::vector<std::shared_ptr<arcade::IEntity>> map) { _map = map; }

        arcade::Keys pollEvents();
        void display();
        // void clear(); // maybe not needed

    private:
        int _score;
        int _lifes;
        std::vector<std::shared_ptr<arcade::IEntity>> _map;
        std::unique_ptr<WINDOW> _window;

        char convertToASCII(const std::shared_ptr<arcade::IEntity> &element) const;
    };
} // namespace ncurses

#endif /* !NCURSES_HPP_ */
