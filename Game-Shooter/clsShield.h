#pragma once
#include <iostream>
#include <fstream>
#include <string>

class clsShield
{
private:

	bool ShieldActive_;
    short ActivateTimeShield_;
	const char kShieldShape_ = 'S';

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

    static void _ConvertLineToShieldObject(clsShield& S, std::string Line, std::string Seperator = "#//#")
    {
        std::vector <std::string> vShieldInfo = Split(Line, Seperator);

        S.ShieldActive_ = (vShieldInfo[0] == "1") ? true : false;
        S.ActivateTimeShield_ = stoi(vShieldInfo[1]);
    }

    std::string _ConvertShieldObjectToLine(std::string Seperator = "#//#") const
    {

        std::string ShieldInfoLine = "";

        ShieldInfoLine += std::to_string(ShieldActive_) + Seperator;
        ShieldInfoLine += std::to_string(ActivateTimeShield_);

        return ShieldInfoLine;
    }
    
    static void _LoadInfoDataFromShieldFiles(clsShield& S)
    {

        std::fstream MyFile;

        MyFile.open("Shield.txt", std::ios::in);

        if (MyFile.is_open())
        {
            std::string Line;
            std::getline(MyFile, Line);
            _ConvertLineToShieldObject(S, Line);
            MyFile.close();
        }
    }

    void _SaveFileDateShieldToFile()
    {
        std::fstream MyFile;

        MyFile.open("Shield.txt", std::ios::out);

        if (MyFile.is_open())
        {
            std::string Line;

            Line = _ConvertShieldObjectToLine();
            MyFile << Line << std::endl;

            MyFile.close();
        }
    }

    void _ResetShieldValuesToDefault()
    {
        std::fstream MyFile;

        MyFile.open("Shield.txt", std::ios::out);

        if (MyFile.is_open())
        {
            std::string Line;

            Line = "0#//#10";
            MyFile << Line << std::endl;

            MyFile.close();
        }
    }

    void _PrepareShield()
    {
        clsShield S;
        S._LoadInfoDataFromShieldFiles(S);
        S.ShieldActive_ = true;
        S._SaveFileDateShieldToFile();
    }

    void _UpdateShield()
    {
        clsShield S;
        S._LoadInfoDataFromShieldFiles(S);
        S.ShieldActive_ = ((S.ActivateTimeShield_--) == 0) ? false : true;
        S._SaveFileDateShieldToFile();
    }

public:

    static bool IsShieldActive()
    { 
        clsShield S;
        _LoadInfoDataFromShieldFiles(S);
        return (S.ShieldActive_);
    }

    static short ActivateTimeShieldLeft()
    {
        clsShield S;
        _LoadInfoDataFromShieldFiles(S);
        return (S.ActivateTimeShield_);
    }

	void StartActive()
	{
        _PrepareShield();
	}

    void UpdateShield()
    {
        _UpdateShield();
    }

    char ShieldShape() const { return kShieldShape_; }

    void SetShieldDuration(short ActivateTimeShield = 10)
    {
        clsShield S;
        S.ActivateTimeShield_ = ActivateTimeShield;
        S._SaveFileDateShieldToFile();
    }

    void ResetShieldValuesToDefault()
    {
        _ResetShieldValuesToDefault();
    }

};

