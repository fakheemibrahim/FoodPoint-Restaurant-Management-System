#include <iostream>
#include <limits>
#include <string>
#include "../include/RestaurantManager.h"

using namespace std;

// Read an integer and safely handle non-numeric input.
int readInteger(string message)
{
    int value;

    while (true)
    {
        cout << message;

        if (cin >> value)
        {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }

        cout << "Invalid input! Please enter a whole number." << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// Accept only 0 or 1 for confirmation prompts.
int readBinaryChoice(string message)
{
    int choice;

    while (true)
    {
        choice = readInteger(message);

        if (choice == 0 || choice == 1)
        {
            return choice;
        }

        cout << "Invalid choice! Enter only 1 or 0." << endl;
    }
}

// Accept only a single Y/y or N/n character.
char readYesNo(string message)
{
    string answer;

    while (true)
    {
        cout << message;
        getline(cin, answer);

        if (answer == "Y" || answer == "y")
        {
            return 'Y';
        }

        if (answer == "N" || answer == "n")
        {
            return 'N';
        }

        cout << "Invalid input! Please enter only Y or N." << endl;
    }
}

// Read a positive price.
double readPrice()
{
    double price;

    while (true)
    {
        cout << "Enter Price: ";

        if (cin >> price)
        {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            if (price > 0)
            {
                return price;
            }

            cout << "Price must be greater than zero!" << endl;
        }
        else
        {
            cout << "Invalid price! Enter a numeric value." << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
}

// Read non-empty text. Pipe is not allowed because it separates file fields.
string readText(string message)
{
    string value;

    while (true)
    {
        cout << message;
        getline(cin, value);

        if (value != "" && value.find('|') == string::npos)
        {
            return value;
        }

        cout << "This field cannot be empty or contain | character!" << endl;
    }
}

// Add food to the menu.
void addFoodMenu(RestaurantManager& restaurant)
{
    cout << "\n===== ADD NEW FOOD =====" << endl;

    int id = readInteger("Enter Food ID: ");
    string name = readText("Enter Food Name: ");
    string category = readText("Enter Category: ");
    double price = readPrice();
    string description = readText("Enter Description: ");
    string image = readText("Enter Image Name: ");

    FoodItem food(id, name, category, price, description, image);
    restaurant.addFood(food);
}

// Search food.
void searchFoodMenu(RestaurantManager& restaurant)
{
    cout << "\n===== SEARCH FOOD =====" << endl;

    int id = readInteger("Enter Food ID: ");
    int index = restaurant.searchFood(id);

    if (index == -1)
    {
        cout << "Food not found!" << endl;
    }
    else
    {
        cout << "\nFood found successfully!" << endl;
        restaurant.getFood(index).displayFoodDetails();
    }
}

// Update food.
void updateFoodMenu(RestaurantManager& restaurant)
{
    cout << "\n===== UPDATE FOOD =====" << endl;

    int id = readInteger("Enter Food ID to update: ");
    int index = restaurant.searchFood(id);

    if (index == -1)
    {
        cout << "Food not found!" << endl;
        return;
    }

    cout << "\nCurrent Food Details:" << endl;
    restaurant.getFood(index).displayFoodDetails();

    cout << "\nEnter Updated Details:" << endl;

    string name = readText("Enter New Food Name: ");
    string category = readText("Enter New Category: ");
    double price = readPrice();
    string description = readText("Enter New Description: ");
    string image = readText("Enter New Image Name: ");

    FoodItem updatedFood(id, name, category, price, description, image);
    restaurant.updateFood(id, updatedFood);
}

// Delete food.
void deleteFoodMenu(RestaurantManager& restaurant)
{
    cout << "\n===== DELETE FOOD =====" << endl;

    int id = readInteger("Enter Food ID to delete: ");
    int index = restaurant.searchFood(id);

    if (index == -1)
    {
        cout << "Food not found!" << endl;
        return;
    }

    cout << "\nFood Details:" << endl;
    restaurant.getFood(index).displayFoodDetails();

    int confirm = readBinaryChoice("\nEnter 1 to confirm deletion or 0 to cancel: ");

    if (confirm == 1)
    {
        restaurant.deleteFood(id);
    }
    else
    {
        cout << "Deletion cancelled!" << endl;
    }
}

// Create a real order using food IDs and prices from the saved menu.
void createOrderMenu(RestaurantManager& restaurant)
{
    cout << "\n========== CREATE NEW ORDER ==========" << endl;

    if (restaurant.getTotalFoodItems() == 0)
    {
        cout << "Menu is empty. Add food before creating an order." << endl;
        return;
    }

    string customerName = readText("Enter Customer Name: ");

    Order newOrder(restaurant.getNextOrderId(), customerName);

    char addMore = 'Y';

    while ((addMore == 'Y' || addMore == 'y') &&
           newOrder.getTotalItems() < 20)
    {
        restaurant.displayMenu();

        int foodId = readInteger("\nEnter Food ID to add: ");
        int foodIndex = restaurant.searchFood(foodId);

        if (foodIndex == -1)
        {
            cout << "Food ID not found! Please select an existing Food ID." << endl;
        }
        else
        {
            FoodItem selectedFood = restaurant.getFood(foodIndex);
            cout << "Selected: " << selectedFood.getFoodName()
                 << " | Price: Rs. " << selectedFood.getPrice() << endl;

            int quantity = readInteger("Enter Quantity: ");

            if (quantity <= 0)
            {
                cout << "Quantity must be greater than zero. Item not added." << endl;
            }
            else
            {
                OrderItem orderItem(
                    selectedFood.getFoodId(),
                    selectedFood.getFoodName(),
                    quantity,
                    selectedFood.getPrice()
                );

                if (newOrder.addOrderItem(orderItem))
                {
                    cout << "Item added to order successfully!" << endl;
                }
            }
        }

        if (newOrder.getTotalItems() >= 20)
        {
            cout << "Maximum 20 items reached." << endl;
            break;
        }

        addMore = readYesNo("\nAdd another item? (Y/N): ");
    }

    if (newOrder.getTotalItems() == 0)
    {
        cout << "Order cancelled because no valid items were added." << endl;
        return;
    }

    cout << "\n========== ORDER SUMMARY ==========" << endl;
    newOrder.displayOrder();

    int confirm = readBinaryChoice("\nEnter 1 to save this order or 0 to cancel: ");

    if (confirm == 1)
    {
        if (restaurant.placeOrder(newOrder))
        {
            cout << "\nOrder placed successfully!" << endl;
            cout << "Generated Order ID: " << newOrder.getOrderId() << endl;
            cout << "Current Status: Pending" << endl;
        }
    }
    else
    {
        cout << "Order cancelled. No record was saved." << endl;
    }
}

// Update order status. Completing an order automatically generates its bill.
void updateOrderStatusMenu(RestaurantManager& restaurant)
{
    cout << "\n========== UPDATE ORDER STATUS ==========" << endl;

    if (restaurant.getTotalOrders() == 0)
    {
        cout << "No orders available!" << endl;
        return;
    }

    restaurant.displayOrders();

    int orderId = readInteger("\nEnter Order ID: ");

    cout << "\nSelect New Status:" << endl;
    cout << "1. Pending" << endl;
    cout << "2. Preparing" << endl;
    cout << "3. Completed" << endl;

    int choice = readInteger("Enter choice: ");
    string status;

    switch (choice)
    {
        case 1:
            status = "Pending";
            break;
        case 2:
            status = "Preparing";
            break;
        case 3:
            status = "Completed";
            break;
        default:
            cout << "Invalid status choice!" << endl;
            return;
    }

    restaurant.updateOrderStatus(orderId, status);
}

// Main application.
int main()
{
    RestaurantManager restaurant;

    cout << "\n========== FOODPOINT RESTAURANT MANAGEMENT ==========" << endl;
    cout << "Saved Food Items: " << restaurant.getTotalFoodItems() << endl;
    cout << "Saved Orders: " << restaurant.getTotalOrders() << endl;

    int choice;

    do
    {
        cout << "\n================ FOODPOINT MAIN MENU ================" << endl;
        cout << "1. Add Food" << endl;
        cout << "2. Display Menu" << endl;
        cout << "3. Search Food" << endl;
        cout << "4. Update Food" << endl;
        cout << "5. Delete Food" << endl;
        cout << "6. Create New Order" << endl;
        cout << "7. Display All Orders" << endl;
        cout << "8. Update Order Status" << endl;
        cout << "9. Total Food Items and Orders" << endl;
        cout << "0. Exit" << endl;
        cout << "=====================================================" << endl;

        choice = readInteger("Enter your choice: ");

        switch (choice)
        {
            case 1:
                addFoodMenu(restaurant);
                break;
            case 2:
                restaurant.displayMenu();
                break;
            case 3:
                searchFoodMenu(restaurant);
                break;
            case 4:
                updateFoodMenu(restaurant);
                break;
            case 5:
                deleteFoodMenu(restaurant);
                break;
            case 6:
                createOrderMenu(restaurant);
                break;
            case 7:
                restaurant.displayOrders();
                break;
            case 8:
                updateOrderStatusMenu(restaurant);
                break;
            case 9:
                cout << "\nTotal Food Items: "
                     << restaurant.getTotalFoodItems() << endl;
                cout << "Total Orders: "
                     << restaurant.getTotalOrders() << endl;
                break;
            case 0:
                cout << "\nFoodPoint Backend Closed!" << endl;
                break;
            default:
                cout << "\nInvalid choice! Select a number from 0 to 9." << endl;
        }

    } while (choice != 0);

    return 0;
}
