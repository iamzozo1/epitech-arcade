#include <stdio.h>
#include <string>
#include "IDisplayModule.hpp"

class FooDisplayModule : public IDisplayModule
{
private:
    std::string _name;

public:
    FooDisplayModule() : _name("foo") {}
    ~FooDisplayModule() override = default;

    void init() {
        printf("[ libfoo ] foo display module initialized\n");
    }

    void stop() {
        printf("[ libfoo ] foo display module stopped\n");
    }

    const std::string &getName() const override {
        return _name;
    }
};

void __attribute__((constructor)) foo_init() {
    printf("[ libfoo ] Loading foo library ...\n");
}

void __attribute__((destructor)) foo_cleanup() {
    printf("[ libfoo ] foo closing ...\n");
}

extern "C"
{
    IDisplayModule *createDisplay() {
        printf("[ libfoo ] Creating fooDisplayModule instance\n");
        return new FooDisplayModule();
    }
}