#ifndef FILEMANAGER_H
#define FILEMANAGER_H

#include "MenuManager.h"
#include "Order.h"

class RestaurantManager;

class FileManager
{
public:
    FileManager();

    void saveMenu(const MenuManager& menu);
    void loadMenu(MenuManager& menu);

    void saveOrder(const Order& order);
    void loadOrders(RestaurantManager& manager);

    bool updateOrderStatusInFile(int orderId, string newStatus);

    void saveBill(int orderId, double subtotal,
                  double gst, double discount,
                  double finalTotal);
};

#endif
