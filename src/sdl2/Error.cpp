/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** Error
*/

#include "sdl2/Error.hpp"
#include <string>

namespace sdl
{
    const char* SDLInitError::what() const noexcept {
        return "Error: SDL failed to init";
        // return (std::string("Error: SDL2 init failed with the following error: ") + std::string(SDL_GetError())).c_str();
    }

    const char* SDLInitFontError::what() const noexcept {
        // if (_getErrorMessage)
        //     return (std::string("Error: SDL2 font init failed with the following error: ") + std::string(SDL_GetError())).c_str();
        return "Error: failed to load font.";
    }

    const char* SDLInitWindowError::what() const noexcept {
        return "Error: SDL failed to init window";
        // return (std::string("Error: SDL2 window creation failed with the following error: ") + std::string(SDL_GetError())).c_str();
    }

    const char* SDLInitRendererError::what() const noexcept {
        return "Error: SDL failed init renderer";
        // return (std::string("Error: SDL2 renderer creation failed with the following error: ") + std::string(SDL_GetError())).c_str();
    }

    const char* SDLCreateTextTextureError::what() const noexcept {
        return "Error: SDL failed to create text texture";
        // return (std::string("Error: SDL2 text texture creation failed for the following string: ") + _string).c_str();
    }

    const char* SDLCreateSpriteTextureError::what() const noexcept {
        return "Error: SDL failed to create sprite texture";
        // return (std::string("Error: SDL2 sprite texture creation failed for the following asset: ") + _string).c_str();
    }

    const char* SDLSpriteLoadError::what() const noexcept {
        return "Error: SDL failed to load sprite";
        // return (std::string("Error: SDL2 sprite loading failed for the following asset: ") + _assetName).c_str();
    }

    const char* SDLRenderCopyError::what() const noexcept {
        return "Error: SDL render copy error";
    }
} // namespace sdl
