
#include "../include/FoodItem.h"

FoodItem::FoodItem()
{
    foodId = 0;
    foodName = "";
    category = "";
    price = 0;
    description = "";
    image = "";
}

FoodItem::FoodItem(int id, string name, string cat,
                   double p, string desc, string img)
{
    setFoodDetails(id, name, cat, p, desc, img);
}

void FoodItem::setFoodDetails(int id, string name, string cat,
                              double p, string desc, string img)
{
    foodId = id;
    foodName = name;
    category = cat;
    price = p;
    description = desc;
    image = img;
}

int FoodItem::getFoodId() const
{
    return foodId;
}

string FoodItem::getFoodName() const
{
    return foodName;
}

string FoodItem::getCategory() const
{
    return category;
}

double FoodItem::getPrice() const
{
    return price;
}

string FoodItem::getDescription() const
{
    return description;
}

string FoodItem::getImage() const
{
    return image;
}

void FoodItem::displayFoodDetails() const
{
    cout << "\nFood ID: " << foodId;
    cout << "\nName: " << foodName;
    cout << "\nCategory: " << category;
    cout << "\nPrice: Rs. " << price;
    cout << "\nDescription: " << description;
    cout << "\nImage: " << image << endl;
}
