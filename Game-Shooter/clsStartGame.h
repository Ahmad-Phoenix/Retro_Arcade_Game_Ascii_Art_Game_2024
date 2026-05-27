#pragma once
#include <iostream>
#include <iomanip>
#include "clsPrepareGame.h"

class clsStartGame
{
private:

	enum enChooseOptions {
		eNewGame = 1, 
		eLoadGame = 2, 
		eQuit = 3, 
	};

	static short ReadPlayerChoseOption()
	{
		short PlayerOption =  0;
		std::cout << std::setw(15) << std::left << "" << "\nPlease select an option (1-3): ";
		std::cin >> PlayerOption;
		return PlayerOption;
	}

	static void ShowNewGameScreen()
	{
		clsPrepareGame PrepareGame;

		try
		{
			while (true)
			{
				PrepareGame.StarGame();

				system("cls");
				if (PrepareGame.IsGameWon())
				{
					std::cout << std::setw(37) << std::left << "" << "\n\aYou won the game :)\n";

				}
				else
				{
					std::cout << std::setw(37) << std::left << "" << "\n\aYou Lose the game :(\n";
				}

				char Answer = 'n';

				std::cout << "\nDo you want to play again?\n :)\n";
				std::cin >> Answer;

				if (!(toupper(Answer) == 'Y'))
				{
					break;
				}
			}
		}

		catch (const std::out_of_range&)
		{
			std::cout << "\n\nError out of range ex78244894\n\n";
		}
	}

	static void ShowLoadGame()
	{
		// Empty
	}

	static void GameChoosePerform(enChooseOptions ChooseOptions)
	{
		switch (ChooseOptions)
		{
			case clsStartGame::eNewGame:
			{
				system("cls");
				ShowNewGameScreen();
				break;
			}
			case clsStartGame::eLoadGame:
			{

				break;
			}
			case clsStartGame::eQuit:
			{
			
			}
		}
	}

public:

	static void ShowGameMenu()
	{
		system("cls");

		std::cout << std::setw(37) << std::left << "" << "\n============ Game Menu ============\n";
		std::cout << std::setw(37) << std::left << "" << "\n\t1. New Game\n";
		std::cout << std::setw(37) << std::left << "" << "\n\t2. Load Game\n";
		std::cout << std::setw(37) << std::left << "" << "\n\t3. Quit\n";
		GameChoosePerform(static_cast<enChooseOptions>(ReadPlayerChoseOption()));
		
	}

};

