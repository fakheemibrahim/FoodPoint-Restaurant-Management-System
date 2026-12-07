# FoodPoint – Restaurant Management System

A Restaurant Management System developed as a 3rd Semester Object-Oriented Programming (OOP) Theory Final Project.

## Project Overview

FoodPoint is a simple restaurant management application that allows restaurant staff to manage food items, create customer orders, calculate bills, and track order statuses through a web-based interface.

## Technologies Used

- C++
- Object-Oriented Programming (OOP)
- HTML5
- CSS3
- JavaScript
- cpp-httplib
- File Handling
- REST API

## Main Features

### Dashboard
- Total food items
- Total orders
- Pending, Preparing and Completed orders
- Recent orders

### Menu Management
- Add food items
- Edit food items
- Delete food items
- Search and category filtering

### New Order
- Menu-based order creation
- Multiple food items
- Quantity validation
- Live bill preview

### All Orders
- View saved orders
- Search by order ID or customer name
- Filter by order status
- Update order status

### Billing System
- GST: 5%
- Discount: 10% for subtotal of Rs. 2,000 or above
- Automatic bill generation when an order is completed

## Project Architecture

HTML/CSS Frontend → JavaScript Fetch API → C++ REST API → OOP Classes → File Handling

## Data Storage

The application uses text files instead of a database:

- `Menu.txt`
- `Orders.txt`
- `Bills.txt`

## Requirements

- Windows
- MSYS2 UCRT64 GCC / G++
- C++17 support
- Web browser

## Backend Setup

Open the backend folder in the terminal.

Compile the HTTP server:

```bash
g++ -std=c++17 src/server.cpp src/FoodItem.cpp src/MenuManager.cpp src/OrderItem.cpp src/Order.cpp src/Billing.cpp src/RestaurantBill.cpp src/FileManager.cpp src/RestaurantManager.cpp -Iinclude -Ilib -lws2_32 -o FoodPointServer.exe
```

Run the server:

```bash
./FoodPointServer.exe
```

The backend API runs on port `8081`.

## Frontend Setup

Open the frontend `index.html` page in a browser or use the VS Code Live Server extension.

Make sure the C++ backend server is running before using the application.

## Storage Note

The files in `backend/data/` contain demonstration records. The application saves menu items, orders and bills using file handling.

## Academic Project

Developed for the Object-Oriented Programming (OOP) Theory course.