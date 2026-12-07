#include "../include/FileManager.h"
#include "../include/RestaurantManager.h"

#include <fstream>
#include <sstream>
#include <iostream>

using namespace std;

FileManager::FileManager()
{
}

// Save complete menu
void FileManager::saveMenu(const MenuManager& menu)
{
    ofstream file("data/Menu.txt");

    if (!file.is_open())
    {
        cout << "Unable to open Menu.txt for saving!" << endl;
        return;
    }

    for (int i = 0; i < menu.getTotalFoodItems(); i++)
    {
        FoodItem food = menu.getFood(i);

        file << food.getFoodId() << "|"
             << food.getFoodName() << "|"
             << food.getCategory() << "|"
             << food.getPrice() << "|"
             << food.getDescription() << "|"
             << food.getImage() << endl;
    }

    file.close();

    cout << "Menu saved successfully!" << endl;
}

// Load menu from file
void FileManager::loadMenu(MenuManager& menu)
{
    ifstream file("data/Menu.txt");

    if (!file.is_open())
    {
        // File may not exist on the first run.
        return;
    }

    string line;

    while (getline(file, line))
    {
        if (!line.empty() && line.back() == '\r')
        {
            line.pop_back();
        }

        stringstream ss(line);

        string idText;
        string name;
        string category;
        string priceText;
        string description;
        string image;

        if (!getline(ss, idText, '|') ||
            !getline(ss, name, '|') ||
            !getline(ss, category, '|') ||
            !getline(ss, priceText, '|') ||
            !getline(ss, description, '|') ||
            !getline(ss, image))
        {
            continue;
        }

        try
        {
            int id = stoi(idText);
            double price = stod(priceText);

            FoodItem food(
                id, name, category,
                price, description, image
            );

            menu.addFood(food);
        }
        catch (...)
        {
            cout << "Invalid menu record skipped!" << endl;
        }
    }

    file.close();
}

// Save order by appending it
void FileManager::saveOrder(const Order& order)
{
    ofstream file("data/Orders.txt", ios::app);

    if (!file.is_open())
    {
        cout << "Unable to open Orders.txt!" << endl;
        return;
    }

    file << "ORDER" << endl;

    file << order.getOrderId() << "|"
         << order.getCustomerName() << "|"
         << order.getOrderStatus() << "|"
         << order.getTotalItems() << endl;

    for (int i = 0; i < order.getTotalItems(); i++)
    {
        OrderItem item = order.getOrderItem(i);

        file << "ITEM|"
             << item.getFoodId() << "|"
             << item.getFoodName() << "|"
             << item.getQuantity() << "|"
             << item.getUnitPrice() << endl;
    }

    file << "END" << endl;

    file.close();

    cout << "Order saved successfully!" << endl;
}

// Load saved orders
void FileManager::loadOrders(RestaurantManager& manager)
{
    ifstream file("data/Orders.txt");

    if (!file.is_open())
    {
        return;
    }

    string line;

    while (getline(file, line))
    {
        if (!line.empty() && line.back() == '\r')
        {
            line.pop_back();
        }

        if (line != "ORDER")
        {
            continue;
        }

        if (!getline(file, line))
        {
            break;
        }

        if (!line.empty() && line.back() == '\r')
        {
            line.pop_back();
        }

        stringstream ss(line);

        string idText;
        string customerName;
        string status;
        string countText;

        if (!getline(ss, idText, '|') ||
            !getline(ss, customerName, '|') ||
            !getline(ss, status, '|') ||
            !getline(ss, countText))
        {
            continue;
        }

        try
        {
            int id = stoi(idText);
            int itemCount = stoi(countText);

            if (itemCount < 1 || itemCount > 20)
            {
                cout << "Invalid order skipped!" << endl;
                continue;
            }

            Order order(id, customerName);

            for (int i = 0; i < itemCount; i++)
            {
                if (!getline(file, line))
                {
                    break;
                }

                if (!line.empty() && line.back() == '\r')
                {
                    line.pop_back();
                }

                stringstream itemStream(line);

                string recordType;
                string foodIdText;
                string foodName;
                string quantityText;
                string priceText;

                if (!getline(itemStream, recordType, '|') ||
                    !getline(itemStream, foodIdText, '|') ||
                    !getline(itemStream, foodName, '|') ||
                    !getline(itemStream, quantityText, '|') ||
                    !getline(itemStream, priceText))
                {
                    continue;
                }

                if (recordType != "ITEM")
                {
                    continue;
                }

                int foodId = stoi(foodIdText);
                int quantity = stoi(quantityText);
                double price = stod(priceText);

                OrderItem item(
                    foodId, foodName, quantity, price
                );

                order.addOrderItem(item);
            }

            // Read END marker
            if (getline(file, line))
            {
                if (!line.empty() && line.back() == '\r')
                {
                    line.pop_back();
                }
            }

            if (line == "END")
            {
                order.updateOrderStatus(status);
                manager.addLoadedOrder(order);
            }
        }
        catch (...)
        {
            cout << "Invalid order record skipped!" << endl;
        }
    }

    file.close();
}


// Update an existing order status without appending a duplicate order.
bool FileManager::updateOrderStatusInFile(int orderId, string newStatus)
{
    ifstream input("data/Orders.txt");

    if (!input.is_open())
    {
        cout << "Unable to open Orders.txt for updating!" << endl;
        return false;
    }

    // 5000 lines are enough for 200 orders with at most 20 items each.
    string lines[5000];
    int totalLines = 0;
    bool orderFound = false;
    bool nextLineIsOrderHeader = false;

    while (true)
    {
        if (totalLines >= 5000)
        {
            cout << "Orders file has exceeded the supported size!" << endl;
            input.close();
            return false;
        }

        if (!getline(input, lines[totalLines]))
        {
            break;
        }

        if (!lines[totalLines].empty() &&
            lines[totalLines].back() == '\r')
        {
            lines[totalLines].pop_back();
        }

        if (nextLineIsOrderHeader)
        {
            stringstream ss(lines[totalLines]);
            string idText, customerName, oldStatus, countText;

            if (getline(ss, idText, '|') &&
                getline(ss, customerName, '|') &&
                getline(ss, oldStatus, '|') &&
                getline(ss, countText))
            {
                try
                {
                    if (stoi(idText) == orderId)
                    {
                        lines[totalLines] =
                            idText + "|" + customerName + "|" +
                            newStatus + "|" + countText;
                        orderFound = true;
                    }
                }
                catch (...)
                {
                    // Leave malformed records unchanged.
                }
            }

            nextLineIsOrderHeader = false;
        }

        if (lines[totalLines] == "ORDER")
        {
            nextLineIsOrderHeader = true;
        }

        totalLines++;
    }

    input.close();

    if (!orderFound)
    {
        cout << "Order record not found in Orders.txt!" << endl;
        return false;
    }

    ofstream output("data/Orders.txt");

    if (!output.is_open())
    {
        cout << "Unable to rewrite Orders.txt!" << endl;
        return false;
    }

    for (int i = 0; i < totalLines; i++)
    {
        output << lines[i] << endl;
    }

    output.close();
    return true;
}

// Save bill by appending it
void FileManager::saveBill(
    int orderId,
    double subtotal,
    double gst,
    double discount,
    double finalTotal)
{
    ofstream file("data/Bills.txt", ios::app);

    if (!file.is_open())
    {
        cout << "Unable to open Bills.txt!" << endl;
        return;
    }

    file << orderId << "|"
         << subtotal << "|"
         << gst << "|"
         << discount << "|"
         << finalTotal << endl;

    file.close();

    cout << "Bill saved successfully!" << endl;
}
