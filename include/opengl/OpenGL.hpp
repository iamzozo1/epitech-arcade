/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** OpenGL
*/

#ifndef OPENGL_HPP_
    #define OPENGL_HPP_
    #include <vector>
    #include <memory>
    #include <unordered_map>
    #include <SFML/Graphics.hpp>
    #include <SFML/Window.hpp>
    #include "../IDisplayModule.hpp"
    #include "../Clock.hpp"
    #include "../entity.hpp"

    #define CELL_SIZE 32
    #define WINDOW_WIDTH 1920
    #define WINDOW_HEIGHT 1080
    #define MILLISECONDS_BETWEEN_FRAMES 16 // ~60 FPS

    #define LIB_NAME "arcade_opengl.so"

namespace opengl
{
    class OpenGL : public arcade::IDisplayModule
    {
    public:
        OpenGL();
        ~OpenGL() override;

        const std::string getName() const override { return std::string(LIB_NAME); }
        void setMap(std::vector<std::shared_ptr<arcade::entity_t>> map) override { _map = map; }

        std::vector<arcade::Keys> pollEvents() override;
        void display() override;

    private:
        std::vector<std::shared_ptr<arcade::entity_t>> _map;
        std::unique_ptr<sf::RenderWindow> _window;
        std::unique_ptr<arcade::Clock> _clock;
        std::unordered_map<char, sf::Color> _colorMap;
        std::unique_ptr<sf::Font> _font;

        sf::Vector2i _mapBounds;
        float _cellSize;

        void initColorMap();
        void loadFont();
        void renderEntity(const std::shared_ptr<arcade::entity_t>& entity);
        sf::Color getColor(unsigned int colorCode) const;
        void calculateMapBounds();
        void adjustWindowScale();
    };
} // namespace opengl

extern "C" {
    arcade::IDisplayModule* createOpenGLDisplayInstance();
}

#endif /* !OPENGL_HPP_ */
