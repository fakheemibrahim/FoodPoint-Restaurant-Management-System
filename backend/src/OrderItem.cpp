
#include "../include/OrderItem.h"

OrderItem::OrderItem()
{
    foodId = 0;
    foodName = "";
    quantity = 0;
    unitPrice = 0;
}

OrderItem::OrderItem(int id, string name, int qty, double price)
{
    foodId = id;
    foodName = name;
    quantity = qty;
    unitPrice = price;
}

double OrderItem::calculateItemTotal() const
{
    return quantity * unitPrice;
}

void OrderItem::displayOrderItem() const
{
    cout << "\nFood: " << foodName;
    cout << "\nQuantity: " << quantity;
    cout << "\nUnit Price: Rs. " << unitPrice;
    cout << "\nItem Total: Rs. " << calculateItemTotal() << endl;
}

int OrderItem::getFoodId() const
{
    return foodId;
}

string OrderItem::getFoodName() const
{
    return foodName;
}

int OrderItem::getQuantity() const
{
    return quantity;
}

double OrderItem::getUnitPrice() const
{
    return unitPrice;
}
