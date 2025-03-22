/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** Core
*/

#ifndef CORE_HPP_
    #define CORE_HPP_

namespace arcade
{
    enum Keys {
        UP,
        DOWN,
        RIGHT,
        LEFT,
        NO_KEY_PRESSED,
        QUIT,
        MENU,
        MAIN_ACTION,
        SECONDARY_ACTION
    };

    class Core {
        public:
            void run();

        protected:
        private:
    };

} // namespace arcade

#endif /* !CORE_HPP_ */
