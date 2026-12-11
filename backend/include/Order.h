#ifndef ORDER_H
#define ORDER_H

#include "OrderItem.h"
#include <string>
using namespace std;

class Order
{
private:
    int orderId;
    string customerName;
    OrderItem orderItems[20];
    int totalItems;
    string orderStatus;
    static const string ALLOWED_STATUSES[3];

public:
    Order();
    Order(int id, string customer);

    bool addOrderItem(const OrderItem& item);
    double calculateSubtotal() const;
    void displayOrder() const;
    bool updateOrderStatus(string status);
    static bool isAllowedStatus(const string& status);
    static int getAllowedStatuses(string statuses[], int maxCount);

    int getOrderId() const;
    string getCustomerName() const;
    string getOrderStatus() const;
    int getTotalItems() const;
    OrderItem getOrderItem(int index) const;
};

#endif
