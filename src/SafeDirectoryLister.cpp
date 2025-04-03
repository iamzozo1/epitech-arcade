/*
** EPITECH PROJECT, 2025
** Day11
** File description:
** SafeDirectoryLister
*/

#include "SafeDirectoryLister.hpp"

namespace arcade
{
    SafeDirectoryLister::SafeDirectoryLister() : _dir(NULL), _displayHidden(false)
    {}

    SafeDirectoryLister::SafeDirectoryLister(const std::string& path, bool hidden)
    {
        _dir = NULL;
        _displayHidden = false;
        open(path, hidden);
    }

    SafeDirectoryLister::~SafeDirectoryLister()
    {
        if (_dir != NULL)
            closedir(_dir);
    }

    bool SafeDirectoryLister::open(const std::string& path, bool hidden)
    {
        DIR *d = opendir(path.c_str());

        if (_dir != NULL)
            closedir(_dir);
        _dir = d;
        _displayHidden = hidden;
        if (d == NULL) {
            throw OpenDirectoryError();
        }
        return true;
    }

    static bool fileIsValid(std::string filename, bool hiddenAllowed)
    {
        if (filename.empty())
            return false;
        if (!hiddenAllowed && filename[0] == '.')
            return false;
        return true;
    }

    std::string SafeDirectoryLister::get()
    {
        std::string file;
        struct dirent* entry;
        bool fileValid = true;

        if (_dir == NULL)
            throw NoMoreFileException();
        do {
            entry = readdir(_dir);
            if (entry != NULL) {
                file = entry->d_name;
                fileValid = fileIsValid(file, _displayHidden);
            } else {
                closedir(_dir);
                _dir = NULL;
                throw NoMoreFileException();
            }
        } while (!fileValid);
        return file;
    }
} // namespace arcade

