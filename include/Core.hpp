/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** Core
*/

#ifndef CORE_HPP_
    #define CORE_HPP_

    #include <string>
    #include "keys.hpp"

namespace arcade
{
    class Core {
        public:
            Core() = default;
            ~Core();
            void run(std::string defaultGraphLib);

        protected:
        private:
    };

} // namespace arcade

#endif /* !CORE_HPP_ */
