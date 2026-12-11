#ifndef RESTAURANTMANAGER_H
#define RESTAURANTMANAGER_H

#include "MenuManager.h"
#include "Order.h"
#include "RestaurantBill.h"
#include "FileManager.h"

class RestaurantManager
{
private:
    MenuManager menuManager;
    Order orders[200];
    int totalOrders;
    FileManager fileManager;

public:
    RestaurantManager();

    // Menu Management
    bool addFood(const FoodItem& food);
    void displayMenu() const;
    int searchFood(int id) const;
    int getNextFoodId() const;
    bool updateFood(int id, const FoodItem& updatedFood);
    bool deleteFood(int id);
    FoodItem getFood(int index) const;

    // Order Management
    bool placeOrder(const Order& order);
    void displayOrders() const;
    bool addLoadedOrder(const Order& order);
    int searchOrder(int orderId) const;
    int getNextOrderId() const;
    Order getOrder(int index) const;
    bool updateOrderStatus(int orderId, string newStatus);

    // Billing
    void generateBill(const Order& order);

    // Dashboard information
    int getTotalOrders() const;
    int getTotalFoodItems() const;
};

#endif
