#pragma once
#include <iostream>
#include "Global.h"
#include "UserLaib.h"
using namespace std;

namespace AdminLaib
{
	void ShowAdminScreen();


	void DrawScreen(string ScreenName)
	{
		cout << "\n\t\t\t\t________________________________________\n\n";
		cout << "\t\t\t\t\t\t" << ScreenName << endl;
		cout << "\n\t\t\t\t________________________________________\n\n";
	}


	void BackToUserMenu()
	{
		cout << "\nPress any key to back to Admin menu.....!";
		system("pause>0");
		ShowAdminScreen();
	}


	void AddRecipe() {
		Global::recipe recipes[100];
		UserLaib::LoadFromFileToArray("recipes.txt", recipes);

		bool added = false;
		for (int i = 0; i < 100; i++) {
			if (recipes[i].Name.empty()) {

				cin.ignore();

				cout << "Enter recipe Name: ";
				getline(cin, recipes[i].Name);

				int newID;
				bool idExists;

				do {
					idExists = false;

					cout << "Enter recipe ID: ";
					cin >> newID;

					for (int j = 0; j < 100; j++) {
						if (!recipes[j].Name.empty() && recipes[j].ID == newID) {
							cout << "This ID already exists. Please enter a different ID.\n";
							idExists = true;
							break;
						}
					}
				} while (idExists);

				recipes[i].ID = newID;

				cout << "Enter recipe Cooking Time: ";
				cin >> recipes[i].CookingTime;

				cout << "Enter recipe Difficulty Level: ";
				cin >> recipes[i].DifficultyLevel;

				cin.ignore();

				cout << "Enter 5 Ingredients:\n";
				for (int j = 0; j < 5; j++) {
					getline(cin, recipes[i].Ingredients[j]);
				}

				cout << "Enter recipe Instructions: ";
				getline(cin, recipes[i].Instructions);
				added = true;
				break;
			}
		}

		if (added) {
			UserLaib::SaveArrayToFile("recipes.txt", recipes);
			cout << "Recipe added successfully.\n";
		}
		else {
			cout << "Recipe list is full. Cannot add more recipes.\n";
		}
	}


	void editRecipe() {
		Global::recipe recipes[100];
		UserLaib::LoadFromFileToArray("recipes.txt", recipes);

		int id;
		cout << "Enter ID of recipe you want to edit: ";
		cin >> id;

		cin.ignore();

		bool found = false;
		for (int i = 0; i < 100; i++) {
			if (recipes[i].ID == id) {
				found = true;

				cout << "Enter new Name: ";
				getline(cin, recipes[i].Name);

				cout << "Enter new Cooking Time: ";
				cin >> recipes[i].CookingTime;

				cout << "Enter new Difficulty Level: ";
				cin >> recipes[i].DifficultyLevel;

				cin.ignore(); 

				cout << "Enter new Ingredients (5 items):\n";
				for (int j = 0; j < 5; j++) {
					getline(cin, recipes[i].Ingredients[j]);
				}

				cout << "Enter new Instructions: ";
				getline(cin, recipes[i].Instructions);

				break; 
			}
		}

		if (found) {
			UserLaib::SaveArrayToFile("recipes.txt", recipes);
			cout << "Recipe updated successfully.\n";
		}
		else {
			cout << "Recipe with ID " << id << " not found.\n";
		}
	}


	void deleteRecipe() {
		Global::recipe recipes[100];
		UserLaib::LoadFromFileToArray("recipes.txt", recipes);
		short id;
		cout << "Enter ID of recipe that you want delete it" << endl;
		cin >> id;
		bool found = false;
		for (int i = 0; i < 100; i++) {
			if (recipes[i].ID == id) {
				found = true;
				for (int j = i; j < 100 - 1; j++) {
					recipes[j] = recipes[j + 1];  
				}
				
				recipes[100 - 1] = Global::recipe(); 
				break; 
			}
		}

		if (found) {
			UserLaib::SaveArrayToFile("recipes.txt", recipes);
			cout << "\nrecipe deleted successfully :-)\n";
		}
		else
			cout << "Recipe not found.\n";
	}


	void DisplayAllRecipes() {
		Global::recipe recipes[100];
		UserLaib::LoadFromFileToArray("recipes.txt", recipes);
		for (int i = 0; i < 100; i++) {
			if (recipes[i].Name.empty())
				return;

			cout << "Recipe Information Number " << i + 1 << endl;
			cout << "Name :" << " " << recipes[i].Name << endl;
			cout << "ID :" << " " << recipes[i].ID << endl;
			cout << "Cooking Time :" << " " << recipes[i].CookingTime << endl;
			cout << "difficulty Level :" << " " << recipes[i].DifficultyLevel << endl;
			cout << "Ingredients" << endl;
			for (int j = 0; j < 5; j++) {
				cout << recipes[i].Ingredients[j];
				if (j < 4)
					cout << " - ";
			}
			cout << endl;
			cout << "Instructions" << endl;
			cout << recipes[i].Instructions << endl;
			cout << "\n\n-----------------------------------------------------------------\n\n" << endl;
		}
	}


	void PerfomChoice(short Choice)
	{
		switch (Choice)
		{
		case 1:
			system("cls");
			//cout << "Add Recipe will be here \n\n";
			AddRecipe();
			BackToUserMenu();
			break;
		case 2:
			system("cls");
			//cout << "Edit Recipe will be here \n\n";
			editRecipe();
			BackToUserMenu();
			break;
		case 3:
			system("cls");
			//cout << "Delete Recipe will be here \n\n";
			deleteRecipe();
			BackToUserMenu();
			break;
		case 4:
			system("cls");
			//cout << "Display Recipes will be here \n\n";
			DisplayAllRecipes();
			BackToUserMenu();
			break;
		default:
			break;
		}
	}


	short AdminChoice()
	{
		short choice;

		cout << "\n\t\t\t	Please enter any number from [1 to 5] : ";
		cin >> choice;
		while (choice > 5 || choice < 1)
		{
			cout << "\nInvalid input, Please enter any number from [1 to 5] : ";
			cin >> choice;
		}
		return choice;
	}


	void ShowAdminScreen()
	{
		system("cls");
		DrawScreen("Admin Screen");
		cout << "\t\t\t\t\t=====================\n";
		cout << "\t\t\t\t\t      Admin Menu\n";
		cout << "\t\t\t\t\t=====================\n";
		cout << "\t\t\t\t\t  [1] Add Recipe\n";
		cout << "\t\t\t\t\t  [2] Edit Recipe\n";
		cout << "\t\t\t\t\t  [3] Delete Recipe\n";
		cout << "\t\t\t\t\t  [4] Display Recipes\n";
		cout << "\t\t\t\t\t  [5] Logout\n";
		PerfomChoice(AdminChoice());
	}

}