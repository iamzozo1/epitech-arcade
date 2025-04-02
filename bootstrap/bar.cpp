#include <stdio.h>
#include <string>
#include "IDisplayModule.hpp"

class BarDisplayModule : public IDisplayModule
{
private:
    std::string _name;

public:
    BarDisplayModule() : _name("Bar") {}
    ~BarDisplayModule() override = default;

    void init() override {
        printf("[ libbar ] Bar display module initialized\n");
    }

    void stop() override {
        printf("[ libbar ] Bar display module stopped\n");
    }

    const std::string &getName() const override {
        return _name;
    }
};

void __attribute__((constructor)) bar_init() {
    printf("[ libbar ] Loading bar library ...\n");
}

void __attribute__((destructor)) bar_cleanup() {
    printf("[ libbar ] bar closing ...\n");
}

extern "C"
{
    IDisplayModule *createDisplay() {
        printf("[ libbar ] Creating BarDisplayModule instance\n");
        return new BarDisplayModule();
    }
}