#include "../include/RestaurantManager.h"
#include <iostream>
using namespace std;

RestaurantManager::RestaurantManager()
{
    totalOrders = 0;
    fileManager.loadMenu(menuManager);
    fileManager.loadOrders(*this);
}

bool RestaurantManager::addFood(const FoodItem& food)
{
    if (menuManager.addFood(food))
    {
        fileManager.saveMenu(menuManager);
        return true;
    }
    return false;
}

void RestaurantManager::displayMenu() const
{
    menuManager.displayMenu();
}

int RestaurantManager::searchFood(int id) const
{
    return menuManager.searchFood(id);
}

int RestaurantManager::getNextFoodId() const
{
    int highestId = 0;

    for (int i = 0; i < menuManager.getTotalFoodItems(); i++)
    {
        FoodItem food = menuManager.getFood(i);

        if (food.getFoodId() > highestId)
        {
            highestId = food.getFoodId();
        }
    }

    return highestId + 1;
}

bool RestaurantManager::updateFood(int id, const FoodItem& updatedFood)
{
    if (menuManager.updateFood(id, updatedFood))
    {
        fileManager.saveMenu(menuManager);
        return true;
    }
    return false;
}

bool RestaurantManager::deleteFood(int id)
{
    if (menuManager.deleteFood(id))
    {
        fileManager.saveMenu(menuManager);
        return true;
    }
    return false;
}

FoodItem RestaurantManager::getFood(int index) const
{
    return menuManager.getFood(index);
}

int RestaurantManager::searchOrder(int orderId) const
{
    for (int i = 0; i < totalOrders; i++)
    {
        if (orders[i].getOrderId() == orderId)
        {
            return i;
        }
    }
    return -1;
}

int RestaurantManager::getNextOrderId() const
{
    int highestId = 1000;

    for (int i = 0; i < totalOrders; i++)
    {
        if (orders[i].getOrderId() > highestId)
        {
            highestId = orders[i].getOrderId();
        }
    }

    return highestId + 1;
}

Order RestaurantManager::getOrder(int index) const
{
    if (index < 0 || index >= totalOrders)
    {
        return Order();
    }

    return orders[index];
}

bool RestaurantManager::placeOrder(const Order& order)
{
    if (totalOrders >= 200)
    {
        cout << "Order storage is full!" << endl;
        return false;
    }

    if (order.getOrderId() <= 0 ||
        order.getCustomerName() == "" ||
        order.getTotalItems() == 0)
    {
        cout << "Invalid or empty order!" << endl;
        return false;
    }

    if (searchOrder(order.getOrderId()) != -1)
    {
        cout << "Duplicate Order ID! Order was not saved." << endl;
        return false;
    }

    orders[totalOrders] = order;
    totalOrders++;
    fileManager.saveOrder(order);
    return true;
}

bool RestaurantManager::addLoadedOrder(const Order& order)
{
    if (totalOrders >= 200 ||
        searchOrder(order.getOrderId()) != -1)
    {
        return false;
    }

    orders[totalOrders] = order;
    totalOrders++;
    return true;
}

void RestaurantManager::displayOrders() const
{
    if (totalOrders == 0)
    {
        cout << "No orders available!" << endl;
        return;
    }

    cout << "\n========== ALL ORDERS ==========" << endl;

    for (int i = 0; i < totalOrders; i++)
    {
        orders[i].displayOrder();
        cout << "----------------------" << endl;
    }
}

bool RestaurantManager::updateOrderStatus(int orderId, string newStatus)
{
    int index = searchOrder(orderId);

    if (index == -1)
    {
        cout << "Order not found!" << endl;
        return false;
    }

    // Use Order's shared status rule instead of maintaining a duplicate list here.
    if (!Order::isAllowedStatus(newStatus))
    {
        cout << "Invalid order status! Please select a status provided by FoodPoint." << endl;
        return false;
    }

    string oldStatus = orders[index].getOrderStatus();

    if (oldStatus == "Completed")
    {
        cout << "This order is already Completed. Bill will not be generated again." << endl;
        return false;
    }

    if (oldStatus == newStatus)
    {
        cout << "Order already has this status!" << endl;
        return false;
    }

    // Persist the new status first. Change memory only if file update succeeds.
    if (!fileManager.updateOrderStatusInFile(orderId, newStatus))
    {
        return false;
    }

    orders[index].updateOrderStatus(newStatus);

    cout << "Order status updated to " << newStatus << "!" << endl;

    if (newStatus == "Completed")
    {
        cout << "\nOrder completed. Generating bill automatically..." << endl;
        generateBill(orders[index]);
    }

    return true;
}

void RestaurantManager::generateBill(const Order& order)
{
    RestaurantBill restaurantBill(order.calculateSubtotal());

    // Polymorphism: base-class reference calls derived implementation.
    Billing& billReference = restaurantBill;

    billReference.calculateBill();
    billReference.displayBill();

    fileManager.saveBill(
        order.getOrderId(),
        billReference.getSubtotal(),
        billReference.getGST(),
        billReference.getDiscount(),
        billReference.getFinalTotal()
    );
}

int RestaurantManager::getTotalOrders() const
{
    return totalOrders;
}

int RestaurantManager::getTotalFoodItems() const
{
    return menuManager.getTotalFoodItems();
}
