#pragma once
#include <iostream>
#include <fstream>
#include <string>
#include "Global.h"
using namespace std;

namespace UserLaib
{
	int NumberOfRecipes = 100;


	void ShowUserScreen();


	void DrawScreen(string ScreenName)
	{
		cout << "\n\t\t\t\t\t________________________________________\n\n";
		cout << "\t\t\t\t\t\t\t" << ScreenName << endl;
		cout << "\n\t\t\t\t\t________________________________________\n\n";
	}


	void BackToUserMenu()
	{
		cout << "\nPress any key to back to User menu.....!";
		system("pause>0");
		ShowUserScreen();
	}


	void LoadFromFileToArrayUser(string FileName, Global::User users[]) {
		ifstream inFile("users.txt");
		if (!inFile) {
			cout << "Note: users.txt not found. Starting with empty users.\n";
			return;
		}

		int userCount = 0;
		while (inFile && userCount < 100) {
			Global::User& u = users[userCount];

			if (!getline(inFile, u.type)) break;
			if (!getline(inFile, u.username)) break;
			if (!getline(inFile, u.password)) break;

			string countStr;
			if (!getline(inFile, countStr)) break;
			u.favoriteCount = stoi(countStr);

			for (int i = 0; i < u.favoriteCount && i < 10; ++i) {
				string favID;
				if (!getline(inFile, favID)) break;
				u.favoriteRecipes[i] = stoi(favID);
			}

			if (!u.username.empty()) {
				userCount++;
			}
		}
		inFile.close();
	}


	void SaveArrayToFile(const string& filename, Global::recipe recipes[]) {
    ofstream file(filename);
    if (file.is_open()) {
        for (int i = 0; i < 100; i++) {
            if (recipes[i].Name.empty()) break;  
            file << recipes[i].ID << "\n";
            file << recipes[i].Name << "\n";
            file << recipes[i].CookingTime << "\n";
            file << recipes[i].DifficultyLevel << "\n";
            for (int j = 0; j < 5; j++) {
                file << recipes[i].Ingredients[j] << "\n";
            }
            file << recipes[i].Instructions << "\n";
        }
        file.close();
    }
    else {
        cout << "Error opening file for saving.\n";
    }
}


	void SaveArrayToFileUser(string FileName, Global::User users[]) {
		fstream MyFile(FileName, ios::out);
		if (MyFile.is_open()) {
			for (int i = 0; i < 100; ++i) {
				if (users[i].username.empty())
					return;
				MyFile << users[i].type << endl;
				MyFile << users[i].username << endl;
				MyFile << users[i].password << endl;
				int favCount = 0;
				while (favCount < 100 && users[i].favoriteRecipes[favCount] != 0) {
					favCount++;
				}

				MyFile << favCount << endl;
				for (int j = 0; j < favCount; ++j) {
					MyFile << users[i].favoriteRecipes[j] << endl;
				}
			}
			MyFile.close();
		}
	}


	void LoadFromFileToArray(string FileName, Global::recipe recipes[]) {
		fstream MyFile;
		MyFile.open(FileName, ios::in);

		if (MyFile.is_open()) {
			NumberOfRecipes = 0;
			while (MyFile.peek() != EOF && NumberOfRecipes < 100) {
				Global::recipe r;
				MyFile >> r.ID;
				MyFile.ignore();
				getline(MyFile, r.Name);
				MyFile >> r.CookingTime;
				MyFile.ignore();
				getline(MyFile, r.DifficultyLevel);
				for (int j = 0; j < 5; ++j) {
					getline(MyFile, r.Ingredients[j]);
				}
				getline(MyFile, r.Instructions);
				recipes[NumberOfRecipes++] = r;
			}
		}
	}


	void SearchByName() {
		Global::recipe recipes[100];
		LoadFromFileToArray("recipes.txt", recipes);
		string name = "";
		cout << "please enter recipe name : ";
		getline(cin >> ws, name);

		for (int i = 0; i < 100; i++) {
			if (recipes[i].Name.empty()) {
				cout << "recipe NOT found -:(\n";
				return;
			}
			if (name == recipes[i].Name) {
				cout << "Recipe Information" << endl;
				cout << "Name :" << " " << recipes[i].Name << endl;
				cout << "ID :" << " " << recipes[i].ID << endl;
				cout << "Cooking Time :" << " " << recipes[i].CookingTime << endl;
				cout << "Difficulty Level :" << " " << recipes[i].DifficultyLevel << endl;
				cout << "Ingredients" << endl;
				for (int j = 0; j < 10; j++) {
					if (recipes[i].Ingredients[j].empty())
						break;
					cout << recipes[i].Ingredients[j];
					if (j < 4)
						cout << " - ";
				}
				cout << endl;
				cout << "Instructions" << endl;
				cout << recipes[i].Instructions << endl;
				break;
			}

		}
	}


	void SearchByID() {
		Global::recipe recipes[100];
		LoadFromFileToArray("recipes.txt", recipes);
		short ID = 0;
		cout << "please enter recipe ID : ";
		cin >> ID;

		for (int i = 0; i < 100; i++) {
			if (recipes[i].Name.empty()) {
				cout << "recipe NOT found -:(\n";
				return;
			}
			if (ID == recipes[i].ID) {
				cout << "Recipe Information" << endl;
				cout << "Name :" << " " << recipes[i].Name << endl;
				cout << "ID :" << " " << recipes[i].ID << endl;
				cout << "Cooking Time :" << " " << recipes[i].CookingTime << endl;
				cout << "Difficulty Level :" << " " << recipes[i].DifficultyLevel << endl;
				cout << "Ingredients" << endl;
				for (int j = 0; j < 10; j++) {
					if (recipes[i].Ingredients[j].empty())
						break;
					cout << recipes[i].Ingredients[j];
					if (j < 4)
						cout << " - ";
				}
				cout << endl;
				cout << "Instructions" << endl;
				cout << recipes[i].Instructions << endl;
				break;
			}

		}
	}


	void SearchByAvailableIngredients() {
		Global::recipe recipes[100];
		LoadFromFileToArray("recipes.txt", recipes);
		string ingredients[2];
		for (int i = 0; i < 2; i++) {
			cout << " Please enter Ingredient " << i + 1 << endl;
			cin >> ingredients[i];
		}
		for (int i = 0; i < 100; i++) {
			if (recipes[i].Name.empty())
				return;
			int counter = 0;
			for (int x = 0; x < 5; x++) {
				for (int a = 0; a < 2; a++) {
					if (ingredients[a] == recipes[i].Ingredients[x]) {
						counter++;
						break;
					}
				}
			}
			if (counter == 2) {
				cout << "Recipe Information" << endl;
				cout << "Name :" << " " << recipes[i].Name << endl;
				cout << "ID :" << " " << recipes[i].ID << endl;
				cout << "Cooking Time :" << " " << recipes[i].CookingTime << endl;
				cout << "Difficulty Level :" << " " << recipes[i].DifficultyLevel << endl;
				cout << "Ingredients" << endl;
				for (int j = 0; j < 5; j++) {
					cout << recipes[i].Ingredients[j];
					if (j < 4)
						cout << " - ";
				}
				cout << endl;
				cout << "Instructions" << endl;
				cout << recipes[i].Instructions << endl;
				break;
			}
		}
	}


	void SearchByUnavailableIngredients() {
		Global::recipe recipes[100];
		LoadFromFileToArray("recipes.txt", recipes);
		string ingredients;
		cout << "Please enter Ingredient" << endl;
		cin >> ingredients;
		for (int i = 0; i < 100; i++) {
			if (recipes[i].Name.empty())
				return;
			bool found = false;
			for (int x = 0; x < 5; x++) {
				if (ingredients == recipes[i].Ingredients[x]) {
					found = true;
					break;
				}
			}
			if (!found) {
				cout << "Recipe Information" << endl;
				cout << "Name :" << " " << recipes[i].Name << endl;
				cout << "ID :" << " " << recipes[i].ID << endl;
				cout << "Cooking Time :" << " " << recipes[i].CookingTime << endl;
				cout << "Difficulty Level :" << " " << recipes[i].DifficultyLevel << endl;
				cout << "Ingredients" << endl;
				for (int j = 0; j < 5; j++) {
					cout << recipes[i].Ingredients[j];
					if (j < 4)
						cout << " - ";
				}
				cout << endl;
				cout << "Instructions" << endl;
				cout << recipes[i].Instructions << endl;
				break;
			}
		}
	}


	void SearchByDifficultyLevel() {
		Global::recipe recipes[100];
		LoadFromFileToArray("recipes.txt", recipes);
		string DifficultyLevel;
		cout << "Please enter DifficultyLevel" << endl;
		cin >> DifficultyLevel;
		for (int i = 0; i < 100; i++) {
			if (recipes[i].Name.empty())
				return;
			if (DifficultyLevel == recipes[i].DifficultyLevel) {
				cout << "Recipe Information" << endl;
				cout << "Name :" << " " << recipes[i].Name << endl;
				cout << "ID :" << " " << recipes[i].ID << endl;
				cout << "Cooking Time :" << " " << recipes[i].CookingTime << endl;
				cout << "Difficulty Level :" << " " << recipes[i].DifficultyLevel << endl;
				cout << "Ingredients" << endl;
				for (int j = 0; j < 5; j++) {
					cout << recipes[i].Ingredients[j];
					if (j < 4)
						cout << " - ";
				}
				cout << endl;
				cout << "Instructions" << endl;
				cout << recipes[i].Instructions << endl;
				break;
			}
		}
	}


	void AddFavouriteRecipesByID() {
		Global::recipe recipes[100];
		LoadFromFileToArray("recipes.txt", recipes);

		Global::User users[100];
		LoadFromFileToArrayUser("users.txt", users);

		string name;
		int id;

		cout << "Enter your user name: ";
		cin >> name;

		bool userFound = false;

		for (int x = 0; x < 100; x++) {
			if (users[x].username.empty()) break;

			if (name == users[x].username) {
				userFound = true;

				cout << "\nEnter the ID of recipe you want to add to favourite: ";
				cin >> id;

				bool recipeFound = false;

				for (int i = 0; i < 100; i++) {
					if (recipes[i].Name.empty()) break;

					if (recipes[i].ID == id) {
						recipeFound = true;

						for (int a = 0; a < 100; a++) {
							if (users[x].favoriteRecipes[a] == id) {
								cout << "This recipe is already in your favourites.\n";
								return;
							}
						}

						for (int a = 0; a < 100; a++) {
							if (users[x].favoriteRecipes[a] == 0) {
								users[x].favoriteRecipes[a] = id;
								SaveArrayToFileUser("users.txt", users);
								cout << "\nRecipe added to favourites successfully.\n";
								return;
							}
						}

						cout << "Your favourite list is full.\n";
						return;
					}
				}

				if (!recipeFound) {
					cout << "Recipe ID not found.\n";
				}

				return;
			}
		}

		if (!userFound) {
			cout << "Username not found.\n";
		}
	}


	void DisPlayFavouriteRecipes() {
		Global::recipe recipes[100];
		LoadFromFileToArray("recipes.txt", recipes);
		Global::User users[100];
		LoadFromFileToArrayUser("users.txt", users);

		string name;
		cout << "Enter your account name: ";
		cin >> name;

		bool userFound = false;
		bool favoritesFound = false;

		for (int i = 0; i < 100; i++) {
			if (users[i].username.empty()) break;

			if (name == users[i].username) {
				userFound = true;

				for (int a = 0; a < 100; a++) {
					if (users[i].favoriteRecipes[a] == 0) continue;

					favoritesFound = true;

					for (int x = 0; x < 100; x++) {
						if (recipes[x].ID == users[i].favoriteRecipes[a]) {
							cout << "\nRecipe Information\n";
							cout << "\nName: " << recipes[x].Name << endl;
							cout << "ID: " << recipes[x].ID << endl;
							cout << "Cooking Time: " << recipes[x].CookingTime << endl;
							cout << "Difficulty Level: " << recipes[x].DifficultyLevel << endl;
							cout << "Ingredients:\n";
							for (int j = 0; j < 5; j++) {
								if (!recipes[x].Ingredients[j].empty()) {
									cout << recipes[x].Ingredients[j];
									if (j < 4)
										cout << " - ";
								}
							}
							cout << endl;
							cout << "Instructions: " << recipes[x].Instructions << endl;
							cout << "\n-----------------------------------------------------------------\n";
						}
					}
				}

				if (!favoritesFound) {
					cout << "You have no favourite recipes.\n";
				}
				break;
			}
		}
		if (!userFound) {
			cout << "This account name was not found.\n";
		}
	}


	void DeletOneOfFavouriteRecipes() {
		Global::User users[100];
		LoadFromFileToArrayUser("users.txt", users);
		int id;
		string name;
		bool userFound = false;
		bool recipeFound = false;

		cout << "Enter your account name: ";
		cin >> name;

		for (int i = 0; i < 100; i++) {
			if (users[i].username.empty()) break;
			if (name == users[i].username) {
				userFound = true;
				cout << "Enter ID of recipe that you want to delete from favourite recipes: ";
				cin >> id;

				for (int j = 0; j < 100; j++) {
					if (users[i].favoriteRecipes[j] == id) {
						recipeFound = true;
						for (int x = j; x < 99; x++) {
							users[i].favoriteRecipes[x] = users[i].favoriteRecipes[x + 1];
						}
						users[i].favoriteRecipes[99] = 0;
						SaveArrayToFileUser("users.txt", users);
						cout << "Recipe deleted successfully from your favourites.\n";
						break;
					}
				}

				if (!recipeFound) {
					cout << "This recipe ID was not found in your favourites.\n";
				}

				break;
			}
		}

		if (!userFound) {
			cout << "Account name not found.\n";
		}
	}


	void displayRandomRecipe() {
		Global::recipe recipes[100];
		LoadFromFileToArray("recipes.txt", recipes);
		int count = 0;
		for (int i = 0; i < 100; i++)
		{
			if (recipes[i].Name.empty())
				break;
			else { count++; }
		}
		if (count == 0) {
			cout << "No recipes available.\n";
			return;
		}

		srand(time(0));
		int randomindex = rand() % count;

		cout << "=== Random Recipe ===\n";
		cout << "Name: " << recipes[randomindex].Name << "\n";
		cout << "ID: " << recipes[randomindex].ID << "\n";
		cout << "Cooking Time: " << recipes[randomindex].CookingTime << "\n";
		cout << "Difficulty Level: " << recipes[randomindex].DifficultyLevel << "\n";

		cout << "Ingredients:\n";
		for (int i = 0; i < 5; ++i) {
			cout << recipes[randomindex].Ingredients[i] << "- ";
		}

		cout << "\nInstructions:\n" << recipes[randomindex].Instructions << "\n";
		cout << "=======================\n";
	}


	void PerfomChoice(short Choice)
	{
		switch (Choice)
		{
		case 1:
			system("cls");
			//cout << "Search Recipe By name will be here \n\n";
			SearchByName();
			BackToUserMenu();
			break;
		case 2:
			system("cls");
			//cout << "Search Recipe By name will be here \n\n";
			SearchByID();
			BackToUserMenu();
			break;
		case 3:
			system("cls");
			//cout << "Search Recipe By available ingredients will be here \n\n";
			SearchByAvailableIngredients();
			BackToUserMenu();
			break;
		case 4:
			system("cls");
			//cout << "Search Recipe By unavailable ingredients will be here \n\n";
			SearchByUnavailableIngredients();
			BackToUserMenu();
			break;
		case 5:
			system("cls");
			//cout << "Search Recipe By difficulty level will be here \n\n"; 
			SearchByDifficultyLevel();
			BackToUserMenu();
			break;
		case 6:
			system("cls");

			//cout << "Add recipes to favorites will be here \n\n";
			AddFavouriteRecipesByID();
			BackToUserMenu();
			break;
		case 7:
			system("cls");
			//cout << "remove recipes from favorites will be here \n\n";
			DeletOneOfFavouriteRecipes();
			BackToUserMenu();
			break;
		case 8:
			system("cls");
			//cout << "Display a random recipe will be here \n\n";
			displayRandomRecipe();
			BackToUserMenu();
			break;
		case 9:
			system("cls");
			//cout << "Display all favourite recipes will be here \n\n";
			DisPlayFavouriteRecipes();
			BackToUserMenu();
			break;

		default:
			break;
		}
	}


	short UserChoice()
	{
		short choice;

		cout << "\n\t\t\t\t	Please enter any number from [1 to 10] : ";
		cin >> choice;
		while (choice > 10 || choice < 1)
		{
			cout << "\n\t\t\t\tInvalid input, Please enter any number from [1 to 10] : ";
			cin >> choice;
		}
		return choice;
	}


	void ShowUserScreen()
	{
		system("cls");
		DrawScreen("User Screen");
		cout << "\t\t\t\t\t\t=====================\n";
		cout << "\t\t\t\t\t\t      User Menu\n";
		cout << "\t\t\t\t\t\t=====================\n";
		cout << "\t\t\t\t\t\t  [1] Search Recipe By name\n";
		cout << "\t\t\t\t\t\t  [2] Search Recipe By ID\n";
		cout << "\t\t\t\t\t\t  [3] Search Recipe By available ingredients\n";
		cout << "\t\t\t\t\t\t  [4] Search Recipe By unavailable ingredients\n";
		cout << "\t\t\t\t\t\t  [5] Search Recipe By difficulty level\n";
		cout << "\t\t\t\t\t\t  [6] Add Recibe to favorite\n";
		cout << "\t\t\t\t\t\t  [7] Delete Recibe from favorite\n";
		cout << "\t\t\t\t\t\t  [8] Display a random recipe\n";
		cout << "\t\t\t\t\t\t  [9] Display all favourite recipes for an user\n";
		cout << "\t\t\t\t\t\t  [10] Logout\n";
		PerfomChoice(UserChoice());
	}

}

