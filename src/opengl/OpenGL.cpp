/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** OpenGL
*/

#include <iostream>
#include "opengl/OpenGL.hpp"

namespace opengl
{
    OpenGL::OpenGL()
    {
        // Create SFML window (which uses OpenGL under the hood)
        _window = std::make_unique<sf::RenderWindow>(
            sf::VideoMode(WINDOW_WIDTH, WINDOW_HEIGHT),
            "Arcade - OpenGL",
            sf::Style::Titlebar | sf::Style::Close
        );
        
        // Limit framerate
        _window->setFramerateLimit(60);
        
        // Initialize clock
        _clock = std::make_unique<arcade::Clock>();
        _clock->start();
        
        // Initialize color map
        initColorMap();
        
        // Load font
        loadFont();
    }

    OpenGL::~OpenGL()
    {
        if (_window && _window->isOpen()) {
            _window->close();
        }
    }
    
    void OpenGL::initColorMap()
    {
        _colorMap = {
            {'#', sf::Color(100, 100, 100)},  // Hidden cell
            {'F', sf::Color::Yellow},         // Flag
            {'*', sf::Color::Red},            // Mine
            {' ', sf::Color(200, 200, 200)},  // Empty cell
            {'0', sf::Color(200, 200, 200)},  // 0 mines around (same as empty)
            {'1', sf::Color::Blue},           // 1 mine around
            {'2', sf::Color::Green},          // 2 mines around
            {'3', sf::Color::Red},            // 3 mines around
            {'4', sf::Color(75, 0, 130)},     // 4 mines around (Indigo)
            {'5', sf::Color(128, 0, 0)},      // 5 mines around (Maroon)
            {'6', sf::Color(0, 128, 128)},    // 6 mines around (Teal)
            {'7', sf::Color::Black},          // 7 mines around
            {'8', sf::Color(128, 128, 128)},  // 8 mines around (Gray)
            {'@', sf::Color(255, 165, 0)},    // Cursor (Orange)
        };
    }
    
    void OpenGL::loadFont()
    {
        _font = std::make_unique<sf::Font>();
        if (!_font->loadFromFile("/usr/share/fonts/truetype/dejavu/DejaVuSansMono.ttf")) {
            std::cerr << "Failed to load font, trying fallback..." << std::endl;
            // Try a different common system font as fallback
            if (!_font->loadFromFile("/usr/share/fonts/truetype/liberation/LiberationMono-Regular.ttf")) {
                std::cerr << "Failed to load fallback font" << std::endl;
            }
        }
    }

    std::vector<arcade::Keys> OpenGL::pollEvents()
    {
        std::vector<arcade::Keys> keys;
        sf::Event event;
        
        while (_window->pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                keys.push_back(arcade::Keys::QUIT);
            } else if (event.type == sf::Event::KeyPressed) {
                switch (event.key.code) {
                    case sf::Keyboard::Up:
                        keys.push_back(arcade::Keys::UP);
                        break;
                    case sf::Keyboard::Down:
                        keys.push_back(arcade::Keys::DOWN);
                        break;
                    case sf::Keyboard::Left:
                        keys.push_back(arcade::Keys::LEFT);
                        break;
                    case sf::Keyboard::Right:
                        keys.push_back(arcade::Keys::RIGHT);
                        break;
                    case sf::Keyboard::Space:
                        keys.push_back(arcade::Keys::SECONDARY_ACTION);
                        break;
                    case sf::Keyboard::Return:
                        keys.push_back(arcade::Keys::MAIN_ACTION);
                        break;
                    case sf::Keyboard::Escape:
                    case sf::Keyboard::Q:
                        keys.push_back(arcade::Keys::QUIT);
                        break;
                    case sf::Keyboard::N:
                        keys.push_back(arcade::Keys::N);
                        break;
                    case sf::Keyboard::O:
                        keys.push_back(arcade::Keys::O);
                        break;
                    default:
                        break;
                }
            } else if (event.type == sf::Event::MouseButtonPressed) {
                // Convert pixel position to grid coordinates
                int gridX = event.mouseButton.x / CELL_SIZE;
                int gridY = event.mouseButton.y / CELL_SIZE;
                
                // Update cursor position in game logic
                // (We would need to pass this to the game, but for now we handle it via keypresses)
                if (event.mouseButton.button == sf::Mouse::Left) {
                    keys.push_back(arcade::Keys::MAIN_ACTION);
                } else if (event.mouseButton.button == sf::Mouse::Right) {
                    keys.push_back(arcade::Keys::SECONDARY_ACTION);
                }
            }
        }
        
        return keys;
    }
    
    sf::Color OpenGL::getColor(unsigned int colorCode) const
    {
        switch (colorCode) {
            case 0: return sf::Color::White;    // Default
            case 1: return sf::Color::Red;      // Mines
            case 2: return sf::Color::Blue;     // Numbers
            case 3: return sf::Color::Yellow;   // Flags
            case 4: return sf::Color::Green;    // Cursor
            default: return sf::Color::White;
        }
    }
    
    void OpenGL::renderEntity(const std::shared_ptr<arcade::entity_t>& entity)
    {
        // Position in pixels
        float x = entity->pos->x * CELL_SIZE;
        float y = entity->pos->y * CELL_SIZE;
        
        // Check if entity has text to render
        if (!entity->text.empty()) {
            sf::Text text;
            text.setFont(*_font);
            text.setString(entity->text);
            text.setCharacterSize(14);
            text.setFillColor(getColor(entity->color));
            text.setPosition(x, y);
            _window->draw(text);
            return;
        }
        
        // Get display character and color
        char displayChar = '?';
        if (!entity->asciiDisplay.empty()) {
            displayChar = entity->asciiDisplay[0];
        }
        
        sf::Color color = sf::Color::White;
        if (_colorMap.find(displayChar) != _colorMap.end()) {
            color = _colorMap[displayChar];
        }
        
        // Override with entity color if specified
        if (entity->color > 0) {
            color = getColor(entity->color);
        }
        
        // Draw a colored rectangle for the cell
        sf::RectangleShape rect(sf::Vector2f(CELL_SIZE - 1, CELL_SIZE - 1));
        rect.setPosition(x, y);
        rect.setFillColor(color);
        
        // Apply opacity
        if (entity->opacity < 255) {
            sf::Color rectColor = rect.getFillColor();
            rectColor.a = entity->opacity;
            rect.setFillColor(rectColor);
        }
        
        _window->draw(rect);
        
        // Draw the text on top for numbers and symbols
        if (displayChar != '#' && displayChar != ' ') {
            sf::Text text;
            text.setFont(*_font);
            text.setString(displayChar);
            text.setCharacterSize(20);
            text.setFillColor(sf::Color::Black);
            
            // Center the text in the cell
            sf::FloatRect textBounds = text.getLocalBounds();
            text.setPosition(
                x + (CELL_SIZE - textBounds.width) / 2 - textBounds.left,
                y + (CELL_SIZE - textBounds.height) / 2 - textBounds.top
            );
            
            _window->draw(text);
        }
    }

    void OpenGL::display()
    {
        if (_clock->getElapsedTimeInMilliSeconds() > MILLISECONDS_BETWEEN_FRAMES) {
            _window->clear(sf::Color(50, 50, 50));
            
            // Draw all entities
            for (const auto& entity : _map) {
                if (entity->opacity > 0) {
                    renderEntity(entity);
                }
            }
            
            _window->display();
            _clock->restart();
        }
    }
} // namespace opengl

// Entry point for dynamic loading
extern "C" {
    arcade::IDisplayModule* createDisplayInstance()
    {
        return new opengl::OpenGL();
    }
}
