#include "TideApp.hpp"
#include <iostream>

int main(int argc, char* argv[]) {
    Tide::TideApp app;

    if (argc > 1 && std::string(argv[1]) == "--test-run") {
        std::string sample = (argc > 2) ? argv[2] : "sample.cpp";
        app.runHeadlessVerification(sample);
        return 0;
    }

    std::string fileToOpen = (argc > 1) ? argv[1] : "";
    if (!app.initialize(fileToOpen)) {
        std::cerr << "Error initializing Tide IDE." << std::endl;
        return 1;
    }

    app.run();
    return 0;
}
