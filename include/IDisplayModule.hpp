/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** IDisplayModule
*/

#ifndef IDISPLAYMODULE_HPP_
    #define IDISPLAYMODULE_HPP_
    #include <string>

namespace arcade
{
    class IDisplayModule {
        public:
        virtual ~IDisplayModule() = default ;
        virtual void init() = 0;
        virtual void stop() = 0;
        virtual const std::string& getName() const = 0;
    };
} // namespace arcade


#endif /* !IDISPLAYMODULE_HPP_ */
