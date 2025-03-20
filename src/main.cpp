/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** main
*/

#include <iostream>
#include <dlfcn.h>
#include <vector>
#include <string>
#include "IDisplayModule.hpp"

typedef arcade::IDisplayModule* (*createModuleFunc)();

int main() {
    std::vector<std::string> libraries = {"libfoo.so", "libbar.so", "libgra.so"};
    std::vector<void*> handles;
    std::vector<arcade::IDisplayModule*> modules;

    for (const auto& lib : libraries) {
        void* handle = dlopen(lib.c_str(), RTLD_LAZY);
        if (!handle) {
            std::cerr << "Cannot open library: " << dlerror() << '\n';
            return 1;
        }
        handles.push_back(handle);

        createModuleFunc createModule = (createModuleFunc)dlsym(handle, "createModule");
        if (!createModule) {
            std::cerr << "Cannot load symbol 'createModule': " << dlerror() << '\n';
            return 1;
        }

        arcade::IDisplayModule* module = createModule();
        modules.push_back(module);

        module->init();
        std::cout << "Module name: " << module->getName() << std::endl;
    }

    for (auto module : modules) {
        module->stop();
        delete module;
    }

    for (auto handle : handles) {
        dlclose(handle);
    }

    return 0;
}