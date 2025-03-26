#pragma once

#include <dlfcn.h>
#include <string>
#include <stdexcept>

template<typename T>
class DLLoader {
private:
    void *_handle;
    std::string _libPath;

public:
    DLLoader(const std::string &libPath) : _handle(nullptr), _libPath(libPath) {}
    ~DLLoader() {
        if (_handle)
            dlclose(_handle);
    }
    void load() {
        _handle = dlopen(_libPath.c_str(), RTLD_LAZY);
        if (!_handle) {
            throw std::runtime_error("Cannot load library: " + std::string(dlerror()));
        }
    }
    void close() {
        if (_handle) {
            dlclose(_handle);
            _handle = nullptr;
        }
    }
    T *getInstance(const std::string &creatorFuncName) {
        if (!_handle) {
            throw std::runtime_error("Library not loaded");
        }
        dlerror();
        T *(*creator)() = reinterpret_cast<T *(*)()>(dlsym(_handle, creatorFuncName.c_str()));
        const char *dlsym_error = dlerror();
        if (dlsym_error) {
            throw std::runtime_error("Cannot find symbol: " + std::string(dlsym_error));
        }
        printf("[ %s ] Instance created\n", _libPath.c_str());
        return creator();
    }
};