/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** Error
*/

#include "Error.hpp"

namespace nibbler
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
} // namespace nibbler
