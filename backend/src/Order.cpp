#include "../include/Order.h"
#include <iostream>
using namespace std;

const string Order::ALLOWED_STATUSES[3] = {
    "Pending",
    "Preparing",
    "Completed"
};

bool Order::isAllowedStatus(const string& status)
{
    for (int i = 0; i < 3; i++)
    {
        if (status == ALLOWED_STATUSES[i])
        {
            return true;
        }
    }

    return false;
}

int Order::getAllowedStatuses(string statuses[], int maxCount)
{
    if (maxCount <= 0)
    {
        return 0;
    }

    int count = maxCount < 3 ? maxCount : 3;

    for (int i = 0; i < count; i++)
    {
        statuses[i] = ALLOWED_STATUSES[i];
    }

    return count;
}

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

    // Authoritative business rule: each food quantity must be 1 to 99.
    if (item.getFoodId() <= 0 ||
        item.getFoodName() == "" ||
        item.getQuantity() < 1 ||
        item.getQuantity() > 99 ||
        item.getUnitPrice() <= 0)
    {
        cout << "Invalid order item details! Quantity must be between 1 and 99." << endl;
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
    if (isAllowedStatus(status))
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
