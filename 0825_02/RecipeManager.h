#pragma once
#include <iostream>
#include <vector>
#include "PotionRecipe.h"

using namespace std;

class PotionRecipe;
class RecipeManager {
private:
	vector<PotionRecipe> recipes;
public:
	PotionRecipe* addRecipe(const string& name, const vector<string>& ingredients, bool alarm = true);
	PotionRecipe* findRecipeByName(string name);
	vector<PotionRecipe> findRecipesByIngredient(string ingredient);
	vector<PotionRecipe> getAllRecipes() const;
	void displayAllRecipes() const;
};