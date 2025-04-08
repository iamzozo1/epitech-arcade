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

namespace arcade
{
    class MapSizeError : public std::exception {
        public:
            const char* what() const noexcept override;
    };

    class UpdatePosElementOutofRangeError : public std::exception {
        public:
            const char* what() const noexcept override;
    };

    class UpdatePosElementForbiddenError : public std::exception {
        public:
            const char* what() const noexcept override;
    };

    class NoEmptyPositionError : public std::exception {
        public:
            const char* what() const noexcept override;
    };

    class CollisionWithBodyError : public std::exception {
        public:
            const char* what() const noexcept override;
    };

    class NoElementAtPositionError : public std::exception {
        public:
            const char* what() const noexcept override;
    };

    class ElementNotFoundError : public std::exception {
        public:
            const char* what() const noexcept override;
    };

    class NoAsciiCharToDisplayError : public std::exception {
        public:
            const char* what() const noexcept override;
    };

    class OpenDirectoryError : public std::exception {
        public:
            const char* what() const noexcept override;
    };

    class NoMoreFileException : public std::exception {
        public:
            const char* what() const noexcept override;
    };

    class GraphicLibNotFoundError : public std::exception {
        public:
            const char* what() const noexcept override;
    };

    class GameNotFoundError : public std::exception {
        public:
            const char* what() const noexcept override;
    };

    class OpenGLInitializationError : public std::exception {
        public:
            const char* what() const noexcept override;
    };

    class TextureLoadingError : public std::exception {
        private:
            std::string _message;
        public:
            TextureLoadingError(const std::string& assetPath);
            const char* what() const noexcept override;
    };

    class FontLoadingError : public std::exception {
        public:
            const char* what() const noexcept override;
    };

} // namespace arcade

#endif /* !ERROR_HPP_ */
