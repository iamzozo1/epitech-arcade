/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** DLLoader
*/

#ifndef DLLOADER_HPP_
    #define DLLOADER_HPP_
    #include <string>
    #include <dlfcn.h>
    #include <stdexcept>
    #include <memory>
    #include <iostream>

namespace arcade
{
    template <typename T>
    class DLLoader {
        public:
            using creator_t = T* (*)();

            DLLoader(const std::string& libPath) : _handle(nullptr), _libPath(libPath)
            {
                _handle = dlopen(libPath.c_str(), RTLD_LAZY);
                if (!_handle) {
                    throw std::runtime_error("Failed to load library: " + std::string(dlerror()));
                }
            }

            ~DLLoader()
            {
                if (_handle) {
                    dlclose(_handle);
                    _handle = nullptr;
                }
            }

            T* getInstance(const std::string& entryPoint)
            {
                dlerror();

                creator_t creator = reinterpret_cast<creator_t>(dlsym(_handle, entryPoint.c_str()));

                const char* dlsym_error = dlerror();
                if (dlsym_error) {
                    throw std::runtime_error("Failed to locate entry point '" + entryPoint + "': " + std::string(dlsym_error));
                }

                return creator();
            }

        private:
            void* _handle;
            std::string _libPath;
    };
} // namespace arcade

#endif /* !DLLOADER_HPP_ */