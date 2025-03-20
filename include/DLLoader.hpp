/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** DLLoader
*/

#ifndef DLLOADER_HPP_
    #define DLLOADER_HPP_

#include <dlfcn.h>
#include <string>
#include <iostream>
#include <stdexcept>

namespace arcade
{
    template <typename T>
    class DLLoader {
        private:
            void* _handle;
            std::string _libPath;
            typedef T* (*creator_t)();

        public:
            DLLoader(const std::string& libPath);
            ~DLLoader();
            T* getInstance(const std::string& entryPoint);
    };

} // namespace arcade

#endif /* DLLOADER_HPP_ */