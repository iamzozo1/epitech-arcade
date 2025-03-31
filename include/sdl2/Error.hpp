/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** Error
*/

#ifndef ERROR_HPP_
    #define ERROR_HPP_

    #include <exception>
    #include <string>
    #include <SDL2/SDL.h>

namespace sdl
{
    class SDLInitError : public std::exception {
        public:
            const char* what() const noexcept override;
    };

    class SDLInitWindowError : public std::exception {
        public:
            const char* what() const noexcept override;
    };

    class SDLRenderCopyError : public std::exception {
        public:
            const char* what() const noexcept override;
    };

    class SDLInitRendererError : public std::exception {
        public:
            const char* what() const noexcept override;
    };

    class SDLInitFontError : public std::exception {
        public:
            SDLInitFontError(bool getErrorMessage = true) : _getErrorMessage(getErrorMessage) {}
            const char* what() const noexcept override;
        private:
            bool _getErrorMessage;
    };

    class SDLCreateTextTextureError : public std::exception {
        public:
            SDLCreateTextTextureError(std::string string) : _string(string) {};
            const char* what() const noexcept override;
        private:
            std::string _string;
    };

    class SDLCreateSpriteTextureError : public std::exception {
        public:
            SDLCreateSpriteTextureError(std::string string) : _string(string) {};
            const char* what() const noexcept override;
        private:
            std::string _string;
    };

    class SDLSpriteLoadError : public std::exception {
        public:
            SDLSpriteLoadError(std::string assetName) : _assetName(assetName) {};
            const char* what() const noexcept override;
        private:
            std::string _assetName;
    };
} // namespace sdl

#endif /* !ERROR_HPP_ */
