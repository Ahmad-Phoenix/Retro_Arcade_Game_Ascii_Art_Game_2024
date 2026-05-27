#pragma once
#include <iostream>
#include <fstream>
#include <string>

class clsShotBullet
{
private:
    enum enPlayerInputDir
    {
        eUp = 'w',
        eRight = 'd',
        eDown = 's',
        eLeft = 'a',
        eExit = 'o',
        eShot = 'f',
    };

    std::vector<std::vector<char>> _vMap;

    char _WALL = '#';
    char _EMPTYPATH = ' ';
    char _FRUIT = '.';

    char _BulletShape = '*';
    char _PlayerShape = 'P';
    char _EnemyShape = 'E';

    float _PlayerX;
    float _PlayerY;
    float _EnemyX;
    float _EnemyY;
    float _bulletX;
    float _bulletY;

    bool _IsShot;

    enPlayerInputDir _PlayerDirectionWhenShooting;
    enPlayerInputDir _PlayerLastDirInput;

    std::vector <std::string> Split(std::string S, std::string delim)
    {
        std::vector <std::string> vString;

        short pos = 0;

        std::string sWord; // define a string variable

        // use find() function to get the position of the delimiters
        while ((pos = S.find(delim)) != std::string::npos)
        {
            sWord = S.substr(0, pos); // store the word

            //if (sWord != "") {
            vString.push_back(sWord);
            //}

            // erase() until positon and move to next word.
            S.erase(0, pos + delim.length());
        }

        if (S != "")
        {
            vString.push_back(S);

        }

        return vString;
    }

    void _ConvertLineToBulletFileObject(std::string Line, std::string Seperator = "#//#")
    {
        std::vector <std::string> vCurrency = Split(Line, Seperator);

        _bulletX = stoi(vCurrency[0]);
        _bulletY = stoi(vCurrency[1]);

        _IsShot = (vCurrency[2] == "1") ? true : false;

        _PlayerDirectionWhenShooting = static_cast<enPlayerInputDir>(stoi(vCurrency[3]));
        _PlayerLastDirInput = static_cast<enPlayerInputDir>(stoi(vCurrency[4]));

    }

    std::string _ConvertFileObjectToLine(std::string Seperator = "#//#")
    {

        std::string BulletsInfoLine = "";
        BulletsInfoLine += std::to_string(_bulletX) + Seperator;
        BulletsInfoLine += std::to_string(_bulletY) + Seperator;
        BulletsInfoLine += std::to_string(_IsShot) + Seperator;
        BulletsInfoLine += std::to_string(_PlayerDirectionWhenShooting) + Seperator;
        BulletsInfoLine += std::to_string(_PlayerLastDirInput);

        return BulletsInfoLine;
    }

    void _LoadFilesDataFromFile()
    {
        _vMap.clear();
        std::fstream MyFile;

        MyFile.open("BulletValues.txt", std::ios::in);

        if (MyFile.is_open())
        {
            std::string Line;
            std::getline(MyFile, Line);
            _ConvertLineToBulletFileObject(Line);
            MyFile.close();
        }
    }

    void _SaveFileDateToFile()
    {
        std::fstream MyFile;

        MyFile.open("BulletValues.txt", std::ios::out);

        if (MyFile.is_open())
        {
            std::string Line;

            Line = _ConvertFileObjectToLine();
            MyFile << Line << std::endl;
            
            MyFile.close();
        }
    }

    // Load Enemy & Player Coordinates From Files
    void _ConvertLineToPlayerObject(std::string Line, std::string Seperator = "#//#")
    {
        std::vector <std::string> vPlayerEnemy = Split(Line, Seperator);

        _PlayerX = stof(vPlayerEnemy[0]);
        _PlayerY = stof(vPlayerEnemy[1]);
        _EnemyX = stof(vPlayerEnemy[2]);
        _EnemyY = stof(vPlayerEnemy[3]);

    }

    void _LoadFilesDataFromPlayerEnemyFiles()
    {

        std::fstream MyFile;

        MyFile.open("PlayerAndEnemy.txt", std::ios::in);

        if (MyFile.is_open())
        {
            std::string Line;
            std::getline(MyFile, Line);
            _ConvertLineToPlayerObject(Line);
            MyFile.close();
        }
    }

    // Load Map From File.
    void _LoadMapFromFile()
    {
        std::fstream MyFile;

        MyFile.open("vMap.txt", std::ios::in);

        if (MyFile.is_open())
        {
            std::string line;

            while (std::getline(MyFile, line))
            {
                std::vector<char> row(line.begin(), line.end());
                _vMap.push_back(row);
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


    void _UpdateBulletValuesCoordinates()
    {
        if (_PlayerDirectionWhenShooting == enPlayerInputDir::eUp)
        {
            --_bulletX;
        }
        else if (_PlayerDirectionWhenShooting == enPlayerInputDir::eRight)
        {
            ++_bulletY;
        }
        else if (_PlayerDirectionWhenShooting == enPlayerInputDir::eDown)
        {
            ++_bulletX;
        }
        else if (_PlayerDirectionWhenShooting == enPlayerInputDir::eLeft)
        {
            --_bulletY;
        }
    }

    void _UpdateBulletDir()
    {
        _PlayerDirectionWhenShooting = _PlayerLastDirInput;
    }

    void _GetBulletDirection()
    {
        if (_PlayerDirectionWhenShooting == enPlayerInputDir::eUp)
        {
            _bulletX = (_PlayerX);
            _bulletY = (_PlayerY);
        }
        else if (_PlayerDirectionWhenShooting == enPlayerInputDir::eRight)
        {
            _bulletY = (_PlayerY);
            _bulletX = (_PlayerX);
        }
        else if (_PlayerDirectionWhenShooting == enPlayerInputDir::eDown)
        {
            _bulletX = (_PlayerX);
            _bulletY = (_PlayerY);
        }
        else if (_PlayerDirectionWhenShooting == enPlayerInputDir::eLeft)
        {
            _bulletY = (_PlayerY);
            _bulletX = (_PlayerX);
        }
    }
  
    void _GetBulletReady()
    {
        _LoadFilesDataFromPlayerEnemyFiles();
        char BulletPathClear = _IsBulletPathClear();
        
        if (BulletPathClear != _EnemyShape && BulletPathClear != WALL)
        {
            _IsShot = true;
            _GetBulletDirection();
            _vMap[_bulletX][_bulletY] = _BulletShape;
            _SaveFileDateToFile();
            _SaveVMapDataToFile();
        }
    }

    void _RestBulletValues()
    {
        _vMap[_bulletX][_bulletY] = _EMPTYPATH;
        _IsShot = false;

        if (_GetFrontBulletShape() == _EnemyShape)
        {
            _vMap[_EnemyX][_EnemyY] = _EMPTYPATH;
        }
        _bulletX = 0;
        _bulletY = 0;
        _SaveFileDateToFile();
        //switch (_PlayerDirectionWhenShooting)
        //{
        //    case enPlayerInputDir::eUp:
        //    {
        //        _bulletX = _PlayerX - 1;
        //        _bulletY = _PlayerY;
        //        break;
        //    }
        //    case enPlayerInputDir::eRight:
        //    {
        //        _bulletY = _PlayerY + 1;
        //        _bulletX = _PlayerX;
        //        break;
        //    }
        //    case enPlayerInputDir::eDown:
        //    {
        //        _bulletX = _PlayerX + 1;
        //        _bulletY = _PlayerY;
        //        break;
        //    }
        //    case enPlayerInputDir::eLeft:
        //    {
        //        _bulletY = _PlayerY - 1;
        //        _bulletX = _PlayerX;
        //        break;
        //    }
        //}

    }

    void _ShotABullet()
    {
        //if (!IsPlayerShot())
        //{
        //}
            _UpdateBulletDir();
            _GetBulletReady();
    }

    char _IsBulletPathClear()
    {
        switch (_PlayerDirectionWhenShooting)
        {
        case enPlayerInputDir::eUp:
            return _vMap[_PlayerX - 1][_PlayerY];

        case enPlayerInputDir::eRight:
            return _vMap[_PlayerX][_PlayerY + 1];

        case enPlayerInputDir::eDown:
            return _vMap[_PlayerX + 1][_PlayerY];

        case enPlayerInputDir::eLeft:
            return _vMap[_PlayerX][_PlayerY - 1];
        }
    }

    char _GetFrontBulletShape()
    {
        switch (_PlayerDirectionWhenShooting)
        {
        case enPlayerInputDir::eUp:
            return _vMap[_bulletX - 1][_bulletY];

        case enPlayerInputDir::eRight:
            return _vMap[_bulletX][_bulletY + 1];

        case enPlayerInputDir::eDown:
            return _vMap[_bulletX + 1][_bulletY];

        case enPlayerInputDir::eLeft:
            return _vMap[_bulletX][_bulletY - 1];

        default:
            return '-';
        }
    }

    void _UpdateMapForBulletCollision()
    {

        switch (_PlayerDirectionWhenShooting)
        {
            case enPlayerInputDir::eUp:
            {
                if (_vMap[_bulletX - 1][_bulletY] == _FRUIT)
                {
                    _vMap[_bulletX][_bulletY] = _FRUIT;
                }
                else
                {
                    _vMap[_bulletX][_bulletY] = _EMPTYPATH;
                }
                break;
            }
            case enPlayerInputDir::eRight:
            {
                if (_vMap[_bulletX][_bulletY + 1] == _FRUIT)
                {
                    _vMap[_bulletX][_bulletY] = _FRUIT;
                }
                else
                {
                    _vMap[_bulletX][_bulletY] = _EMPTYPATH;
                }
                break;
            }
            case enPlayerInputDir::eDown:
            {
                if (_vMap[_bulletX + 1][_bulletY] == _FRUIT)
                {
                    _vMap[_bulletX][_bulletY] = _FRUIT;
                }
                else
                {
                    _vMap[_bulletX][_bulletY] = _EMPTYPATH;
                }
                break;
            }
            case enPlayerInputDir::eLeft:
            {
                if (_vMap[_bulletX][_bulletY - 1] == _FRUIT)
                {
                    _vMap[_bulletX][_bulletY] = _FRUIT;
                }
                else
                {
                    _vMap[_bulletX][_bulletY] = _EMPTYPATH;
                }
                break;
            }
        }
    }

    bool _X(const float& EnemyX, const float& EnemyY)
    {

        try
        {
            switch (_PlayerDirectionWhenShooting)
            {
                case enPlayerInputDir::eUp:
                {
                    if (_vMap.at(_bulletX - 1).at(_bulletY) == _vMap.at(EnemyX).at(EnemyY) ||
                        _vMap.at(_bulletX - 2).at(_bulletY) == _vMap.at(EnemyX).at(EnemyY) || 
                        _vMap.at(_bulletX).at(_bulletY) == _vMap.at(EnemyX).at(EnemyY))
                    {
                        return true;
                    }
                    break;
                }
                case enPlayerInputDir::eRight:
                {
                    if (_vMap.at(_bulletX).at(_bulletY + 1) == _vMap.at(EnemyX).at(EnemyY) || 
                        _vMap.at(_bulletX).at(_bulletY + 2) == _vMap.at(EnemyX).at(EnemyY) || 
                        _vMap.at(_bulletX).at(_bulletY) == _vMap.at(EnemyX).at(EnemyY))
                    {
                        return true;
                    }
                    break;
                }
                case enPlayerInputDir::eDown:
                {
                    if (_vMap.at(_bulletX + 1).at(_bulletY) == _vMap.at(EnemyX).at(EnemyY) ||
                        _vMap.at(_bulletX + 2).at(_bulletY) == _vMap.at(EnemyX).at(EnemyY) ||
                        _vMap.at(_bulletX).at(_bulletY) == _vMap.at(EnemyX).at(EnemyY))
                    {
                        return true;
                    }
                    break;
                }
                case enPlayerInputDir::eLeft:
                {
                    if (_vMap.at(_bulletX).at(_bulletY - 1) == _vMap.at(EnemyX).at(EnemyY) ||
                        _vMap.at(_bulletX).at(_bulletY - 2) == _vMap.at(EnemyX).at(EnemyY) ||
                        _vMap.at(_bulletX).at(_bulletY) == _vMap.at(EnemyX).at(EnemyY))
                    {
                        return true;
                    }
                    break;
                }
                default:
                    break;
            }
        }
        catch (const std::out_of_range&)
        {
            return false;

        }
        return false;
    }


public:

    clsShotBullet()
    {
        _WALL = WALL;
        _EMPTYPATH = EMPTYPATH;
        _FRUIT = FRUIT;

        _LoadFilesDataFromPlayerEnemyFiles();
        _LoadFilesDataFromFile();
        _LoadMapFromFile();
    }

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

    void SetMap(std::vector<std::vector<char>>& vMap)
    {
        _vMap = vMap;
    }

    std::vector<std::vector<char>> GetMap()
    {
        return _vMap;
    }

    __declspec(property(get = GetMap, put = SetMap)) std::vector<std::vector<char>> vBMap;

    bool IsBulletHitTarget(const float& EnemyX, const float& EnemyY)
    {
        _LoadFilesDataFromFile();
        _LoadMapFromFile();

        if (IsPlayerShot())
        {
            if (_X(EnemyX, EnemyY))
            {
                _RestBulletValues();
                _SaveVMapDataToFile();

                return true;
            }
            else
            {
                return false;
            }
        }
        else
        {
            return false;
        }

        //if ((_bulletX <= EnemyX && _bulletY <= EnemyY) && IsPlayerShot())
        //{
        //    _RestBulletValues();
        //    _SaveVMapDataToFile();

        //    return true;
        //}
        //else
        //{
        //    return false;
        //}

    }

    float GetBulletX() const
    {
        return _bulletX;
    }

    float GetBulletY() const
    {
        return _bulletY;
    }

    bool IsPlayerShot() const
    {
        return _IsShot;
    }

    void UpdateBullet()
    {
        _LoadFilesDataFromFile();
        _LoadMapFromFile();

        char CurrentMapShape = _GetFrontBulletShape();

        // _EnemyShape bug P must be E
        if (CurrentMapShape != _EnemyShape && CurrentMapShape != WALL)
        {

            _UpdateMapForBulletCollision();

            _UpdateBulletValuesCoordinates();

            _vMap[_bulletX][_bulletY] = _BulletShape;
            _SaveFileDateToFile();

        }
        else if (CurrentMapShape == _EnemyShape || CurrentMapShape == WALL)
        {
            _RestBulletValues();
            _SaveFileDateToFile();
            _SaveVMapDataToFile();

        }
    }

    void ShotABullet(char PlayerDirection)
    {
        _PlayerLastDirInput = static_cast<enPlayerInputDir>(PlayerDirection);
        _ShotABullet();
    }

};
