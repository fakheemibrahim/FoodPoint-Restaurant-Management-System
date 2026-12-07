#include "../include/Order.h"
#include <iostream>
using namespace std;

Order::Order()
{
    orderId = 0;
    customerName = "";
    totalItems = 0;
    orderStatus = "Pending";
}

Order::Order(int id, string customer)
{
    orderId = id;
    customerName = customer;
    totalItems = 0;
    orderStatus = "Pending";
}

bool Order::addOrderItem(const OrderItem& item)
{
    if (totalItems >= 20)
    {
        cout << "Order item limit reached! Maximum 20 items." << endl;
        return false;
    }

    if (item.getFoodId() <= 0 ||
        item.getFoodName() == "" ||
        item.getQuantity() <= 0 ||
        item.getUnitPrice() <= 0)
    {
        cout << "Invalid order item details!" << endl;
        return false;
    }

    orderItems[totalItems] = item;
    totalItems++;
    return true;
}

double Order::calculateSubtotal() const
{
    double subtotal = 0;

    for (int i = 0; i < totalItems; i++)
    {
        subtotal += orderItems[i].calculateItemTotal();
    }

    return subtotal;
}

void Order::displayOrder() const
{
    cout << "\nOrder ID: " << orderId;
    cout << "\nCustomer: " << customerName;
    cout << "\nStatus: " << orderStatus << endl;

    for (int i = 0; i < totalItems; i++)
    {
        orderItems[i].displayOrderItem();
    }

    cout << "\nSubtotal: Rs. " << calculateSubtotal() << endl;
}

bool Order::updateOrderStatus(string status)
{
    if (status == "Pending" ||
        status == "Preparing" ||
        status == "Completed")
    {
        orderStatus = status;
        return true;
    }

    cout << "Invalid order status!" << endl;
    return false;
}

int Order::getOrderId() const
{
    return orderId;
}

string Order::getCustomerName() const
{
    return customerName;
}

string Order::getOrderStatus() const
{
    return orderStatus;
}

int Order::getTotalItems() const
{
    return totalItems;
}

OrderItem Order::getOrderItem(int index) const
{
    if (index < 0 || index >= totalItems)
    {
        return OrderItem();
    }

    return orderItems[index];
}
