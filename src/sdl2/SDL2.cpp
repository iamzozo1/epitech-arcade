/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** SDL2
*/

#include "sdl2/SDL2.hpp"
#include <iostream>
#include <stdexcept>

namespace sdl
{
    SDL2::SDL2()
    {
        if (SDL_Init(SDL_INIT_VIDEO) < 0) {
            throw SDLInitError();
        }

        if (TTF_Init() < 0) {
            SDL_Quit();
            throw SDLInitFontError();
        }

        _window = std::unique_ptr<SDL_Window, sdl_deleter>(SDL_CreateWindow(
            WINDOW_NAME,
            SDL_WINDOWPOS_CENTERED,
            SDL_WINDOWPOS_CENTERED,
            WINDOW_WIDTH, WINDOW_HEIGHT,
            SDL_WINDOW_FULLSCREEN | SDL_WINDOW_RESIZABLE
        ), sdl_deleter());

        if (!_window) {
            SDL_Quit();
            throw SDLInitWindowError();
        }

        _renderer = std::unique_ptr<SDL_Renderer, sdl_deleter>(SDL_CreateRenderer(
            _window.get(),
            DEFAULT_FLAG_LOADING,
            NO_FLAG
        ), sdl_deleter());

        if (!_renderer) {
            SDL_Quit();
            throw SDLInitRendererError();
        }

        _font = std::unique_ptr<TTF_Font, sdl_deleter>(TTF_OpenFont(FONT_PATH, FONT_SIZE));
        if (!_font) {
            SDL_Quit();
            TTF_Quit();
            throw SDLInitFontError(false);
        }
        setPositionRatio();
    }

    SDL2::~SDL2()
    {
        try {
            _map.clear();
            _font.reset();
            _renderer.reset();
            _window.reset();
            TTF_Quit();
            IMG_Quit();
            SDL_Quit();
        } catch (...) {
            std::cerr << "Exception caught during SDL2 cleanup" << std::endl;
        }
    }

    void SDL2::setMap(std::vector<std::shared_ptr<arcade::entity_t>> map)
    {
        _map = map;
        setPositionRatio();
    }

    std::vector<arcade::Keys> SDL2::pollEvents()
    {
        std::vector<arcade::Keys> keys;
        SDL_Event event;

        while (SDL_PollEvent(&event)) {
            switch (event.type) {
                case SDL_QUIT:
                    keys.push_back(arcade::Keys::QUIT);
                    break;
                case SDL_KEYDOWN:
                    switch (event.key.keysym.sym) {
                        case SDLK_UP:
                            keys.push_back(arcade::Keys::UP);
                            break;
                        case SDLK_DOWN:
                            keys.push_back(arcade::Keys::DOWN);
                            break;
                        case SDLK_LEFT:
                            keys.push_back(arcade::Keys::LEFT);
                            break;
                        case SDLK_RIGHT:
                            keys.push_back(arcade::Keys::RIGHT);
                            break;
                        case SDLK_q:
                            keys.push_back(arcade::Keys::QUIT);
                            break;
                        case SDLK_m:
                            keys.push_back(arcade::Keys::MENU);
                            break;
                        case SDLK_g:
                            keys.push_back(arcade::Keys::MENU);
                            keys.push_back(arcade::Keys::UP);
                            break;
                        case SDLK_n:
                            keys.push_back(arcade::Keys::MENU);
                            keys.push_back(arcade::Keys::RIGHT);
                            break;
                        case SDLK_r:
                            keys.push_back(arcade::Keys::MENU);
                            keys.push_back(arcade::Keys::LEFT);
                            break;
                        case SDLK_SPACE:
                            keys.push_back(arcade::Keys::SECONDARY_ACTION);
                            break;
                        case SDLK_RETURN:
                            keys.push_back(arcade::Keys::MAIN_ACTION);
                            break;
                        case SDLK_ESCAPE:
                            keys.push_back(arcade::Keys::QUIT);
                            break;
                        default:
                            break;
                    }
                    break;
                case SDL_MOUSEBUTTONDOWN:
                    if (event.button.button == SDL_BUTTON_LEFT) {
                        keys.push_back(arcade::Keys::MAIN_ACTION);
                    } else if (event.button.button == SDL_BUTTON_RIGHT) {
                        keys.push_back(arcade::Keys::SECONDARY_ACTION);
                    }
                    break;
                default:
                    break;
            }
        }
        return keys;
    }

    SDL_Color SDL2::getColorFromElement(std::shared_ptr<arcade::entity_t> el) const
    {
        unsigned int elementColor = el->color;
        SDL_Color color;

        color.r = (elementColor >> 16) & 0xFF;
        color.g = (elementColor >> 8) & 0xFF;
        color.b = elementColor & 0xFF;
        color.a = el->opacity;
        return color;
    }

    void SDL2::renderTextElement(std::shared_ptr<arcade::entity_t> element) const
    {
        SDL_Surface* surfaceMessage = TTF_RenderText_Solid(_font.get(), element->text.c_str(), getColorFromElement(element));

        if (surfaceMessage) {
            SDL_Texture* messageTexture = SDL_CreateTextureFromSurface(_renderer.get(), surfaceMessage);

            if (!messageTexture) {
                throw SDLCreateTextTextureError(element->text);
            }

            SDL_Rect messageRect = {element->pos->x * (int)_positionRatio, element->pos->y * (int)_positionRatio, surfaceMessage->w, surfaceMessage->h};
            SDL_RenderCopy(_renderer.get(), messageTexture, nullptr, &messageRect);
            SDL_FreeSurface(surfaceMessage);
            SDL_DestroyTexture(messageTexture);
        }
    }

    void SDL2::setRectPosition(SDL_Rect *rect, std::shared_ptr<arcade::entity_t> e) const
    {
        arcade::Position elementPos = getPositionAfterRatioApplied(e);

        rect->x = elementPos.x;
        rect->y = elementPos.y;
        rect->w = _elementsSize;
        rect->h = _elementsSize;
    }

    arcade::Position SDL2::getPositionAfterRatioApplied(std::shared_ptr<arcade::entity_t> element) const
    {
        arcade::Position newPos = {(int)(_positionRatio * element->pos->x), (int)(_positionRatio * element->pos->y)};

        return newPos;
    }

    void SDL2::setPositionRatio()
    {
        int width = 0;
        int height = 0;
        int biggestElement = 0;
        int smallestWindow = 0;
        int windowH = 0;
        int windowW = 0;

        for (const auto &element : _map) {
            if (element->pos->x > width)
                width = element->pos->x;
            if (element->pos->y > height)
                height = element->pos->y;
        }
        SDL_GetWindowSize(_window.get(), &windowW, &windowH);
        biggestElement = (height > width) ? height : width;
        smallestWindow = (windowH < windowW) ? windowH : windowW;
        _positionRatio = smallestWindow / (biggestElement + 1);
        _elementsSize = _positionRatio;
    }

    void SDL2::display()
    {
        SDL_SetRenderDrawColor(_renderer.get(), 0, 0, 0, SDL_ALPHA_OPAQUE);
        SDL_RenderClear(_renderer.get());
        SDL_Rect rect;

        for (const auto &element : _map) {
            if (element->opacity == 0)
                continue;

            if (!element->text.empty()) {
                renderTextElement(element);
            } else {
                setRectPosition(&rect, element);
                if (!element->assetName.empty()) {
                    SDL_Texture *texture = IMG_LoadTexture(_renderer.get(), element->assetName.c_str());
                    if (!texture) {
                        // throw SDLCreateSpriteTextureError(element->assetName);
                        continue;
                    }

                    double rotation = element->rotation;
                    SDL_Point center = {rect.w / 2, rect.h / 2};
                    if (SDL_RenderCopyEx(_renderer.get(), texture, nullptr, &rect, rotation, &center, SDL_FLIP_NONE) < 0) {
                        // throw SDLRenderCopyError();
                        continue;
                    }
                    SDL_DestroyTexture(texture);
                } else {
                    SDL_Color color = getColorFromElement(element);
                    SDL_SetRenderDrawColor(_renderer.get(), color.r, color.g, color.b, color.a);
                    SDL_RenderFillRect(_renderer.get(), &rect);
                }
            }
        }
        SDL_RenderPresent(_renderer.get());
    }
} // namespace sdl


extern "C" {
    arcade::IDisplayModule* entryPoint()
    {
        return new sdl::SDL2();
    }
}
