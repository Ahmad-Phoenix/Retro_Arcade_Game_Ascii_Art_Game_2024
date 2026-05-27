#pragma once
#include <iostream>
#include <vector>

class clsMap
{
private:
    std::vector<std::vector<char>> _vMap;
    static const char _WALL = '#';
    static const char _FRUIT = '.';
    static const char _PlayerShape = 'P';
    static const char _EnemyShape = 'E';
    static std::string _FullMap;

    static void _ColorTheMap(char cell)
    {
        const std::string RESET = "\033[0m";
        const std::string RED = "\033[31m";
        const std::string GREEN = "\033[32m";
        const std::string YELLOW = "\033[33m";
        const std::string BLUE = "\033[34m";
        const std::string MAGENTA = "\033[35m";
        const std::string CYAN = "\033[36m";
        const std::string WHITE = "\033[37m";
        const std::string DARK_GRAY = "\033[90m";
        const std::string BROWN = "\033[33m";
        const std::string DARK_PURPLE = "\033[35m";
        const std::string ORANGE = "\033[38;5;208m";
        const std::string BRIGHT_RED = "\033[91m";
        const std::string BRIGHT_YELLOW = "\033[93m";

        switch (cell)
        {
        case _WALL:
            std::cout << BLUE << cell << RESET;
            break;
        case _FRUIT:
            std::cout << BRIGHT_RED << cell << RESET;
            break;
        case _PlayerShape:
            std::cout << YELLOW << cell << RESET;
            break;
        case '*': // Bullet
            std::cout << YELLOW << cell << RESET;
            break;
        case 'S': // Shiled
            std::cout << CYAN << cell << RESET;
            break;
        default:
            std::cout << WHITE << cell << RESET;
            break;
        }
    }

public:

    std::vector<std::vector<char>> GetMap()
    {
        return _vMap;
    }

    __declspec(property(get = GetMap)) std::vector<std::vector<char>> vMap;

    char GetWALL()
    {
        return _WALL;
    }

    __declspec(property(get = GetWALL)) char WALL;

    static void Draw(const std::vector<std::vector<char>>& vMap)
    {
        for (const auto& row : vMap)
        {
            for (const char& cell : row)
            {
                _ColorTheMap(cell);
            }
            std::cout << std::endl;
        }
    }
};
