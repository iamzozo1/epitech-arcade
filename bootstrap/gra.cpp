#include <stdio.h>
#include <string>
#include "IDisplayModule.hpp"

class GraDisplayModule : public IDisplayModule
{
private:
    std::string _name;

public:
    GraDisplayModule() : _name("gra") {}
    ~GraDisplayModule() override = default;

    void init() override {
        printf("[ libgra ] gra display module initialized\n");
    }

    void stop() override {
        printf("[ libgra ] gra display module stopped\n");
    }

    const std::string &getName() const override {
        return _name;
    }
};

void __attribute__((constructor)) gra_init() {
    printf("[ libgra ] Loading gra library ...\n");
}

void __attribute__((destructor)) gra_cleanup() {
    printf("[ libgra ] gra closing ...\n");
}

extern "C"
{
    IDisplayModule *createDisplay() {
        printf("[ libgra ] Creating graDisplayModule instance\n");
        return new GraDisplayModule();
    }
}