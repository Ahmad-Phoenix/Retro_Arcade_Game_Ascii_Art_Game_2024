#pragma once
#include <iostream>
#include <vector>
#include "clsShotBullet.h"
#include "clsPlayer.h"

class clsEnemy : public clsPlayer
{
private:

    char _EnemyShape = 'E';
    float _Speed;
    float _Score;
    float _EnemyX;
    float _EnemyY;
    float _PlayerX;
    float _PlayerY;

    static void _ConvertLineToEnemyObject(clsEnemy& E, std::string Line, std::string Seperator = "#//#")
    {
        std::vector <std::string> vPlayerEnemy = Split(Line, Seperator);

        /*
        |-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+|
        | Player Info And Enemy Stored In File.                                                      |
        | Format                                                                                     |
        | PlayerX#//#PlayerY#//#EnemyX#//#EnemyY#//#IsPlayerAlive#//#PlayerLastDirInput#//#Scores    |
        | 0#//#0#//#0#//#0#//#false#//#false#//#0                                                    |                      
        |-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+|
        */

        E._PlayerX = stof(vPlayerEnemy[0]);
        E._PlayerY = stof(vPlayerEnemy[1]);
        E._EnemyX = stof(vPlayerEnemy[2]);
        E._EnemyY = stof(vPlayerEnemy[3]);
        E.IsPlayerAlive = (vPlayerEnemy[4] == "1") ? true : false;
        E._PlayerLastDirInput = static_cast<enPlayerInputDir>(stoi(vPlayerEnemy[5])); // cast player from number dir to enum
        E._Score = stof(vPlayerEnemy[6]);

    }

    static void _LoadFilesDataFromPlayerEnemyFiles(clsEnemy& E)
    {

        std::fstream MyFile;

        MyFile.open("PlayerAndEnemy.txt", std::ios::in);

        if (MyFile.is_open())
        {
            std::string Line;
            std::getline(MyFile, Line);
            _ConvertLineToEnemyObject(E, Line);
            MyFile.close();
        }
    }

    std::string _ConvertFileObjectToLine(std::string Seperator = "#//#")
    {

        std::string PlayerInfoLine = "";

        PlayerInfoLine += std::to_string(_PlayerX) + Seperator;
        PlayerInfoLine += std::to_string(_PlayerY) + Seperator;
        PlayerInfoLine += std::to_string(_EnemyX) + Seperator;
        PlayerInfoLine += std::to_string(_EnemyY) + Seperator;
        PlayerInfoLine += std::to_string(IsPlayerAlive) + Seperator;
        PlayerInfoLine += std::to_string(_PlayerLastDirInput) + Seperator;
        PlayerInfoLine += std::to_string(_Score);

        return PlayerInfoLine;
    }

    void _SaveFileDateToFile()
    {
        std::fstream MyFile;

        MyFile.open("PlayerAndEnemy.txt", std::ios::out);

        if (MyFile.is_open())
        {
            std::string Line;

            Line = _ConvertFileObjectToLine();
            MyFile << Line << std::endl;

            MyFile.close();
        }
    }

    static void _LoadMapFromFile(clsEnemy& E)
    {
        E._vMap.clear();
        std::fstream MyFile;
        MyFile.open("vMap.txt", std::ios::in);

        if (MyFile.is_open())
        {
            std::string line;

            while (std::getline(MyFile, line))
            {
                std::vector<char> row(line.begin(), line.end());
                E._vMap.push_back(row);
            }

            MyFile.close();
        }
    }

    void _SaveVMapDataToFile()
    {
        std::fstream MyFile;

        MyFile.open("vMap.txt", std::ios::out);

        if (MyFile.is_open())
        {
            for (const auto& row : _vMap)
            {
                for (const char& cell : row)
                {
                    MyFile << cell;
                }
                MyFile << std::endl;
            }

            MyFile.close();
        }
    }


public:

    clsEnemy()
    {
        _WALL = '#';
        _EMPTYPATH = ' ';
        _FRUIT = '.';

    }

    void SetEnemyShape(char EnemyShape)
    {
        _EnemyShape = EnemyShape;
    }

    char GetEnemyShape() const { return _EnemyShape; }

    __declspec(property(get = GetEnemyShape, put = SetEnemyShape)) char EnemyShape;

    void SetWALLShape(char WALL)
    {
        _WALL = WALL;
    }

    char GetWALLShape() const
    {
        return _WALL;
    }

    __declspec(property(get = GetWALLShape, put = SetWALLShape)) char WALL;

    void SetEMPTYPATHShape(char EMPTYPATH)
    {
        _EMPTYPATH = EMPTYPATH;
    }

    char GetEMPTYPATHShape() const
    {
        return _EMPTYPATH;
    }

    __declspec(property(get = GetEMPTYPATHShape, put = SetEMPTYPATHShape)) char EMPTYPATH;

    void SetFruti(char FRUIT)
    {
        _FRUIT = FRUIT;
    }

    char GetFruti() const
    {
        return _FRUIT;
    }

    __declspec(property(get = GetFruti, put = SetFruti)) char FRUIT;

    void SetEnemyX(float EnemyX)
    {
        _EnemyX = EnemyX;
    }

    float GetEnemyX() const
    {
        return _EnemyX;
    }

    __declspec(property(get = GetEnemyX, put = SetEnemyX)) float EnemyX;

    void SetEnemyY(float EnemyY)
    {
        _EnemyY = EnemyY;
    }

    float GetEnemyY() const
    {
        return _EnemyY;
    }

    __declspec(property(get = GetEnemyY, put = SetEnemyY)) float EnemyY;

    void SetMap(std::vector<std::vector<char>>& vMap)
    {
        _vMap = vMap;
    }

    std::vector<std::vector<char>> GetMap()
    {
        return _vMap;
    }

    __declspec(property(get = GetMap, put = SetMap)) std::vector<std::vector<char>> vMap;

    static void Move()
    {
        clsEnemy E;
        _LoadFilesDataFromPlayerEnemyFiles(E);
        _LoadMapFromFile(E);
        _UpdateEnemy(E);

    }


private:

    char _ChangeEnemyShape(enPlayerInputDir ButtonPressed)
    {
        switch (ButtonPressed)
        {
        case enPlayerInputDir::eUp:
            return '^';
            break;
        case enPlayerInputDir::eRight:
            return '>';
            break;
        case enPlayerInputDir::eDown:
            return 'v';
            break;
        case enPlayerInputDir::eLeft:
            return '<';
            break;
        }
    }

    void _GetRandomSpawn(float& Rows, float& Columns)
    {
        do
        {
            Rows = _RandomNumber(2, 28);
            Columns = Rows / 2;

        } while (_vMap[Rows][Columns] == WALL);
    }

    bool _MoveEnemyUp()
    {
        if (_EnemyX > _PlayerX)
        {
            float X = (_EnemyX - 1);
            if (!((_vMap[X][_EnemyY] == _WALL || _vMap[X + 1][_EnemyY] == _WALL) || (_vMap[X][_EnemyY] == '<' || _vMap[X][_EnemyY] == '>' || _vMap[X][_EnemyY] == '^' || _vMap[X][_EnemyY] == 'v' || _vMap[X][_EnemyY] == 'E')))
            {
                if (X >= _PlayerX)
                {
                    _UpdateCurrentPosition(enPlayerInputDir::eUp, X, _EnemyY, _vMap);

                    _vMap[X][_EnemyY] = _ChangeEnemyShape(enPlayerInputDir::eUp);
                    _EnemyX = X;
                    return true;
                }
            }
        }
        return false;
    }

    bool _MoveEnemyRight()
    {
        if (_EnemyY < _PlayerY)
        {
            float Y = (_EnemyY + 1);
            if (!((_vMap[_EnemyX][Y] == _WALL || _vMap[_EnemyX][Y - 1] == _WALL) || (_vMap[_EnemyX][Y] == '<' || _vMap[_EnemyX][Y] == '>' || _vMap[_EnemyX][Y] == '^' || _vMap[_EnemyX][Y] == 'v' || _vMap[_EnemyX][Y] == 'E')))
            {
                if (Y <= _PlayerY)
                {
                    _UpdateCurrentPosition(enPlayerInputDir::eRight, _EnemyX, Y, _vMap);

                    _vMap[_EnemyX][Y] = _ChangeEnemyShape(enPlayerInputDir::eRight);
                    _EnemyY = Y;
                    return true;
                }
            }
        }
        return false;
    }

    bool _MoveEnemyDown()
    {
        if (_EnemyX < _PlayerX)
        {
            float X = (_EnemyX + 1);
            if (!((_vMap[X][_EnemyY] == _WALL || _vMap[X - 1][_EnemyY] == _WALL) || (_vMap[X][_EnemyY] 
                == '<' || _vMap[X][_EnemyY] == '>' || _vMap[X][_EnemyY] == '^' || _vMap[X][_EnemyY]
                == 'v' || _vMap[X][_EnemyY] == 'E')))
            {
                if (X <= _PlayerX)
                {
                    _UpdateCurrentPosition(enPlayerInputDir::eDown, X, _EnemyY, _vMap);

                    _vMap[X][_EnemyY] = _ChangeEnemyShape(enPlayerInputDir::eDown);
                    _EnemyX = X;
                    return true;
                }
            }
        }
        return false;
    }

    bool _MoveEnemyLeft()
    {
        if (_EnemyY > _PlayerY)
        {
            float Y = (_EnemyY - 1);

            bool IsPathEqualWall1 = (_vMap[_EnemyX][Y] == _WALL);
            bool IsPathEqualWall2 = (_vMap[_EnemyX][Y + 1] == _WALL);
            bool IsPathNotEnemy1 = (_vMap[_EnemyX][Y] == '<');
            bool IsPathNotEnemy2 = (_vMap[_EnemyX][Y] == '>');
            bool IsPathNotEnemy3 = (_vMap[_EnemyX][Y] == '^');
            bool IsPathNotEnemy4 = (_vMap[_EnemyX][Y] == 'v');
            bool IsPathNotEnemy5 = (_vMap[_EnemyX][Y] == 'E');

            if (
                !((IsPathEqualWall1 || IsPathEqualWall2 || (IsPathNotEnemy1 ||
                    IsPathNotEnemy2 || IsPathNotEnemy3 || IsPathNotEnemy4 ||
                    IsPathNotEnemy1))
                    ))
            {
                if (Y >= _PlayerY)
                {
                    _UpdateCurrentPosition(enPlayerInputDir::eLeft, _EnemyX, Y, _vMap);

                    _vMap[_EnemyX][Y] = _ChangeEnemyShape(enPlayerInputDir::eLeft);
                    _EnemyY = Y;
                    return true;
                }
            }
        }
        return false;
    }

    bool _MoveEnemyByRightPath()
    {
        float X = 0.00f;
        float Y = 0.00f;

        // Up
        X = (_EnemyX - 1);
        if (!(_vMap[X][_EnemyY] == _WALL || _vMap[X + 1][_EnemyY] == _WALL))
        {
            _UpdateCurrentPosition(enPlayerInputDir::eUp, X, _EnemyY, _vMap);

            _vMap[X][_EnemyY] = _ChangeEnemyShape(enPlayerInputDir::eUp);
            _EnemyX = X;
            return true;
        }

        // Right
        Y = (_EnemyY + 1);
        if (!(_vMap[_EnemyX][Y] == _WALL || _vMap[_EnemyX][Y - 1] == _WALL))
        {
            _UpdateCurrentPosition(enPlayerInputDir::eRight, _EnemyX, Y, _vMap);

            _vMap[_EnemyX][Y] = _ChangeEnemyShape(enPlayerInputDir::eRight);
            _EnemyY = Y;
            return true;
        }

        //Down
        X = (_EnemyX + 1);
        if (!(_vMap[X][_EnemyY] == _WALL || _vMap[X - 1][_EnemyY] == _WALL))
        {
                _UpdateCurrentPosition(enPlayerInputDir::eDown, X, _EnemyY, _vMap);

                _vMap[X][_EnemyY] = _ChangeEnemyShape(enPlayerInputDir::eDown);
                _EnemyX = X;
                return true;
        }

        // Left
        bool IsPathEqualWall1 = (_vMap[_EnemyX][Y] == _WALL);
        bool IsPathEqualWall2 = (_vMap[_EnemyX][Y + 1] == _WALL);

        Y = (_EnemyY - 1);
        if (!(IsPathEqualWall1 || IsPathEqualWall2))
        {
            _UpdateCurrentPosition(enPlayerInputDir::eLeft, _EnemyX, Y, _vMap);

            _vMap[_EnemyX][Y] = _ChangeEnemyShape(enPlayerInputDir::eLeft);
            _EnemyY = Y;
            return true;
        }
        
    }

    bool _MoveEnemyToFindPath()
    {
        if (_MoveEnemyDown())
        {
            return true;
        }
        else if (_MoveEnemyUp())
        {
            return true;
        }
        else if (_MoveEnemyRight())
        {
            return true;
        }
        else if (_MoveEnemyLeft())
        {
            return true;
        }
        else
        {
            return false;
        }
    }

    bool _MoveEnemyAI()
    {
        return (_MoveEnemyToFindPath());
    }

    void _UpdateCurrentPosition(enPlayerInputDir PlayerDirection, float X, float Y, std::vector<std::vector<char>>& vMap) const
    {
        bool IsCurrentLocationEmptyPath = false;
        switch (PlayerDirection)
        {
        case enPlayerInputDir::eUp:
        {
            IsCurrentLocationEmptyPath = (vMap[X][Y] == EMPTYPATH || vMap[X - 1][Y] == EMPTYPATH || vMap[X + 1][Y] == EMPTYPATH || vMap[X][Y + 1] == EMPTYPATH || vMap[X][Y - 1] == EMPTYPATH);

            if (IsCurrentLocationEmptyPath)
            {
                vMap[X + 1][Y] = EMPTYPATH;
            }
            else
            {
                vMap[X + 1][Y] = _FRUIT;
            }
            break;
        }

        case enPlayerInputDir::eRight:
        {
            IsCurrentLocationEmptyPath = (vMap[X][Y] == EMPTYPATH || vMap[X - 1][Y] == EMPTYPATH || vMap[X][Y - 1] == EMPTYPATH || vMap[X][Y + 1] == EMPTYPATH);

            if (IsCurrentLocationEmptyPath)
            {
                vMap[X][Y - 1] = EMPTYPATH;
            }
            else
            {
                vMap[X][Y - 1] = _FRUIT;
            }
            break;
        }

        case enPlayerInputDir::eDown:
        {
            IsCurrentLocationEmptyPath = (vMap[X + 1][Y] == EMPTYPATH || vMap[X - 1][Y] == EMPTYPATH || vMap[X][Y + 1] == EMPTYPATH || vMap[X - 1][Y] == EMPTYPATH);

            if (IsCurrentLocationEmptyPath)
            {
                vMap[X - 1][Y] = EMPTYPATH;
            }
            else
            {
                vMap[X - 1][Y] = _FRUIT;
            }
            break;
        }

        case enPlayerInputDir::eLeft:
        {
            IsCurrentLocationEmptyPath = (vMap[X][Y] == EMPTYPATH || vMap[X][Y - 1] == EMPTYPATH || vMap[X][Y + 1] == EMPTYPATH || vMap[X - 1][Y] == EMPTYPATH || vMap[X + 1][Y] == EMPTYPATH);

            if (IsCurrentLocationEmptyPath)
            {
                vMap[X][Y + 1] = EMPTYPATH;
            }
            else
            {
                vMap[X][Y + 1] = _FRUIT;
            }
            break;
        }
        }
    }

    static void _UpdateEnemy(clsEnemy& E)
    {
        if (E.IsBulletHitTarget(E.EnemyX, E.EnemyY))
        {
            E._vMap = E.vBMap; // Update map after enemy get down by bullet.
            E._ResetEnemyLocation(E);
            E._SaveFileDateToFile();
            E._SaveVMapDataToFile();
            return;
        }

        E._MoveEnemyAI();
        E._SaveFileDateToFile();
        E._SaveVMapDataToFile();
    }

    bool _IsEnemyHitPlayer() const { return (PlayerX == EnemyX && PlayerY == EnemyY); }

    void _ResetEnemyLocation(clsEnemy& E)
    {
        float X = 5, Y = 7;

        //_GetRandomSpawn(X, Y);

        E._vMap[E.EnemyX][E.EnemyY] = E.EMPTYPATH;
        E._vMap[X][Y] = E.EnemyShape;
        E.EnemyX = X;
        E.EnemyY = Y;
    }
};