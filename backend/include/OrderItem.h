
#ifndef ORDERITEM_H
#define ORDERITEM_H

#include <iostream>
#include <string>
using namespace std;

class OrderItem
{
private:
    int foodId;
    string foodName;
    int quantity;
    double unitPrice;

public:
    OrderItem();
    OrderItem(int id, string name, int qty, double price);

    double calculateItemTotal() const;
    void displayOrderItem() const;

    int getFoodId() const;
    string getFoodName() const;
    int getQuantity() const;
    double getUnitPrice() const;
};

#endif
