/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** SDL2
*/

#ifndef SDL2_HPP_
    #define SDL2_HPP_

    #include <SDL2/SDL.h>
    #include <SDL2/SDL_ttf.h>
    #include <SDL2/SDL_image.h>

    #include <memory>
    #include <functional>

    #include "IDisplayModule.hpp"
    #include "sdl2/Error.hpp"

    #define WINDOW_NAME "Arcade - SDL2"
    #define WINDOW_WIDTH 800
    #define WINDOW_HEIGHT 600

    #define DEFAULT_FLAG_LOADING -1
    #define NO_FLAG 0

    #define FONT_PATH "assets/fonts/Boldonse-Regular.ttf"
    #define FONT_SIZE 24

    #define LIB_NAME "arcade_sdl2.so"

namespace sdl
{
    struct sdl_deleter
    {
        void operator()(SDL_Window *p) const { SDL_DestroyWindow(p); }
        void operator()(SDL_Renderer *p) const { (void)p; }
        void operator()(SDL_Texture *p) const { SDL_DestroyTexture(p); }
        void operator()(TTF_Font *p) const { (void)p; }
    };

    class SDL2 : public arcade::IDisplayModule {
        public:
            SDL2();
            ~SDL2();

            const std::string getName() const { return std::string(LIB_NAME); }
            void setMap(std::vector<std::shared_ptr<arcade::entity_t>> map);

            std::vector<arcade::Keys> pollEvents();
            void display();

        private:
            SDL_Color getColorFromElement(std::shared_ptr<arcade::entity_t> el) const;
            void renderTextElement(std::shared_ptr<arcade::entity_t> e) const;
            void setRectPosition(SDL_Rect *rect, std::shared_ptr<arcade::entity_t> e) const;
            void setPositionRatio();
            arcade::Position getPositionAfterRatioApplied(std::shared_ptr<arcade::entity_t> element) const;

            std::vector<std::shared_ptr<arcade::entity_t>> _map;
            std::unique_ptr<SDL_Window, sdl_deleter> _window;
            std::unique_ptr<SDL_Renderer, sdl_deleter> _renderer;
            std::unique_ptr<TTF_Font, sdl_deleter> _font;
            double _positionRatio;
            unsigned int _elementsSize;
    };
} // namespace sdl

#endif /* !SDL2_HPP_ */
