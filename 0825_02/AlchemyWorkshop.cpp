#include <iostream>
#include <vector>
#include "PotionRecipe.h"
#include "AlchemyWorkshop.h"

using namespace std;
class PotionRecipe;

//	vector<PotionRecipe> recipes;

// addRecipe 메서드: 재료 목록(vector)을 매개변수로 받도록 수정
void AlchemyWorkshop::addRecipe(const string& name, const vector<string>& ingredients) {
   this->recipes.push_back(PotionRecipe(name, ingredients));
   cout << ">> 새로운 레시피 '" << name << "'이(가) 추가되었습니다." << endl;
}

// 모든 레시피 출력 메서드
void AlchemyWorkshop::displayAllRecipes() const {
   if (this->recipes.empty()) {
      cout << "아직 등록된 레시피가 없습니다." << endl;
      return;
   }

   cout << "\n--- [ 전체 레시피 목록 ] ---" << endl;
   for (size_t i = 0; i < this->recipes.size(); ++i) {
      cout << "- 물약 이름: " << this->recipes[i].potionName << endl;
      cout << "  > 필요 재료: ";

      // 재료 목록을 순회하며 출력
      for (size_t j = 0; j < recipes[i].ingredients.size(); ++j) {
         cout << this->recipes[i].ingredients[j];
         // 마지막 재료가 아니면 쉼표로 구분
         if (j < this->recipes[i].ingredients.size() - 1) {
            cout << ", ";
         }
      }
      cout << endl;
   }
   cout << "---------------------------\n";
}

PotionRecipe AlchemyWorkshop::searchRecipeByName(string name) const {
   for (size_t i = 0; i < this->recipes.size(); i++)
      if (this->recipes[i].potionName == name)
         return this->recipes[i];
}

vector<PotionRecipe> AlchemyWorkshop::searchRecipeByIngredient(string ingredient) {
   vector<PotionRecipe> output;

   for (size_t i = 0; i < this->recipes.size(); i++)
      for (size_t j = 0; j < this->recipes[i].ingredients.size(); j++)
         if (this->recipes[i].ingredients[j] == ingredient)
            output.push_back(this->recipes[i]);

   return output;
}

