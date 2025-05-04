#pragma once
using namespace std;
namespace Global
{
	struct User {
		string type;
		string username;
		string password;
		int favoriteRecipes[100]{0};
		int favoriteCount = 0;
	};

	struct recipe {
		short ID;
		string Name;
		string Ingredients[100];
		string Instructions;
		string CookingTime;
		string DifficultyLevel;
	};

}
