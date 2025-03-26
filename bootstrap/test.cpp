#include <stdio.h>
#include <dlfcn.h>
#include <stdlib.h>
#include "dlloader.hpp"
#include "IDisplayModule.hpp"
#include <iostream>

int main() {
    try {
        char *libs[] = {"./libfoo.so", "./libbar.so", "./libgra.so"};
        for (int i = 0; i < 3; i++) {
            DLLoader<IDisplayModule> barLoader(libs[i]);
            barLoader.load();
            
            IDisplayModule *barDisplay = barLoader.getInstance("createDisplay");
            
            barDisplay->init();
            barDisplay->stop();
            delete barDisplay;
            barLoader.close();
        }
    } catch (const std::exception &e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}