#pragma once
#include <iostream>
#include <vector>
#include <map>

using namespace std;

class StockManager {
private:
	map<string, int>potionStock;
	const int MAX_STOCK = 3;

public:
	void initializeStock(string potionName);
	bool dispensePotion(string potionName, StockManager& actor);
	void returnPotion(string potionName, StockManager& actor);
	void displayAllStock();
	int getStock(string potionName);
	void addStock(string potionName, int count = 1, bool alarm = true);
	bool isAvaillable(string potionName);
};