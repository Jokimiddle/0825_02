#include <iostream>
#include <vector>
#include <string>
#include "PotionRecipe.h"
#include "StockManager.h"
#include "RecipeManager.h"

using namespace std;

class PotionRecipe;
class StockManager;
class RecipeManager;

int main() {
   StockManager SM;
   RecipeManager RM;
   StockManager traveler;

   RM.addRecipe("HealthPotion", { "blueflower", "meal", "dragonfly" }, false);
   if (!SM.isAvaillable("HealthPotion")) SM.initializeStock("HealthPotion");
   RM.addRecipe("ManaPotion", { "heart", "elflower", "moonsuger" }, false);
   if (!SM.isAvaillable("ManaPotion")) SM.initializeStock("ManaPotion");
   RM.addRecipe("poison", { "blowfish", "trollfat", "voidsalt" }, false);
   if (!SM.isAvaillable("poison")) SM.initializeStock("poison");

   RM.addRecipe("MudBomb", { "mud", "mud", "mud" }, false);
   if (!SM.isAvaillable("MudBomb")) SM.initializeStock("MudBomb");

   SM.addStock("빈병");
   traveler.addStock("빈병");
   while (true) {
      cout << "===========================" << endl;
      cout << "⚗️ 연금술 공방 관리 시스템" << endl;
      cout << "1. 레시피 추가" << endl;
      cout << "2. 모든 레시피 출력" << endl;
      cout << "3. 연금술 시도" << endl;
      cout << "4. 모험가와 상호작용" << endl;
      cout << "5. 종료" << endl;
      cout << "선택: ";

      int choice;
      cin >> choice;

      if (cin.fail()) {
         cout << "잘못된 입력입니다. 숫자를 입력해주세요." << endl;
         cin.clear();
         cin.ignore(10000, '\n');
         continue;
      }

      if (choice == 1) {
         string name;
         cout << "물약 이름: ";
         cin.ignore(10000, '\n');
         getline(cin, name);

         // 여러 재료를 입력받기 위한 로직
         vector<string> ingredients_input;
         string ingredient;
         cout << "필요한 재료들을 입력하세요. (입력 완료 시 'end' 입력)" << endl;

         while (true) {
            cout << "재료 입력: ";
            getline(cin, ingredient);
            // 사용자가 '끝'을 입력하면 재료 입력 종료
            if (ingredient == "end")
               break;
            ingredients_input.push_back(ingredient);
         }

         // 입력받은 재료가 하나 이상 있을 때만 레시피 추가
         if (!ingredients_input.empty()) {
           RM.addRecipe(name, ingredients_input);
           if (!SM.isAvaillable(name)) SM.initializeStock(name);
         }
         else {
            cout << ">> 재료가 입력되지 않아 레시피 추가를 취소합니다." << endl;
         }

      }
      else if (choice == 2) {
         RM.displayAllRecipes();
      }
      else if (choice == 3) {
         vector<string> ingredients_input;
         string ingredient;
         cin.clear();
         cin.ignore(10000, '\n');
         cout << "넣을 재료들을 입력하세요. (입력 완료 시 'end' 입력)" << endl;
         while (true) {
            cout << "재료 입력: ";
            getline(cin, ingredient);
            // 사용자가 '끝'을 입력하면 재료 입력 종료
            if (ingredient == "end")
               break;
            ingredients_input.push_back(ingredient);
         }

         // 입력받은 재료가 하나 이상 있을 때만 연금술
         if (!ingredients_input.empty()) {
            map<string, int> slots;
            for (size_t i = 0; i < ingredients_input.size(); i++) {
               vector<PotionRecipe> temp = RM.findRecipesByIngredient(ingredients_input[i]);
               for (size_t j = 0; j < temp.size(); j++) {
                  slots[(temp[j].getName())]++;
               }
            }
            for (const auto& pair : slots) {
               // pair.first는 키(예: "Alice"), pair.second는 값(예: 28)
               if (pair.second >= 3) {
                  cout << ">> " << pair.first << "을(를) 제작에 성공하였습니다." << endl;;
                  SM.addStock(pair.first);
               }
            }
         }
         else {
            cout << ">> 재료가 입력되지 않아 연금술을 취소합니다." << endl;
         }
      }
      else if (choice == 4) {
         cin.ignore(10000, '\n');
         while (true) {
            cout << "-------------------------- " << endl;
            cout << "※ 모험가와 상호작용" << endl;
            cout << "1. 재고조사" << endl;
            cout << "2. 물약판매" << endl;
            cout << "3. 공병수급" << endl;
            cout << "4. 뒤로" << endl;
            cout << "선택: ";

            int choice2;
            cin >> choice2;
            if (choice2 == 1)
               SM.displayAllStock();

            else if(choice2 == 2) {
               cout << "판매할 물약의 이름을 입력하세요." << endl;

               string name;
               cout << "물약 이름: ";
               cin.ignore(10000, '\n');
               cin.clear();
               getline(cin, name);
               if (SM.dispensePotion(name, traveler))
                  traveler.addStock("빈병", 1, false);
            }
            else if (choice2 == 3) {
               cout << "모험가가 가지고 있는 공병을 수집합니다." << endl;
               SM.returnPotion("빈병", traveler);
            }
            else if (choice2 == 4) {
               break;
            }
         }
      }
      else if (choice == 5) {
         cout << "공방 문을 닫습니다..." << endl;
         break;
      }
      else {
         cout << "잘못된 선택입니다. 다시 시도하세요." << endl;
      }
   }

   return 0;
}