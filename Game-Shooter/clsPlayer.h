#pragma once
#include <iostream>
#include <conio.h>
#include <vector>
#include <limits>
#include <cstdlib>
#include <ctime>
#include <Windows.h>
#include "clsShotBullet.h"
#include "clsShield.h"

class clsPlayer : protected clsShotBullet, protected clsShield
{
private:

    const float _ENEMYX_SPWAN = 5;
    const float _ENEMYY_SPWAN = 7;

    const float _PLAYERX_SPWAN = 13;
    const float _PLAYERY_SPWAN = 13;

    char _EnemyShape;

    char _PlayerShape = 'P';
    short _AttemptsLeft = 3;
    float _Speed;
    float _Score;
    float _PlayerX;
    float _PlayerY;
    float _EnemyX;
    float _EnemyY;
    char _Direction;

    bool _CheckVaildMove = false;

    void _GetPlayerDirection()
    {

        switch (Direction)
        {
            case enPlayerInputDir::eUp:
            {

                _PlayerLastDirInput = static_cast<enPlayerInputDir>(Direction);
                _SaveFileDateToFile();
                PlayerX--;
                break;
            }

            case enPlayerInputDir::eDown:
            {

                _PlayerLastDirInput = static_cast<enPlayerInputDir>(Direction);
                _SaveFileDateToFile();
                PlayerX++;
                break;
            }

            case enPlayerInputDir::eRight:
            {

                _PlayerLastDirInput = static_cast<enPlayerInputDir>(Direction);
                _SaveFileDateToFile();
                _PlayerY++;
                break;
            }

            case enPlayerInputDir::eLeft:
            {

                _PlayerLastDirInput = static_cast<enPlayerInputDir>(Direction);
                _SaveFileDateToFile();
                _PlayerY--;
                break;
            }

            case enPlayerInputDir::eExit:
            {
                exit(0);
                break;
            }

            case enPlayerInputDir::eShot:
            {
                ShotABullet(char(_PlayerLastDirInput));
                break;
            }
        }
    }

    char _GetPlayerInput()
    {

        // Leave func if there's no input from the player.
         
        //if (_kbhit()) {
            char Direction = _getch();
            return Direction;
        //}
    }

    void _MovePlayer()
     {
        float PrevDirPX = PlayerX, PrevDirPY = PlayerY;

        clsPlayer::_GetPlayerDirection();

        _UpdatePlayerBehavior(PrevDirPX, PrevDirPY);
     }

    void _UpdatePlayerBehavior(float& PrevDirPX, float& PrevDirPY)
    {
        bool isPlayerPathClear = (this->_vMap[this->PlayerX][this->PlayerY] != this->WALL);

        if (this->IsPlayerShot()) {

            UpdateBullet();
            this->_vMap = this->vBMap;
            _SaveVMapDataToFile();
        }

        if (isPlayerPathClear)
        {

            if (this->_vMap[this->PlayerX][this->PlayerY] != this->EMPTYPATH)
                ++this->_Score;

            this->_vMap[PrevDirPX][PrevDirPY] = this->EMPTYPATH;

            PrevDirPX = this->PlayerX;
            PrevDirPY = this->PlayerY;

            // Shield Protection
            if (IsShieldActive())
            {
                this->_vMap[PrevDirPX][PrevDirPY] = ShieldShape();
                UpdateShield();
            }
            else if (this->_vMap[PrevDirPX][PrevDirPY] == ShieldShape())
            {
                ResetShieldValuesToDefault();
                SetShieldDuration(10);
                StartActive();
                this->_vMap[PrevDirPX][PrevDirPY] = ShieldShape();
            }
            else
            {
                this->_vMap[PrevDirPX][PrevDirPY] = this->PlayerShape;
            }

            this->_CheckVaildMove = true;
        }
    }

    static void _UpdatePlayer(clsPlayer& P)
    {
        bool IsEnemyHitPlayer = P._IsEnemyHitPlayer();
        bool _IsShieldActive = P.IsShieldActive();


        if ((IsEnemyHitPlayer || P.IsPlayerAlive) && !_IsShieldActive)
        {
            // if Shield Protection NOT Active and enemy hit player rest both enemy + player
            P._RetryAttempts();
            P._SaveFileDateToFile();
            P._SaveVMapDataToFile();
            return;
        }
        else if (IsEnemyHitPlayer && _IsShieldActive)
        {
            // if Shield Protection are Active and enemy hit player rest only enemy
            P._ResetEnemyLocation();
            P._SaveFileDateToFile();
            P._SaveVMapDataToFile();
        }

        P.Direction = P._GetPlayerInput();
        P._MovePlayer();
    }
    
    short _DecrementPlayerAttempts(short AttemptsLeft)
    {
        return (--AttemptsLeft);
    }

    bool _IsEnemyHitPlayer() const { return (PlayerX == EnemyX && PlayerY == EnemyY); }

    void _RetryAttempts()
    {
        IsPlayerAlive = true;
        _AttemptsLeft = _DecrementPlayerAttempts(AttemptsLeft);
        _ResetEnemyLocation();
        _ResetPlayerLocation();
    }

    void _ResetEnemyLocation()
    {
        _vMap[EnemyX][EnemyY] = EMPTYPATH;
        _vMap[_ENEMYX_SPWAN][_ENEMYY_SPWAN] = _EnemyShape;
        EnemyX = _ENEMYX_SPWAN;
        EnemyY = _ENEMYY_SPWAN;
        _CheckVaildMove = true;
    }

    void _ResetPlayerLocation()
    {
        _vMap[PlayerX][PlayerY] = EMPTYPATH;
        _vMap[_PLAYERX_SPWAN][_PLAYERY_SPWAN] = PlayerShape;
        PlayerX = _PLAYERX_SPWAN;
        PlayerY = _PLAYERY_SPWAN;
        _CheckVaildMove = true;
    }

    static void _ConvertLineToPlayerObject(clsPlayer& P, std::string Line, std::string Seperator = "#//#")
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

        P._PlayerX = stof(vPlayerEnemy[0]);
        P._PlayerY = stof(vPlayerEnemy[1]);
        P._EnemyX = stof(vPlayerEnemy[2]);
        P._EnemyY = stof(vPlayerEnemy[3]);
        P.IsPlayerAlive = (vPlayerEnemy[4] == "1") ? true : false;
        P._PlayerLastDirInput = static_cast<enPlayerInputDir>(stoi(vPlayerEnemy[5])); // cast player from number dir to enum
        P._Score = stof(vPlayerEnemy[6]);
    }

    static void _LoadFilesDataFromPlayerEnemyFiles(clsPlayer& P)
    {

        std::fstream MyFile;

        MyFile.open("PlayerAndEnemy.txt", std::ios::in);

        if (MyFile.is_open())
        {
            std::string Line;
            std::getline(MyFile, Line);
            _ConvertLineToPlayerObject(P, Line);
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

    static void _LoadMapFromFile(clsPlayer& P)
    {
        P._vMap.clear();
        std::fstream MyFile;

        MyFile.open("vMap.txt", std::ios::in);

        if (MyFile.is_open())
        {
            std::string line;

            while (std::getline(MyFile, line))
            {
                std::vector<char> row(line.begin(), line.end());
                P._vMap.push_back(row);
            }

            MyFile.close();
        }
    }

    std::string GetMapFillReady(const int& row)
    {
        std::string Map;

            Map += _vMap.at(row).at(0 );
            Map += _vMap.at(row).at(1 );
            Map += _vMap.at(row).at(2 );
            Map += _vMap.at(row).at(3 );
            Map += _vMap.at(row).at(4 );
            Map += _vMap.at(row).at(5 );
            Map += _vMap.at(row).at(6 );
            Map += _vMap.at(row).at(7 );
            Map += _vMap.at(row).at(8 );
            Map += _vMap.at(row).at(9 );
            Map += _vMap.at(row).at(10);
            Map += _vMap.at(row).at(11);
            Map += _vMap.at(row).at(12);
            Map += _vMap.at(row).at(13);
            Map += _vMap.at(row).at(14);
            Map += _vMap.at(row).at(15);
            Map += _vMap.at(row).at(16);
            Map += _vMap.at(row).at(17);
            Map += _vMap.at(row).at(18);
            Map += _vMap.at(row).at(19);
            Map += _vMap.at(row).at(20);
            Map += _vMap.at(row).at(21);
            Map += _vMap.at(row).at(22);
            Map += _vMap.at(row).at(23);
            Map += _vMap.at(row).at(24);
            Map += _vMap.at(row).at(25);
            Map += _vMap.at(row).at(26);
            Map += _vMap.at(row).at(27);
            Map += _vMap.at(row).at(28);
            Map += _vMap.at(row).at(29);
            Map += _vMap.at(row).at(30);
            Map += _vMap.at(row).at(31);
            Map += _vMap.at(row).at(32);
            Map += _vMap.at(row).at(33);
            Map += _vMap.at(row).at(34);
            Map += _vMap.at(row).at(35);
            Map += _vMap.at(row).at(36);
            Map += _vMap.at(row).at(37);
            Map += _vMap.at(row).at(38);
            Map += _vMap.at(row).at(39);
            Map += _vMap.at(row).at(40);
            Map += _vMap.at(row).at(41);
            Map += _vMap.at(row).at(42);
            Map += _vMap.at(row).at(43);
            Map += _vMap.at(row).at(44);
            Map += _vMap.at(row).at(45);
            Map += _vMap.at(row).at(46);
            Map += _vMap.at(row).at(47);
            Map += _vMap.at(row).at(48);
            Map += _vMap.at(row).at(49);
            Map += _vMap.at(row).at(50);
            Map += _vMap.at(row).at(51);
            Map += _vMap.at(row).at(52);
            Map += _vMap.at(row).at(53);
            Map += _vMap.at(row).at(54);

            return Map;
    }

    void _SaveVMapDataToFile()
    {
        std::fstream MyFile;

        MyFile.open("vMap.txt", std::ios::out);

        if (MyFile.is_open())
        {
            MyFile << GetMapFillReady(0) << std::endl;
            MyFile << GetMapFillReady(1) << std::endl;
            MyFile << GetMapFillReady(2) << std::endl;
            MyFile << GetMapFillReady(3) << std::endl;
            MyFile << GetMapFillReady(4) << std::endl;
            MyFile << GetMapFillReady(5) << std::endl;
            MyFile << GetMapFillReady(6) << std::endl;
            MyFile << GetMapFillReady(7) << std::endl;
            MyFile << GetMapFillReady(8) << std::endl;
            MyFile << GetMapFillReady(9) << std::endl;
            MyFile << GetMapFillReady(10) << std::endl;
            MyFile << GetMapFillReady(11) << std::endl;
            MyFile << GetMapFillReady(12) << std::endl;
            MyFile << GetMapFillReady(13) << std::endl;
            MyFile << GetMapFillReady(14) << std::endl;
            MyFile << GetMapFillReady(15) << std::endl;
            MyFile << GetMapFillReady(16) << std::endl;
            MyFile << GetMapFillReady(17) << std::endl;
            MyFile << GetMapFillReady(18) << std::endl;
            MyFile << GetMapFillReady(19) << std::endl;
            MyFile << GetMapFillReady(20) << std::endl;
            MyFile << GetMapFillReady(21) << std::endl;
            MyFile << GetMapFillReady(22) << std::endl;
            MyFile << GetMapFillReady(23) << std::endl;
            MyFile << GetMapFillReady(24) << std::endl;
            MyFile << GetMapFillReady(25) << std::endl;
            MyFile << GetMapFillReady(26) << std::endl;
            MyFile << GetMapFillReady(27) << std::endl;
            MyFile << GetMapFillReady(28);

            MyFile.close();
        }
    }

    bool _IsVaildMove() const { return (_CheckVaildMove); }

    void _ResetDefaultValues()
    {
        std::fstream MyFile;

        MyFile.open("PlayerAndEnemy.txt", std::ios::out);

        if (MyFile.is_open())
        {
            
            std::string Line = "13#//#13#//#14#//#24#//#0#//#97#//#0";

            MyFile << Line << std::endl;

            MyFile.close();
        }
    }
        
    void _ResetDefaultMap()
    {
        std::string Map;
        Map += "###################################################### \n";
        Map += "#................#.................#.................# \n";
        Map += "#................#.................#.................# \n";
        Map += "#.S................................#...............S.# \n";
        Map += "#................#.................#.................# \n";
        Map += "#.........#.#...##.................##...#.#..........# \n";
        Map += "#.........#...............................#..........# \n";
        Map += "####......................................#......##### \n";
        Map += "#.........#.....#...................#.....#..........# \n";
        Map += "#...................................#.....#..........# \n";
        Map += "#.........##....##..................##...##..........# \n";
        Map += "#...................#.#........#.#...................# \n";
        Map += "#....................................................# \n";
        Map += "#.........#................S..............#..........# \n";
        Map += "#..#.#..........................................#.#..# \n";
        Map += "#.........#...............................#..........# \n";
        Map += "#.........#.........#......#......#.......#..........# \n";
        Map += "#..........................#.........................# \n";
        Map += "#.........#................#..............#..........# \n";
        Map += "#..........................#.........................# \n";
        Map += "#.........#................#..............#..........# \n";
        Map += "#######....................#.........................# \n";
        Map += "#.........#................#..............#..........# \n";
        Map += "#...................###############..................# \n";
        Map += "#..............#.......................#.............# \n";
        Map += "#.S............#.......................#...........S.# \n";
        Map += "#..............#.......................#.............# \n";
        Map += "#..............#.......................#.............# \n";
        Map += "###################################################### \n";
        // row = 29 - 1 cols = 55 - 1

        //Map += "###################################################\n";
        //Map += "#..S.........................................S....#\n";
        //Map += "#.##.#.#######.############.##.################...#\n";
        //Map += "#.#...............................................#\n";
        //Map += "#.#............#.########.#.#.#################...#\n";
        //Map += "#.................................................#\n";
        //Map += "#.#.###......##.##.######.###########.##########..#\n";
        //Map += "#.................................................#\n";
        //Map += "#............#....#############.################..#\n";
        //Map += "#.................................................#\n";
        //Map += "#.#..#...####.#..#######.#################.######.#\n";
        //Map += "#.................................................#\n";
        //Map += "#.#....#.##.############.###########.#########....#\n";
        //Map += "#.......................S.........................#\n";
        //Map += "#.###.#####.#####################.###############.#\n";
        //Map += "#.................................................#\n";
        //Map += "#....#...########.##########.#############.######.#\n";
        //Map += "#......#..........................................#\n";
        //Map += "#...#......##########.#################.######....#\n";
        //Map += "#......#..........................................#\n";
        //Map += "#...#......#......................................#\n";
        //Map += "#.#......#.#......................................#\n";
        //Map += "#.#..#...#################.#############.#######..#\n";
        //Map += "#......#.#........................................#\n";
        //Map += "#.#.#.##.#.#########.############.##############..#\n";
        //Map += "#.............#...................................#\n";
        //Map += "#.######.###############.##############.#########.#\n";
        //Map += "#..S..........................................S...#\n";
        //Map += "###################################################\n";


        std::fstream MyFile;

        MyFile.open("vMap.txt", std::ios::out);

        if (MyFile.is_open())
        {

            MyFile << Map << std::endl;

            MyFile.close();
        }
    }


protected:

    enum enPlayerInputDir
    {

        eUp = 'w',
        eRight = 'd',
        eDown = 's',
        eLeft = 'a',
        eExit = 'o',
        eShot = 'f',
    };
    enPlayerInputDir _PlayerLastDirInput;

    std::vector<std::vector<char>> _vMap;
    char _WALL;
    char _EMPTYPATH;
    char _FRUIT;

    bool IsPlayerAlive;

    static std::vector <std::string> Split(std::string S, std::string delim)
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

    float _RandomNumber(int From, int To)
    {
        srand((unsigned)time(NULL));

        float RandomNum = rand() % (To - From + 1) + From;
        return RandomNum;
    }


public:

    clsPlayer()
    {

        _PlayerShape = PlayerShape;
        _WALL = '#';
        _EMPTYPATH = ' ';
        _FRUIT = ',';

    }

    void SetPlayerShape(char PlayerShape)
    { 
         _PlayerShape = PlayerShape;
    }

    char GetPlayerShape() const { return _PlayerShape; }

    __declspec(property(get = GetPlayerShape, put = SetPlayerShape)) char PlayerShape;
   
    static float GetScore()
    {
        clsPlayer P;
        _LoadFilesDataFromPlayerEnemyFiles(P);
        return P._Score; // C++ a nonstatic member reference must be relative to a specific object
    }

    __declspec(property(get = GetScore)) float Score;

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

    void SetPlayerX(short PlayerX)
    {
        _PlayerX = PlayerX;
    }

    float GetPlayerX() const
    {
        return _PlayerX;
    }

    __declspec(property(get = GetPlayerX, put = SetPlayerX)) float PlayerX;

    void SetPlayerY(float PlayerY)
    {
        _PlayerY = PlayerY;
    }

    float GetPlayerY() const
    {
        return _PlayerY;
    }

    __declspec(property(get = GetPlayerY, put = SetPlayerY)) float PlayerY;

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

    void SetDirection(char Direction)
    {
        _Direction = Direction;
    }

    char GetDirection() const
    {
        return _Direction;
    }

    __declspec(property(get = GetDirection, put = SetDirection)) char Direction;

    short GetAttemptsLeft() const
    {
        return _AttemptsLeft;
    }

    __declspec(property(get = GetAttemptsLeft)) short AttemptsLeft;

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
        clsPlayer P;
        _LoadFilesDataFromPlayerEnemyFiles(P);
        _LoadMapFromFile(P);
        _UpdatePlayer(P);

        if (P._IsVaildMove())
        {
            P._SaveFileDateToFile();
            P._SaveVMapDataToFile();
        }

    }
     
    static void Generate(const char& PlayerShpae, const float& PlayerX, const float& PlayerY, std::vector<std::vector<char>>& vMap)
    {
        vMap[PlayerX][PlayerY] = PlayerShpae;
    }

    char RandomMoveDirection()
    {
        const char arr[4] = { 'w', 's', 'd', 'a' };

        short direction2 = _RandomNumber(1, 4);
        return arr[direction2 - 1];
    }

    static void RetryAttemptsUpdate()
    {
        clsPlayer P;
        _LoadFilesDataFromPlayerEnemyFiles(P);
        P.IsPlayerAlive = false;
        P._SaveFileDateToFile();
    }

    static bool IsPlayerDead()
    {
        clsPlayer P;
        _LoadFilesDataFromPlayerEnemyFiles(P);
        return (P.IsPlayerAlive);
    }

    bool IsEnemyHitPlayer() const { return _IsEnemyHitPlayer(); }

    static void Reset()
    {
        clsPlayer* P = nullptr;
        P->_ResetDefaultValues();
        P->_ResetDefaultMap();
    }

};