/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** OpenGL
*/

#include <iostream>
#include "opengl/OpenGL.hpp"
#include "Error.hpp"

namespace opengl
{
    static std::unordered_map<std::string, sf::Texture> _textureCache;

    static unsigned int DESKTOP_WIDTH = sf::VideoMode::getDesktopMode().width;
    static unsigned int DESKTOP_HEIGHT = sf::VideoMode::getDesktopMode().height;

    OpenGL::OpenGL()
    {
        try {
            sf::VideoMode desktop = sf::VideoMode::getDesktopMode();

            _window = std::make_unique<sf::RenderWindow>(
                desktop,
                "Arcade - OpenGL",
                sf::Style::Fullscreen
            );

            if (!_window || !_window->isOpen()) {
                throw arcade::OpenGLInitializationError();
            }

            _window->setFramerateLimit(60);
            _window->setMouseCursorVisible(false);

            _clock = std::make_unique<arcade::Clock>();
            if (!_clock) {
                throw arcade::OpenGLInitializationError();
            }
            _clock->start();

            initColorMap();
            loadFont();
        } catch (const std::exception& e) {
            std::cerr << "OpenGL initialization failed: " << e.what() << std::endl;
            throw arcade::OpenGLInitializationError();
        }
    }

    OpenGL::~OpenGL()
    {
        try {
            _map.clear();
            if (_window) {
                if (_window->isOpen()) {
                    _window->close();
                }
                _window.reset();
            }
            _font.reset();
            _clock.reset();
            _textureCache.clear();
        } catch (const std::exception& e) {
            std::cerr << "Exception caught during OpenGL cleanup: " << e.what() << std::endl;
        } catch (...) {
            std::cerr << "Unknown exception caught during OpenGL cleanup" << std::endl;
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
        if (!_font->loadFromFile("assets/fonts/Boldonse-Regular.ttf")) {
            try {
                if (!_font->loadFromFile("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf")) {
                    throw arcade::FontLoadingError();
                }
            } catch (const std::exception& e) {
                std::cerr << "Font loading error: " << e.what() << std::endl;
                throw arcade::FontLoadingError();
            }
        }
    }

    std::vector<arcade::Keys> OpenGL::pollEvents()
    {
        std::vector<arcade::Keys> keys;

        if (!_window || !_window->isOpen()) {
            try {
                sf::VideoMode desktop = sf::VideoMode::getDesktopMode();
                _window = std::make_unique<sf::RenderWindow>(
                    desktop,
                    "Arcade - OpenGL",
                    sf::Style::Fullscreen
                );
                _window->setFramerateLimit(60);
                _window->setMouseCursorVisible(false);
            } catch (const std::exception& e) {
                std::cerr << "Failed to recreate window: " << e.what() << std::endl;
                return keys;
            }
        }

        sf::Event event;
        while (_window->pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                keys.push_back(arcade::Keys::QUIT);
            } else if (event.type == sf::Event::KeyPressed) {
                switch (event.key.code) {
                    case sf::Keyboard::N:
                        keys.push_back(arcade::Keys::MENU);
                        keys.push_back(arcade::Keys::RIGHT);
                        break;
                    case sf::Keyboard::G:
                        keys.push_back(arcade::Keys::MENU);
                        keys.push_back(arcade::Keys::UP);
                        break;
                    case sf::Keyboard::R:
                        keys.push_back(arcade::Keys::MENU);
                        keys.push_back(arcade::Keys::LEFT);
                        break;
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
                    case sf::Keyboard::M:
                        keys.push_back(arcade::Keys::MENU);
                        break;
                    default:
                        break;
                }
            } else if (event.type == sf::Event::MouseButtonPressed) {
                int gridX = event.mouseButton.x / CELL_SIZE;
                int gridY = event.mouseButton.y / CELL_SIZE;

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
        sf::Uint8 red = (colorCode >> 16) & 0xFF;
        sf::Uint8 green = (colorCode >> 8) & 0xFF;
        sf::Uint8 blue = colorCode & 0xFF;

        return sf::Color(red, green, blue);
    }

    void OpenGL::renderEntity(const std::shared_ptr<arcade::entity_t>& entity)
    {
        if (!entity || !_window || !_window->isOpen() || !_font) {
            return;
        }

        try {
            float x = entity->pos->x * CELL_SIZE;
            float y = entity->pos->y * CELL_SIZE;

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

            sf::Color color = getColor(entity->color);

            sf::RectangleShape rect(sf::Vector2f(CELL_SIZE - 1, CELL_SIZE - 1));
            rect.setPosition(x, y);
            rect.setFillColor(color);

            if (entity->opacity < 255) {
                sf::Color rectColor = rect.getFillColor();
                rectColor.a = entity->opacity;
                rect.setFillColor(rectColor);
            }

            _window->draw(rect);

            if (!entity->asciiDisplay.empty() && entity->asciiDisplay[0] != '#' && entity->asciiDisplay[0] != ' ') {
                sf::Text text;
                text.setFont(*_font);
                text.setString(entity->asciiDisplay[0]);
                text.setCharacterSize(20);
                text.setFillColor(sf::Color::Black);

                sf::FloatRect textBounds = text.getLocalBounds();
                text.setPosition(
                    x + (CELL_SIZE - textBounds.width) / 2 - textBounds.left,
                    y + (CELL_SIZE - textBounds.height) / 2 - textBounds.top
                );

                _window->draw(text);
            }
        } catch (const std::exception& e) {
            std::cerr << "Error rendering entity: " << e.what() << std::endl;
        }
    }

    void OpenGL::setMap(std::vector<std::shared_ptr<arcade::entity_t>> map)
    {
        _map = map;
        try {
            calculateMapBounds();
        } catch (const std::exception& e) {
            std::cerr << "Error calculating map bounds: " << e.what() << std::endl;
        }
    }

    void OpenGL::calculateMapBounds()
    {
        _mapBounds = {0, 0};
        for (const auto& entity : _map) {
            if (entity && entity->pos) {
                _mapBounds.x = std::max(_mapBounds.x, entity->pos->x + 1);
                _mapBounds.y = std::max(_mapBounds.y, entity->pos->y + 1);
            }
        }
    }

    void OpenGL::adjustWindowScale()
    {
        if (_mapBounds.x == 0 || _mapBounds.y == 0)
            return;

        float scaleX = static_cast<float>(DESKTOP_WIDTH) / (_mapBounds.x + 1);
        float scaleY = static_cast<float>(DESKTOP_HEIGHT) / (_mapBounds.y + 4);
        _cellSize = std::min(scaleX, scaleY);

        _cellSize = std::max(_cellSize, 10.0f);
    }

    void OpenGL::display()
    {
        try {
            if (!_window || !_window->isOpen()) {
                sf::VideoMode desktop = sf::VideoMode::getDesktopMode();
                _window = std::make_unique<sf::RenderWindow>(
                    desktop,
                    "Arcade - OpenGL",
                    sf::Style::Fullscreen
                );
                _window->setFramerateLimit(60);
                _window->setMouseCursorVisible(false);

                if (!_window || !_window->isOpen()) {
                    throw arcade::OpenGLInitializationError();
                }
            }

            if (_clock->getElapsedTimeInMilliSeconds() > MILLISECONDS_BETWEEN_FRAMES) {
                _window->clear(sf::Color(50, 50, 50));

                calculateMapBounds();
                adjustWindowScale();

                float offsetX = (DESKTOP_WIDTH - (_mapBounds.x * _cellSize)) / 2;
                float offsetY = (DESKTOP_HEIGHT - (_mapBounds.y * _cellSize)) / 2 - 30;

                auto renderTextElement = [&](const std::shared_ptr<arcade::entity_t>& entity) {
                    if (!entity || !entity->pos) return;
                    
                    sf::Text text;
                    text.setFont(*_font);
                    text.setString(entity->text);
                    sf::Color textColor = entity->color > 0 ? getColor(entity->color) : sf::Color::White;
                    text.setFillColor(textColor);

                    float x = offsetX + (entity->pos->x * _cellSize);
                    float y = offsetY + (entity->pos->y * _cellSize);
                    text.setCharacterSize(static_cast<unsigned int>(_cellSize * 0.7f));

                    bool isCenteredMessage = false;
                    if (entity->text.length() > 3) {
                        std::string upperText = entity->text;
                        std::transform(upperText.begin(), upperText.end(), upperText.begin(), ::toupper);

                        isCenteredMessage =
                            upperText.find("GAME OVER") != std::string::npos ||
                            upperText.find("YOU WIN") != std::string::npos ||
                            upperText.find("PRESS") != std::string::npos ||
                            upperText == "ARCADE";
                    }

                    if (isCenteredMessage) {
                        sf::FloatRect bounds = text.getLocalBounds();
                        x = offsetX + ((_mapBounds.x * _cellSize) - bounds.width) / 2;
                    }

                    text.setPosition(x, y);
                    _window->draw(text);
                };

                for (const auto& entity : _map) {
                    if (!entity || !entity->pos) continue;
                    
                    if (entity->opacity > 0 && entity->text.empty()) {
                        float x = offsetX + (entity->pos->x * _cellSize);
                        float y = offsetY + (entity->pos->y * _cellSize);

                        if (!entity->assetName.empty()) {
                            try {
                                if (_textureCache.find(entity->assetName) == _textureCache.end()) {
                                    sf::Texture texture;
                                    if (texture.loadFromFile(entity->assetName)) {
                                        _textureCache[entity->assetName] = texture;
                                    } else {
                                        throw arcade::TextureLoadingError(entity->assetName);
                                    }
                                }

                                if (_textureCache.find(entity->assetName) != _textureCache.end()) {
                                    sf::Sprite sprite(_textureCache[entity->assetName]);

                                    float scaleX = _cellSize / sprite.getTextureRect().width;
                                    float scaleY = _cellSize / sprite.getTextureRect().height;
                                    sprite.setScale(scaleX, scaleY);

                                    if (entity->rotation != 0) {
                                        sprite.setOrigin(sprite.getTextureRect().width / 2.0f,
                                                        sprite.getTextureRect().height / 2.0f);
                                        sprite.setPosition(x + _cellSize / 2, y + _cellSize / 2);
                                        sprite.setRotation(entity->rotation);
                                    } else {
                                        sprite.setPosition(x, y);
                                    }

                                    if (entity->opacity < 100) {
                                        sf::Color color = sprite.getColor();
                                        color.a = entity->opacity * 2.55f;
                                        sprite.setColor(color);
                                    }

                                    _window->draw(sprite);
                                    continue;
                                }
                            } catch (const arcade::TextureLoadingError& e) {
                                std::cerr << e.what() << std::endl;
                            } catch (const std::exception& e) {
                                std::cerr << "Texture rendering error: " << e.what() << std::endl;
                            }
                        }

                        sf::RectangleShape cell(sf::Vector2f(_cellSize - 1, _cellSize - 1));
                        cell.setPosition(x, y);

                        char displayChar = entity->asciiDisplay.empty() ? '?' : entity->asciiDisplay[0];
                        sf::Color color = _colorMap.count(displayChar) ? _colorMap[displayChar] : sf::Color::White;
                        if (entity->color > 0)
                            color = getColor(entity->color);

                        cell.setFillColor(color);
                        _window->draw(cell);

                        if (!entity->asciiDisplay.empty() && displayChar != '#' && displayChar != ' ') {
                            sf::Text text;
                            text.setFont(*_font);
                            text.setString(displayChar);
                            text.setCharacterSize(static_cast<unsigned int>(_cellSize * 0.6f));
                            text.setFillColor(sf::Color::Black);

                            sf::FloatRect bounds = text.getLocalBounds();
                            text.setPosition(
                                x + (_cellSize - bounds.width) / 2 - bounds.left,
                                y + (_cellSize - bounds.height) / 2 - bounds.top
                            );
                            _window->draw(text);
                        }
                    }
                }

                for (const auto& entity : _map) {
                    if (entity && entity->opacity > 0 && !entity->text.empty()) {
                        renderTextElement(entity);
                    }
                }

                _window->display();
                _clock->restart();
            }
        } catch (const arcade::OpenGLInitializationError& e) {
            std::cerr << "Critical OpenGL error: " << e.what() << std::endl;
        } catch (const std::exception& e) {
            std::cerr << "OpenGL display error: " << e.what() << std::endl;
        }
    }
} // namespace opengl

extern "C" {
    arcade::IDisplayModule* entryPoint()
    {
        try {
            return new opengl::OpenGL();
        } catch (const std::exception& e) {
            std::cerr << "Failed to initialize OpenGL module: " << e.what() << std::endl;
            return nullptr;
        }
    }
}
