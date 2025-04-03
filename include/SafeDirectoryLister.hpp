/*
** EPITECH PROJECT, 2025
** Day11
** File description:
** SafeDirectoryLister
*/

#ifndef SAFEDIRECTORYLISTER_HPP_
    #define SAFEDIRECTORYLISTER_HPP_
    #include <dirent.h>
    #include <exception>
    #include <string>
    #include "SafeDirectoryLister.hpp"
    #include "Error.hpp"

namespace arcade
{
    class SafeDirectoryLister {
        public:
            SafeDirectoryLister();
            SafeDirectoryLister(const std::string& path, bool hidden);
            ~SafeDirectoryLister();
            SafeDirectoryLister(const SafeDirectoryLister&) = delete;
            SafeDirectoryLister& operator=(const SafeDirectoryLister&) = delete;
            SafeDirectoryLister(SafeDirectoryLister&&) = delete;
            SafeDirectoryLister& operator=(SafeDirectoryLister&&) = delete;


            bool open(const std::string& path, bool hidden);
            std::string get();

        protected:
            DIR* _dir;
            bool _displayHidden = false;
        private:
    };
} // namespace arcade

#endif /* !SAFEDIRECTORYLISTER_HPP_ */
