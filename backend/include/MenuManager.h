
#ifndef MENUMANAGER_H
#define MENUMANAGER_H

#include "FoodItem.h"

class MenuManager
{
private:
    FoodItem foodItems[100];
    int totalFoodItems;

public:
    MenuManager();

    bool addFood(const FoodItem& food);
    void displayMenu() const;
    int searchFood(int id) const;
    bool updateFood(int id, const FoodItem& updatedFood);
    bool deleteFood(int id);

    int getTotalFoodItems() const;
    FoodItem getFood(int index) const;
};

#endif
