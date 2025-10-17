#pragma once
#include <iostream>
#include <fstream>
#include <string>
#include "AdminLaib.h"
#include "UserLaib.h"
#include "Global.h"

using namespace std;


namespace LoginLaib
{
	const int MAX_USERS = 100;
	const int MAX_FAVORITES = 10;
	const int MAX_RECIPES = 100;



	Global::User users[MAX_USERS];

	
	int userCount = 0;
	int recipeCount = 0;

	void ShowLoginScreen();


	void DrawScreen(string ScreenName)
	{
		cout << "\n\t\t\t\t________________________________________\n\n";
		cout << "\t\t\t\t\t\t" << ScreenName << endl;
		cout << "\n\t\t\t\t________________________________________\n\n";	
	}


	void BackToLoginMenu()
	{
		cout << "\nPress any key to back to Login menu.....!";
		system("pause>0");
		ShowLoginScreen();
	}


	void LoadUsersFromFile() {
		ifstream inFile("users.txt");
		if (!inFile) {
			cout << "Note: users.txt not found. Starting with empty users.\n";
			return;
		}

		userCount = 0;
		while (inFile && userCount < MAX_USERS) {
			Global::User& u = users[userCount];
		
			if (!getline(inFile, u.type)) break;
			if (!getline(inFile, u.username)) break;
			if (!getline(inFile, u.password)) break;

			string countStr;
			if (!getline(inFile, countStr)) break;
			u.favoriteCount = stoi(countStr);

			for (int i = 0; i < u.favoriteCount && i < MAX_FAVORITES; ++i) {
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


	void saveUsers() {
		ofstream outFile("users.txt", ios::out);
		for (int i = 0; i < userCount; ++i) {
			Global::User& u = users[i];
			outFile << u.type << '\n' << u.username << '\n' << u.password << '\n';
			outFile << u.favoriteCount << '\n';
			for (int j = 0; j < u.favoriteCount; ++j) {
				outFile << u.favoriteRecipes[j] << '\n';
			}
		}
		outFile.close();
	}


	void initAdminIfNone() {
		bool found = false;
		for (int i = 0; i < userCount; ++i) {
			if (users[i].type == "admin") {
				found = true;
				break;
			}
		}
		if (!found && userCount < MAX_USERS) {
			users[userCount++] = { "admin", "admin", "123" };
			saveUsers();
		}
	}


	bool usernameExists(string name) {
		for (int i = 0; i < userCount; ++i) {
			if (users[i].username == name) return true;
		}
		return false;
	}


	void RegisterUser() {
		LoadUsersFromFile();
		if (userCount >= MAX_USERS) {
			cout << "User limit reached!\n";
			return;
		}
		string Name, Password;
		cout << "Enter username: ";
		cin >> Name;
		if (usernameExists(Name)) {
			cout << "Username already taken!\n";
			return;
		}
		cout << "Enter password: ";
		cin >> Password;
		users[userCount++] = { "regular", Name, Password };
		saveUsers();
		cout << "Registration successful!\n";
	}


	string LoginUser() {
		LoadUsersFromFile();
		do
		{

		
			string name, pass;
			cout << "Username: ";
			cin >> name;
			cout << "Password: ";
			cin >> pass;
			for (int i = 0; i < userCount; ++i) {
				if (users[i].username == name && users[i].password == pass) {
					string type = users[i].type;
					return type;
				}
			}
			cout << "user NOT found, please enter another one \n";
		} while (true);
	}


	void Login(string type)
	{
		if (type == "admin")
			AdminLaib::ShowAdminScreen();
		else
			UserLaib::ShowUserScreen();


		  
	}


	void PerfomChoice(short Choice)
	{
		switch (Choice)
		{
		case 1:
			system("cls");
			//cout << "Login will be here....!\n\n";
			Login(LoginUser());
			BackToLoginMenu();
			break;
		case 2:
			system("cls");
			//cout << "Register will be here....!\n\n";
			RegisterUser();
			BackToLoginMenu();
			break;
		default:
			break;
		}
	}


	short LoginChoice()
	{
		short choice;

		cout << "\n\t\t\t	Please enter any number from [1 to 3] : ";
		cin >> choice;
		while (choice > 3 || choice < 1)
		{
			cout << "\nInvalid input, Please enter any number from [1 to 3] : ";
			cin >> choice;
		}
		return choice;
	}


	void ShowLoginScreen()
	{
		system("cls");
		DrawScreen("Login Screen");
		cout << "\t\t\t\t\t=====================\n";
		cout << "\t\t\t\t\t     Login Menu\n";
		cout << "\t\t\t\t\t=====================\n";
		cout << "\t\t\t\t\t  [1] Login\n";
		cout << "\t\t\t\t\t  [2] Register\n";
		cout << "\t\t\t\t\t  [3] Exit\n";
		PerfomChoice(LoginChoice());
	}

}