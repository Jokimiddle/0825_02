#include <iostream>
#include <vector>
#include <map>
#include "StockManager.h"

using namespace std;

class StockManager;

//	map<string, int>potionStock;
//	const int MAX_STOCK = 3;

void StockManager::initializeStock(string potionName) {
	this->potionStock[potionName] = MAX_STOCK;
}

bool StockManager::dispensePotion(string potionName, StockManager& actor) {
	if (this->getStock(potionName) > 0) {
		actor.potionStock[potionName] = min(actor.getStock(potionName) + 1, actor.MAX_STOCK);
		potionStock[potionName]--;
		cout << ">> 물약을 건네주었습니다." << endl;
		return true;
	}

	cout << ">> 물약을 건네주기에 실패하였습니다." << endl;
	return false;
}

void StockManager::returnPotion(string potionName, StockManager& actor) {
	if (actor.getStock("빈병") > 0) {
		this->potionStock["빈병"] = min(this->potionStock["빈병"] + actor.getStock("빈병"), this->MAX_STOCK);
		actor.potionStock["빈병"] = 0;
	}
	cout << ">> 빈병을 받았습니다." << endl;
}

int StockManager::getStock(string potionName) { 
	if (this->isAvaillable(potionName))
		return this->potionStock[potionName];
	else return 0;
}

void StockManager::addStock(string potionName, int count, bool alarm) {
	this->potionStock[potionName] = min(this->potionStock[potionName] + count, this->MAX_STOCK);
	if(alarm)
		cout << "-- 현재 " << potionName << " 개수: " << this->getStock(potionName) << endl;
}

bool StockManager::isAvaillable(string potionName) {
	if (this->potionStock.find(potionName) == this->potionStock.end())
		return false;
	return true;
}

void StockManager::displayAllStock() {
	cout << "---------------------------" << endl;
	for (auto m : this->potionStock)
		cout << ">> 이름: " << m.first << " 개수: " << m.second << endl;
}