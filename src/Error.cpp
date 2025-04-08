/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** Error
*/

#include "Error.hpp"

namespace arcade
{
    const char* MapSizeError::what() const noexcept {
        return "Error: invalid map size";
    }

    const char* UpdatePosElementOutofRangeError::what() const noexcept {
        return "Error: trying to update element outside of map";
    }

    const char* UpdatePosElementForbiddenError::what() const noexcept {
        return "Error: trying to update element outside of map";
    }

    const char* NoEmptyPositionError::what() const noexcept {
        return "Error: no empty position found";
    }

    const char* CollisionWithBodyError::what() const noexcept {
        return "Error: this position is already the snake";
    }

    const char* NoElementAtPositionError::what() const noexcept {
        return "Error: no element found at this position";
    }

    const char* ElementNotFoundError::what() const noexcept {
        return "Error: element not found";
    }

    const char* NoAsciiCharToDisplayError::what() const noexcept {
        return "Error: element does not have any ascii char defined to be displayed";
    }

    const char* OpenDirectoryError::what() const noexcept {
        return "Error: unable to open dir";
    }

    const char* NoMoreFileException::what() const noexcept {
        return "Warning: no more file in this directory";
    }

    const char* GraphicLibNotFoundError::what() const noexcept {
        return "Error: graphic lib not found";
    }

    const char* GameNotFoundError::what() const noexcept {
        return "Error: game not found";
    }

    const char* OpenGLInitializationError::what() const noexcept {
        return "Error: failed to initialize OpenGL display module";
    }

    TextureLoadingError::TextureLoadingError(const std::string& assetPath)
        : _message("Error: failed to load texture: " + assetPath) {}

    const char* TextureLoadingError::what() const noexcept {
        return _message.c_str();
    }

    const char* FontLoadingError::what() const noexcept {
        return "Error: failed to load font";
    }

} // namespace arcade
