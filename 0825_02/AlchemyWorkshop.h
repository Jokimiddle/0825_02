#pragma once
#include <iostream>
#include <vector>

using namespace std;

class PotionRecipe;
class AlchemyWorkshop {
private:
	vector<PotionRecipe> recipes;
public:
	void addRecipe(const string& name, const vector<string>& ingredients);
	void displayAllRecipes() const;
	PotionRecipe searchRecipeByName(string name) const;
	vector<PotionRecipe> searchRecipeByIngredient(string ingredient);
};