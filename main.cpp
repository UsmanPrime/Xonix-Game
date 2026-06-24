/*
 * Xonix Game - Data Structure Project
 * Name: Usman Ibrahim    Roll No: 24i-2038
 * Name: Alishba Inam     Roll No: 24i-2036
 */



#include "MenuManager.h"
#include "Auth.h"
#include <SFML/Graphics.hpp>
#include <ctime>

int main(int argc, char* argv[]) {
    srand(time(0)); // Initialize random seed for enemy movement
    
    // Check if fullscreen mode was requested via command-line argument
    bool useFullscreen = false;
    for (int i = 1; i < argc; i++) {
        std::string arg = argv[i];
        if (arg == "--fullscreen" || arg == "-f") {
            useFullscreen = true;
        }
    }
    
    // Detect desktop resolution and create window accordingly
    sf::VideoMode desktopMode = sf::VideoMode::getDesktopMode();
    sf::RenderWindow window(sf::VideoMode({0u, 0u}), "temp"); // placeholder, replaced below
    window.close();
    
    if (useFullscreen) {
        // Use the best available fullscreen mode
        auto fullscreenModes = sf::VideoMode::getFullscreenModes();
        if (!fullscreenModes.empty()) {
            window.create(fullscreenModes[0], "Xonix Game - Professional Edition", sf::Style::Fullscreen);
        } else {
            window.create(desktopMode, "Xonix Game - Professional Edition", sf::Style::Fullscreen);
        }
    } else {
        // Windowed mode: use 1920x1080 if display supports it, otherwise fit to desktop
        unsigned int winW = 1920u;
        unsigned int winH = 1080u;
        if (desktopMode.size.x < 1920 || desktopMode.size.y < 1080) {
            winW = static_cast<unsigned int>(desktopMode.size.x * 0.9f);
            winH = static_cast<unsigned int>(desktopMode.size.y * 0.9f);
        }
        window.create(sf::VideoMode({winW, winH}), "Xonix Game - Professional Edition");
    }
    
    window.setFramerateLimit(60);
    window.setVerticalSyncEnabled(true);
    
    // Create and set window icon (32x32 "X" logo)
    const unsigned int iconSize = 32;
    std::uint8_t iconPixels[iconSize * iconSize * 4];
    
    // Create a cyan "X" logo on dark background
    for (unsigned int y = 0; y < iconSize; y++) {
        for (unsigned int x = 0; x < iconSize; x++) {
            unsigned int index = (y * iconSize + x) * 4;
            
            // Check if pixel is part of the X shape
            int dx = static_cast<int>(x) - static_cast<int>(y);
            int dy = static_cast<int>(x) - static_cast<int>(iconSize - 1 - y);
            bool isX = (abs(dx) <= 2) || (abs(dy) <= 2);
            
            // Border
            bool isBorder = (x == 0 || x == iconSize-1 || y == 0 || y == iconSize-1);
            
            if (isBorder) {
                iconPixels[index + 0] = 0;   // R
                iconPixels[index + 1] = 255; // G
                iconPixels[index + 2] = 255; // B
                iconPixels[index + 3] = 255; // A
            } else if (isX) {
                iconPixels[index + 0] = 0;   // R - Cyan X
                iconPixels[index + 1] = 255; // G
                iconPixels[index + 2] = 255; // B
                iconPixels[index + 3] = 255; // A
            } else {
                iconPixels[index + 0] = 10;  // R - Dark background
                iconPixels[index + 1] = 10;  // G
                iconPixels[index + 2] = 30;  // B
                iconPixels[index + 3] = 255; // A
            }
        }
    }
    
    window.setIcon(sf::Vector2u(iconSize, iconSize), iconPixels);
    
    // Initialize authentication system (loads users from file)
    AuthManager authManager;
    
    // Initialize menu manager and start game loop
    MenuManager menuManager(&window, &authManager);
    menuManager.run();
    
    return 0;
}
