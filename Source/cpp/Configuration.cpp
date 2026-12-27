#include "Includes.h"

void SaveConfig() {
    std::ofstream file("config.cfg");

    if (!file.is_open())
        return;

    // Key bindings
    for (const auto& binding : keyBindings) {
        file << "bind " << binding.first << " " << *binding.second << "\n";
    }

    file << "\n";

    // Command bindings
    for (const auto& binding : commandBindings) {
        file << "bindcommand " << binding.first << " " << binding.second << "\n";
    }

    file << "\n";

    // controller bindings
    for (const auto& binding : controllerBindings) {
        file << "bindcontroller " << binding.first << " " << *binding.second << "\n";
    }

    file << "\n";

    // Display settings
    file << "screenwidth " << screenWidth << "\n";
    file << "screenheight " << screenHeight << "\n";

    // Gameplay / rendering settings
    file << "fov " << fov << "\n";
    file << "frametime " << frameTime << "\n";

    // Graphical settings
    file << "color " << color << "\n";
    file << "pausecolor " << pauseColor << "\n";
}

void LoadConfig() {
    std::ifstream file("config.cfg");

    if (!file.is_open())
        return;

    loadingConfig = true;

    std::string line;

    while (std::getline(file, line)) {
        if (!line.empty())
            console.HandleCommand(line);
    }

    file.close();
    loadingConfig = false;
}