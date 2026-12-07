
#include "../include/MenuManager.h"

MenuManager::MenuManager()
{
    totalFoodItems = 0;
}

bool MenuManager::addFood(const FoodItem& food)
{
    // Validate Food ID
    if (food.getFoodId() <= 0)
    {
        cout << "Invalid Food ID!" << endl;
        return false;
    }

    // Validate food name and category
    if (food.getFoodName() == "" ||
        food.getCategory() == "")
    {
        cout << "Food name and category cannot be empty!" << endl;
        return false;
    }

    // Validate price
    if (food.getPrice() <= 0)
    {
        cout << "Price must be greater than zero!" << endl;
        return false;
    }

    // Check array capacity
    if (totalFoodItems >= 100)
    {
        cout << "Menu is full!" << endl;
        return false;
    }

    // Check duplicate ID
    if (searchFood(food.getFoodId()) != -1)
    {
        cout << "Food ID already exists!" << endl;
        return false;
    }

    foodItems[totalFoodItems] = food;
    totalFoodItems++;

    cout << "Food added successfully!" << endl;
    return true;
}

void MenuManager::displayMenu() const
{
    if (totalFoodItems == 0)
    {
        cout << "\nMenu is empty!" << endl;
        return;
    }

    cout << "\n========== FOOD MENU ==========" << endl;

    for (int i = 0; i < totalFoodItems; i++)
    {
        foodItems[i].displayFoodDetails();
        cout << "----------------------" << endl;
    }
}

int MenuManager::searchFood(int id) const
{
    for (int i = 0; i < totalFoodItems; i++)
    {
        if (foodItems[i].getFoodId() == id)
        {
            return i;
        }
    }

    return -1;
}

bool MenuManager::updateFood(int id, const FoodItem& updatedFood)
{
    int index = searchFood(id);

    if (index == -1)
    {
        cout << "Food not found!" << endl;
        return false;
    }

    if (updatedFood.getFoodId() <= 0 ||
        updatedFood.getFoodName() == "" ||
        updatedFood.getCategory() == "" ||
        updatedFood.getPrice() <= 0)
    {
        cout << "Invalid food details!" << endl;
        return false;
    }

    if (updatedFood.getFoodId() != id &&
        searchFood(updatedFood.getFoodId()) != -1)
    {
        cout << "New Food ID already exists!" << endl;
        return false;
    }

    foodItems[index] = updatedFood;

    cout << "Food updated successfully!" << endl;
    return true;
}

bool MenuManager::deleteFood(int id)
{
    int index = searchFood(id);

    if (index == -1)
    {
        cout << "Food not found!" << endl;
        return false;
    }

    // Shift remaining items one position left
    for (int i = index; i < totalFoodItems - 1; i++)
    {
        foodItems[i] = foodItems[i + 1];
    }

    totalFoodItems--;

    cout << "Food deleted successfully!" << endl;
    return true;
}

int MenuManager::getTotalFoodItems() const
{
    return totalFoodItems;
}

FoodItem MenuManager::getFood(int index) const
{
    if (index < 0 || index >= totalFoodItems)
    {
        return FoodItem();
    }

    return foodItems[index];
}
