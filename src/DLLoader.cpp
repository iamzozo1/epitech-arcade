/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** DLLoader
*/

#include "DLLoader.hpp"

namespace arcade
{
    // Template implementation
    template <typename T>
    DLLoader<T>::DLLoader(const std::string& libPath) : _handle(nullptr), _libPath(libPath)
    {
        _handle = dlopen(libPath.c_str(), RTLD_LAZY);
        if (!_handle) {
            throw std::runtime_error("Failed to load library: " + std::string(dlerror()));
        }
    }

    template <typename T>
    DLLoader<T>::~DLLoader()
    {
        if (_handle) {
            dlclose(_handle);
            _handle = nullptr;
        }
    }

    template <typename T>
    T* DLLoader<T>::getInstance(const std::string& entryPoint)
    {
        dlerror();

        creator_t fPointer = (creator_t)dlsym(_handle, entryPoint.c_str());

        // Check for errors
        const char* dlsym_error = dlerror();
        if (dlsym_error) {
            throw std::runtime_error("Failed to locate entry point '" + entryPoint + "': " + std::string(dlsym_error));
        }

        return fPointer();
    }
} // namespace arcade

