
#include "httplib.h"
#include "RestaurantManager.h"

#include <iostream>
#include <string>
#include <sstream>
#include <iomanip>
#include <cmath>
#include <stdexcept>

using namespace std;

// Escape special characters before putting text into JSON
string jsonEscape(const string& value)
{
    string result;

    for (int i = 0; i < (int)value.length(); i++)
    {
        unsigned char ch = value[i];

        switch (ch)
        {
            case '"':
                result += "\\\"";
                break;

            case '\\':
                result += "\\\\";
                break;

            case '\n':
                result += "\\n";
                break;

            case '\r':
                result += "\\r";
                break;

            case '\t':
                result += "\\t";
                break;

            default:
                if (ch < 32)
                {
                    result += ' ';
                }
                else
                {
                    result += ch;
                }
        }
    }

    return result;
}

// Add CORS headers for frontend communication
void addCorsHeaders(httplib::Response& res)
{
    res.set_header("Access-Control-Allow-Origin", "*");
    res.set_header(
        "Access-Control-Allow-Methods",
        "GET, POST, PUT, DELETE, OPTIONS"
    );
    res.set_header(
        "Access-Control-Allow-Headers",
        "Content-Type"
    );
}

// Send a JSON response
void sendJson(
    httplib::Response& res,
    int status,
    const string& json
)
{
    addCorsHeaders(res);
    res.status = status;
    res.set_content(json, "application/json");
}

// Read a string field from a flat JSON object
bool getJsonString(
    const string& json,
    const string& key,
    string& value
)
{
    string searchKey = "\"" + key + "\"";

    size_t keyPosition = json.find(searchKey);

    if (keyPosition == string::npos)
    {
        return false;
    }

    size_t colonPosition =
        json.find(':', keyPosition + searchKey.length());

    if (colonPosition == string::npos)
    {
        return false;
    }

    size_t start = json.find_first_not_of(
        " \t\r\n",
        colonPosition + 1
    );

    if (start == string::npos || json[start] != '"')
    {
        return false;
    }

    value = "";

    for (size_t i = start + 1; i < json.length(); i++)
    {
        char ch = json[i];

        if (ch == '"')
        {
            return true;
        }

        if (ch == '\\')
        {
            i++;

            if (i >= json.length())
            {
                return false;
            }

            char escaped = json[i];

            switch (escaped)
            {
                case '"':
                    value += '"';
                    break;

                case '\\':
                    value += '\\';
                    break;

                case '/':
                    value += '/';
                    break;

                case 'n':
                    value += '\n';
                    break;

                case 'r':
                    value += '\r';
                    break;

                case 't':
                    value += '\t';
                    break;

                default:
                    return false;
            }
        }
        else
        {
            value += ch;
        }
    }

    return false;
}

// Read an integer field from JSON
bool getJsonInteger(
    const string& json,
    const string& key,
    int& value
)
{
    string searchKey = "\"" + key + "\"";

    size_t keyPosition = json.find(searchKey);

    if (keyPosition == string::npos)
    {
        return false;
    }

    size_t colonPosition =
        json.find(':', keyPosition + searchKey.length());

    if (colonPosition == string::npos)
    {
        return false;
    }

    size_t start = json.find_first_not_of(
        " \t\r\n",
        colonPosition + 1
    );

    if (start == string::npos)
    {
        return false;
    }

    size_t end = json.find_first_of(
        ",} \t\r\n",
        start
    );

    string numberText = json.substr(
        start,
        end == string::npos ? string::npos : end - start
    );

    try
    {
        size_t used = 0;
        long long number = stoll(numberText, &used);

        if (used != numberText.length())
        {
            return false;
        }

        if (number < 1 || number > 2147483647)
        {
            return false;
        }

        value = (int)number;
        return true;
    }
    catch (...)
    {
        return false;
    }
}

// Read a decimal number field from JSON
bool getJsonDouble(
    const string& json,
    const string& key,
    double& value
)
{
    string searchKey = "\"" + key + "\"";

    size_t keyPosition = json.find(searchKey);

    if (keyPosition == string::npos)
    {
        return false;
    }

    size_t colonPosition =
        json.find(':', keyPosition + searchKey.length());

    if (colonPosition == string::npos)
    {
        return false;
    }

    size_t start = json.find_first_not_of(
        " \t\r\n",
        colonPosition + 1
    );

    if (start == string::npos)
    {
        return false;
    }

    size_t end = json.find_first_of(
        ",} \t\r\n",
        start
    );

    string numberText = json.substr(
        start,
        end == string::npos ? string::npos : end - start
    );

    try
    {
        size_t used = 0;
        double number = stod(numberText, &used);

        if (used != numberText.length() ||
            !isfinite(number) ||
            number <= 0)
        {
            return false;
        }

        value = number;
        return true;
    }
    catch (...)
    {
        return false;
    }
}

// Convert request JSON into an existing FoodItem object
bool parseFoodItem(
    const string& body,
    FoodItem& food
)
{
    int id;
    double price;

    string name;
    string category;
    string description = "";
    string image = "";

    if (!getJsonInteger(body, "foodId", id))
    {
        return false;
    }

    if (!getJsonString(body, "foodName", name))
    {
        return false;
    }

    if (!getJsonString(body, "category", category))
    {
        return false;
    }

    if (!getJsonDouble(body, "price", price))
    {
        return false;
    }

    // Description and image are optional
    getJsonString(body, "description", description);
    getJsonString(body, "image", image);

    if (name.find_first_not_of(" \t\r\n") == string::npos ||
        category.find_first_not_of(" \t\r\n") == string::npos)
    {
        return false;
    }

    food = FoodItem(
        id,
        name,
        category,
        price,
        description,
        image
    );

    return true;
}

// Convert a FoodItem object into JSON
string foodToJson(const FoodItem& food)
{
    ostringstream json;

    json << fixed << setprecision(2);

    json << "{";
    json << "\"foodId\":" << food.getFoodId() << ",";
    json << "\"foodName\":\""
         << jsonEscape(food.getFoodName()) << "\",";
    json << "\"category\":\""
         << jsonEscape(food.getCategory()) << "\",";
    json << "\"price\":" << food.getPrice() << ",";
    json << "\"description\":\""
         << jsonEscape(food.getDescription()) << "\",";
    json << "\"image\":\""
         << jsonEscape(food.getImage()) << "\"";
    json << "}";

    return json.str();
}


// Convert an Order object into JSON for API responses
string orderToJson(const Order& order)
{
    ostringstream json;
    json << fixed << setprecision(2);

    json << "{";
    json << "\"orderId\":" << order.getOrderId() << ",";
    json << "\"customerName\":\""
         << jsonEscape(order.getCustomerName()) << "\",";
    json << "\"status\":\""
         << jsonEscape(order.getOrderStatus()) << "\",";
    json << "\"totalItems\":" << order.getTotalItems() << ",";
    json << "\"subtotal\":" << order.calculateSubtotal() << ",";
    json << "\"items\":[";

    for (int i = 0; i < order.getTotalItems(); i++)
    {
        OrderItem item = order.getOrderItem(i);

        if (i > 0)
        {
            json << ",";
        }

        json << "{";
        json << "\"foodId\":" << item.getFoodId() << ",";
        json << "\"foodName\":\""
             << jsonEscape(item.getFoodName()) << "\",";
        json << "\"quantity\":" << item.getQuantity() << ",";
        json << "\"unitPrice\":" << item.getUnitPrice() << ",";
        json << "\"itemTotal\":" << item.calculateItemTotal();
        json << "}";
    }

    json << "]}";
    return json.str();
}

// Create an order using food IDs and quantities from the request.
// The actual food name and price are always loaded from Menu.txt via RestaurantManager.
bool parseOrderRequest(
    const string& body,
    RestaurantManager& restaurantManager,
    Order& order
)
{
    string customerName;

    if (!getJsonString(body, "customerName", customerName))
    {
        return false;
    }

    if (customerName.find_first_not_of(" \t\r\n") == string::npos ||
        customerName.find('|') != string::npos)
    {
        return false;
    }

    string itemsKey = "\"items\"";
    size_t itemsPosition = body.find(itemsKey);

    if (itemsPosition == string::npos)
    {
        return false;
    }

    size_t arrayStart = body.find('[', itemsPosition + itemsKey.length());

    if (arrayStart == string::npos)
    {
        return false;
    }

    order = Order(restaurantManager.getNextOrderId(), customerName);

    int itemCount = 0;
    size_t position = arrayStart + 1;
    bool arrayEnded = false;

    while (position < body.length())
    {
        while (position < body.length() &&
               (body[position] == ' ' || body[position] == '\t' ||
                body[position] == '\r' || body[position] == '\n' ||
                body[position] == ','))
        {
            position++;
        }

        if (position < body.length() && body[position] == ']')
        {
            arrayEnded = true;
            position++;
            break;
        }

        if (position >= body.length() || body[position] != '{')
        {
            return false;
        }

        size_t objectEnd = body.find('}', position + 1);

        if (objectEnd == string::npos)
        {
            return false;
        }

        string itemJson = body.substr(position, objectEnd - position + 1);

        int foodId;
        int quantity;

        if (!getJsonInteger(itemJson, "foodId", foodId) ||
            !getJsonInteger(itemJson, "quantity", quantity))
        {
            return false;
        }

        int foodIndex = restaurantManager.searchFood(foodId);

        if (foodIndex == -1)
        {
            return false;
        }

        FoodItem food = restaurantManager.getFood(foodIndex);
        OrderItem orderItem(
            food.getFoodId(),
            food.getFoodName(),
            quantity,
            food.getPrice()
        );

        if (!order.addOrderItem(orderItem))
        {
            return false;
        }

        itemCount++;
        position = objectEnd + 1;
    }

    return arrayEnded && itemCount > 0 && itemCount <= 20;
}

int main()
{
    RestaurantManager restaurantManager;

    httplib::Server server;

    // Health API
    server.Get(
        "/api/health",
        [](const httplib::Request& req,
           httplib::Response& res)
        {
            sendJson(
                res,
                200,
                R"({"success":true,"message":"FoodPoint API server is running"})"
            );
        }
    );

    // GET: Display all menu items
    server.Get(
        "/api/menu",
        [&restaurantManager](
            const httplib::Request& req,
            httplib::Response& res)
        {
            ostringstream json;

            int total = restaurantManager.getTotalFoodItems();

            json << fixed << setprecision(2);

            json << "{";
            json << "\"success\":true,";
            json << "\"count\":" << total << ",";
            json << "\"menu\":[";

            for (int i = 0; i < total; i++)
            {
                FoodItem food = restaurantManager.getFood(i);

                if (i > 0)
                {
                    json << ",";
                }

                json << foodToJson(food);
            }

            json << "]}";

            sendJson(res, 200, json.str());
        }
    );

    // POST: Add a new menu item
    server.Post(
        "/api/menu",
        [&restaurantManager](
            const httplib::Request& req,
            httplib::Response& res)
        {
            FoodItem food;

            if (!parseFoodItem(req.body, food))
            {
                sendJson(
                    res,
                    400,
                    R"({"success":false,"message":"Invalid food data. Check foodId, foodName, category and price."})"
                );
                return;
            }

            if (restaurantManager.addFood(food))
            {
                sendJson(
                    res,
                    201,
                    string("{\"success\":true,\"message\":\"Food added successfully\",\"food\":")
                    + foodToJson(food) + "}"
                );
            }
            else
            {
                sendJson(
                    res,
                    400,
                    R"({"success":false,"message":"Food could not be added. Check duplicate ID, validation or menu capacity."})"
                );
            }
        }
    );

    // PUT: Update a menu item using its existing ID
    server.Put(
        R"(/api/menu/(\d+))",
        [&restaurantManager](
            const httplib::Request& req,
            httplib::Response& res)
        {
            int existingId = 0;

            try
            {
                existingId = stoi(req.matches[1].str());
            }
            catch (...)
            {
                sendJson(
                    res,
                    400,
                    R"({"success":false,"message":"Invalid food ID"})"
                );
                return;
            }

            if (restaurantManager.searchFood(existingId) == -1)
            {
                sendJson(
                    res,
                    404,
                    R"({"success":false,"message":"Food item not found"})"
                );
                return;
            }

            FoodItem updatedFood;

            if (!parseFoodItem(req.body, updatedFood))
            {
                sendJson(
                    res,
                    400,
                    R"({"success":false,"message":"Invalid updated food data"})"
                );
                return;
            }

            if (restaurantManager.updateFood(existingId, updatedFood))
            {
                sendJson(
                    res,
                    200,
                    string("{\"success\":true,\"message\":\"Food updated successfully\",\"food\":")
                    + foodToJson(updatedFood) + "}"
                );
            }
            else
            {
                sendJson(
                    res,
                    400,
                    R"({"success":false,"message":"Food could not be updated. Check the new ID and food details."})"
                );
            }
        }
    );

    // DELETE: Delete a menu item using its ID
    server.Delete(
        R"(/api/menu/(\d+))",
        [&restaurantManager](
            const httplib::Request& req,
            httplib::Response& res)
        {
            int foodId = 0;

            try
            {
                foodId = stoi(req.matches[1].str());
            }
            catch (...)
            {
                sendJson(
                    res,
                    400,
                    R"({"success":false,"message":"Invalid food ID"})"
                );
                return;
            }

            if (restaurantManager.searchFood(foodId) == -1)
            {
                sendJson(
                    res,
                    404,
                    R"({"success":false,"message":"Food item not found"})"
                );
                return;
            }

            if (restaurantManager.deleteFood(foodId))
            {
                sendJson(
                    res,
                    200,
                    R"({"success":true,"message":"Food deleted successfully"})"
                );
            }
            else
            {
                sendJson(
                    res,
                    400,
                    R"({"success":false,"message":"Food could not be deleted"})"
                );
            }
        }
    );


    // POST: Create a new order using current menu prices
    server.Post(
        "/api/orders",
        [&restaurantManager](
            const httplib::Request& req,
            httplib::Response& res)
        {
            Order order;

            if (!parseOrderRequest(req.body, restaurantManager, order))
            {
                sendJson(
                    res,
                    400,
                    R"({"success":false,"message":"Invalid order. Check customerName, food IDs, quantities and the 20-item limit."})"
                );
                return;
            }

            if (restaurantManager.placeOrder(order))
            {
                sendJson(
                    res,
                    201,
                    string("{\"success\":true,\"message\":\"Order created successfully\",\"order\":")
                    + orderToJson(order) + "}"
                );
            }
            else
            {
                sendJson(
                    res,
                    400,
                    R"({"success":false,"message":"Order could not be saved"})"
                );
            }
        }
    );

    // GET: Retrieve all orders
    server.Get(
        "/api/orders",
        [&restaurantManager](
            const httplib::Request& req,
            httplib::Response& res)
        {
            ostringstream json;
            int total = restaurantManager.getTotalOrders();

            json << "{\"success\":true,\"count\":" << total
                 << ",\"orders\":[";

            for (int i = 0; i < total; i++)
            {
                if (i > 0)
                {
                    json << ",";
                }

                json << orderToJson(restaurantManager.getOrder(i));
            }

            json << "]}";
            sendJson(res, 200, json.str());
        }
    );

    // GET: Retrieve one order by ID
    server.Get(
        R"(/api/orders/(\d+))",
        [&restaurantManager](
            const httplib::Request& req,
            httplib::Response& res)
        {
            int orderId = 0;

            try
            {
                orderId = stoi(req.matches[1].str());
            }
            catch (...)
            {
                sendJson(res, 400,
                    R"({"success":false,"message":"Invalid order ID"})");
                return;
            }

            int index = restaurantManager.searchOrder(orderId);

            if (index == -1)
            {
                sendJson(res, 404,
                    R"({"success":false,"message":"Order not found"})");
                return;
            }

            sendJson(
                res,
                200,
                string("{\"success\":true,\"order\":")
                + orderToJson(restaurantManager.getOrder(index)) + "}"
            );
        }
    );

    // PUT: Update order status. Completing the order triggers the existing bill logic.
    server.Put(
        R"(/api/orders/(\d+)/status)",
        [&restaurantManager](
            const httplib::Request& req,
            httplib::Response& res)
        {
            int orderId = 0;
            string newStatus;

            try
            {
                orderId = stoi(req.matches[1].str());
            }
            catch (...)
            {
                sendJson(res, 400,
                    R"({"success":false,"message":"Invalid order ID"})");
                return;
            }

            if (!getJsonString(req.body, "status", newStatus))
            {
                sendJson(res, 400,
                    R"({"success":false,"message":"Request must include a status string"})");
                return;
            }

            int index = restaurantManager.searchOrder(orderId);

            if (index == -1)
            {
                sendJson(res, 404,
                    R"({"success":false,"message":"Order not found"})");
                return;
            }

            if (restaurantManager.updateOrderStatus(orderId, newStatus))
            {
                Order updatedOrder = restaurantManager.getOrder(
                    restaurantManager.searchOrder(orderId)
                );

                sendJson(
                    res,
                    200,
                    string("{\"success\":true,\"message\":\"Order status updated successfully\",\"order\":")
                    + orderToJson(updatedOrder) + "}"
                );
            }
            else
            {
                sendJson(
                    res,
                    400,
                    R"({"success":false,"message":"Status update failed. Check status or current order state."})"
                );
            }
        }
    );

    // GET: Dashboard summary (counts and five most recent orders)
    server.Get(
        "/api/dashboard",
        [&restaurantManager](
            const httplib::Request& req,
            httplib::Response& res)
        {
            int totalOrders = restaurantManager.getTotalOrders();
            int totalFoodItems = restaurantManager.getTotalFoodItems();

            int pendingOrders = 0;
            int preparingOrders = 0;
            int completedOrders = 0;

            for (int i = 0; i < totalOrders; i++)
            {
                Order order = restaurantManager.getOrder(i);
                string status = order.getOrderStatus();

                if (status == "Pending")
                {
                    pendingOrders++;
                }
                else if (status == "Preparing")
                {
                    preparingOrders++;
                }
                else if (status == "Completed")
                {
                    completedOrders++;
                }
            }

            // Return up to five newest orders, without changing stored order order.
            int recentCount = totalOrders < 5 ? totalOrders : 5;
            int firstRecentIndex = totalOrders - recentCount;

            ostringstream json;
            json << "{\"success\":true,";
            json << "\"totalFoodItems\":" << totalFoodItems << ",";
            json << "\"totalOrders\":" << totalOrders << ",";
            json << "\"pendingOrders\":" << pendingOrders << ",";
            json << "\"preparingOrders\":" << preparingOrders << ",";
            json << "\"completedOrders\":" << completedOrders << ",";
            json << "\"recentOrders\":[";

            for (int i = totalOrders - 1; i >= firstRecentIndex; i--)
            {
                if (i < totalOrders - 1)
                {
                    json << ",";
                }

                json << orderToJson(restaurantManager.getOrder(i));
            }

            json << "]}";
            sendJson(res, 200, json.str());
        }
    );

    // Handle browser CORS preflight requests
    server.Options(
        R"(/api/.*)",
        [](const httplib::Request& req,
           httplib::Response& res)
        {
            addCorsHeaders(res);
            res.status = 204;
        }
    );

    cout << "====================================" << endl;
    cout << "       FoodPoint API Server         " << endl;
    cout << "====================================" << endl;
    cout << "Health: http://127.0.0.1:8081/api/health" << endl;
    cout << "Menu:   http://127.0.0.1:8081/api/menu" << endl;
    cout << "Orders: http://127.0.0.1:8081/api/orders" << endl;
    cout << "Dashboard: http://127.0.0.1:8081/api/dashboard" << endl;
    cout << "Server running on port 8081..." << endl;

    if (!server.listen("127.0.0.1", 8081))
    {
        cout << "Server could not start!" << endl;
        return 1;
    }

    return 0;
}