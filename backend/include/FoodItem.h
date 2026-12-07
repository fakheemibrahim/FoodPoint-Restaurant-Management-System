
#ifndef FOODITEM_H
#define FOODITEM_H

#include <iostream>
#include <string>
using namespace std;

class FoodItem
{
private:
    int foodId;
    string foodName;
    string category;
    double price;
    string description;
    string image;

public:
    FoodItem();
    FoodItem(int id, string name, string cat, double p,
             string desc, string img);

    void setFoodDetails(int id, string name, string cat,
                        double p, string desc, string img);

    int getFoodId() const;
    string getFoodName() const;
    string getCategory() const;
    double getPrice() const;
    string getDescription() const;
    string getImage() const;

    void displayFoodDetails() const;
};

#endif
