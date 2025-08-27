#pragma once
#include <iostream>
#include <vector>

using namespace std;

class PotionRecipe {
	friend class AlchemyWorkshop;
	friend class RecipeManager;
	friend class StockManager;
private:
	string potionName;
	vector<string> ingredients;

public:
	PotionRecipe(const string& name, const vector<string>& ingredients)
		: potionName(name), ingredients(ingredients) {}
	string getName() {
		return this->potionName;
	}
};