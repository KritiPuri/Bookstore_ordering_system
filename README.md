# Bookstore Ordering System

A comprehensive C++ console application for managing book orders with both pickup and home delivery options, featuring advanced data structures and algorithms for efficient order management and delivery optimization.

## 📋 Table of Contents
- [Overview](#overview)
- [Features](#features)
- [System Architecture](#system-architecture)
- [Data Structures Used](#data-structures-used)
- [Algorithms Implemented](#algorithms-implemented)
- [Installation & Setup](#installation--setup)
- [Usage Guide](#usage-guide)
- [Available Books](#available-books)
- [Delivery Areas](#delivery-areas)
- [Technical Details](#technical-details)
- [Code Structure](#code-structure)
- [Contributing](#contributing)

## 🔍 Overview

This is a sophisticated bookstore management system that allows customers to place orders for books with two fulfillment options:
- **Pickup Orders**: Customers can collect books from the store
- **Home Delivery**: Books are delivered to customer's address with distance-based pricing

The system uses advanced computer science concepts including AVL trees for balanced order storage, linked lists for delivery management, and graph algorithms for optimal delivery route calculation.

## ✨ Features

### Core Functionality
- 📚 **Product Catalog**: Browse and view available books with prices
- 🛒 **Order Management**: Place orders for pickup or delivery
- 📋 **Order Tracking**: View all placed orders (both pickup and delivery)
- 🚚 **Smart Delivery**: Automatic distance calculation and delivery fee computation
- 🌍 **Multi-City Support**: Delivery available across multiple cities and areas

### Technical Features
- **AVL Tree Implementation**: Self-balancing binary search tree for pickup orders
- **Linked List Management**: Efficient delivery order queue management
- **Graph Algorithms**: Dijkstra's algorithm for shortest path calculation
- **MST Algorithm**: Prim's algorithm for minimum spanning tree in area networks
- **Dynamic Memory Management**: Proper allocation and deallocation
- **Input Validation**: Robust error handling and user input validation

## 🏗️ System Architecture

```
Bookstore System
├── Customer Management
├── Order Processing
│   ├── Pickup Orders (AVL Tree)
│   └── Delivery Orders (Linked List)
├── Inventory Management
├── Delivery Network
│   ├── City Graph (Dijkstra's Algorithm)
│   └── Area Networks (Prim's Algorithm)
└── User Interface
```

## 📊 Data Structures Used

### 1. AVL Tree (Pickup Orders)
- **Purpose**: Store pickup orders in a balanced binary search tree
- **Key**: Order ID
- **Benefits**: O(log n) insertion, deletion, and search operations
- **Auto-balancing**: Ensures optimal performance even with many orders

### 2. Linked List (Delivery Orders)
- **Purpose**: Queue-based management of delivery orders
- **Structure**: Singly linked list with head pointer
- **Benefits**: Dynamic size, efficient insertion at the end

### 3. Adjacency Matrix (City Networks)
- **Purpose**: Represent distances between cities and areas
- **Implementation**: 2D arrays for city and area graphs
- **Applications**: Distance calculation and route optimization

## 🧮 Algorithms Implemented

### 1. Dijkstra's Algorithm
- **Purpose**: Find shortest path from bookstore to destination cities
- **Time Complexity**: O(V²) where V is the number of vertices
- **Use Case**: Calculate delivery distances and costs

### 2. Prim's Algorithm
- **Purpose**: Find minimum spanning tree for area networks
- **Time Complexity**: O(V²) for dense graphs
- **Use Case**: Optimize delivery routes within city areas

### 3. AVL Tree Rotations
- **Left-Left (LL) Rotation**
- **Right-Right (RR) Rotation**
- **Left-Right (LR) Rotation**
- **Right-Left (RL) Rotation**
- **Purpose**: Maintain tree balance for optimal performance

## 🚀 Installation & Setup

### Prerequisites
- C++ Compiler (GCC, Clang, or MSVC)
- Windows/Linux/macOS operating system
- Terminal or Command Prompt access

### Compilation
```bash
# Navigate to the project directory
cd "path/to/Booking system"

# Compile the program
g++ -o book book.cpp

# Run the executable
./book          # On Linux/macOS
book.exe        # On Windows
```

### Alternative Compilation (with debugging)
```bash
g++ -g -Wall -o book book.cpp
```

## 📖 Usage Guide

### Main Menu Options
1. **Display Products and Prices**: View the complete book catalog
2. **Place Pickup Order**: Order books for store pickup
3. **Place Delivery Order**: Order books for home delivery
4. **Display Delivery Orders**: View all placed delivery orders
5. **Display Pickup Orders**: View all placed pickup orders (sorted by Order ID)
6. **Exit**: Close the application

### Placing a Pickup Order
1. Select option 2 from the main menu
2. Enter customer name
3. Select product number (1-11)
4. Enter quantity
5. Provide a unique order ID
6. System calculates total bill and confirms order

### Placing a Delivery Order
1. Select option 3 from the main menu
2. Choose destination city (1-6)
3. For supported cities, select specific area
4. Enter customer details and product information
5. System calculates distance, delivery charges, and total bill
6. Order is confirmed with delivery details

## 📚 Available Books

| ID | Book Title | Price (₹) |
|----|------------|-----------|
| 1  | Shoe Dog | 450 |
| 2  | Atomic Habits | 300 |
| 3  | Wings of Fire | 200 |
| 4  | A Good Girl's Guide to Murder | 250 |
| 5  | Three Men in a Boat | 150 |
| 6  | The Canterville Ghost | 500 |
| 7  | Invisible Man | 350 |
| 8  | Godan | 250 |
| 9  | Gaban | 550 |
| 10 | It Starts with Us | 150 |
| 11 | It Ends with Us | 200 |

## 🌍 Delivery Areas

### Supported Cities
1. **Varanasi**
   - Shivpur, Lanka, Cantt, Orderly Bazaar, Hollapur

2. **Noida**
   - Sector 62, Vashundhra, Gazipur, Sector 18, Golf Course

3. **Delhi**
   - CP, Hauz Khas, Lodhi Lane, Aerocity, Southex

4. **Bathinda**
   - Model Town, Vikas Nagar, 100ft Road, Clifton, Ajeet Singh Road

5. **Ghaziabad** (Direct delivery)

6. **Ghazipur** (Direct delivery)

### Delivery Pricing
- **Base Rate**: ₹15 per kilometer
- **Distance Calculation**: Automatic using graph algorithms
- **Total Cost**: Product price + (Distance × ₹15)

## 🔧 Technical Details

### Constants
```cpp
#define CITY_AREAS 6     // Number of areas per city
#define CITY_COUNT 7     // Total number of cities
```

### Key Classes
- **Customer**: Stores customer information and order details
- **BookShop**: Main shop entity with inventory and order management
- **PickupOrder**: AVL tree node for pickup orders
- **DeliveryOrder**: Linked list node for delivery orders

### Memory Management
- Dynamic allocation for shop inventory
- Proper cleanup in destructor
- Null pointer checks throughout the code

### Input Validation
- Range checking for menu options
- Duplicate order ID prevention
- City and area selection validation

## 📁 Code Structure

```
book.cpp
├── Header Includes & Constants
├── Class Definitions
│   ├── Customer
│   ├── DeliveryOrder
│   ├── BookShop
│   └── PickupOrder
├── Global Variables & Arrays
├── Utility Functions
│   ├── Distance Calculation
│   ├── Graph Algorithms
│   └── User Interface
├── AVL Tree Operations
│   ├── Rotations
│   ├── Height Calculation
│   ├── Balance Factor
│   └── Insertion
├── Display Functions
└── Main Function
    ├── Initialization
    ├── Menu Loop
    ├── Order Processing
    └── Cleanup
```

### Function Categories

#### Graph Algorithms
- `calculateShortestPaths()`: Dijkstra's algorithm implementation
- `calculateMinimumSpanningTree()`: Prim's algorithm implementation
- `findMinimumDistance()`: Helper for shortest path
- `findMinimumKey()`: Helper for MST

#### AVL Tree Operations
- `insertPickupOrder()`: Insert with auto-balancing
- `performLLRotation()`: Left-Left rotation
- `performRRRotation()`: Right-Right rotation
- `performLRRotation()`: Left-Right rotation
- `performRLRotation()`: Right-Left rotation
- `calculateHeight()`: Node height calculation
- `calculateBalanceFactor()`: Balance factor calculation

#### User Interface
- `selectCity()`: City selection menu
- `selectDelhiArea()`, `selectVaranasiArea()`, etc.: Area selection menus
- `displayHomeDeliveryOrders()`: Show delivery orders
- `displayAllPickupOrders()`: Show pickup orders (in-order traversal)

#### Order Management
- `createDeliveryOrder()`: Process delivery order
- `selectSpecificArea()`: Handle area selection for cities

## 🤝 Contributing

### Code Style Guidelines
- Use descriptive variable names
- Follow camelCase for functions and variables
- Add comments for complex algorithms
- Maintain consistent indentation
- Include error handling

### Areas for Enhancement
1. **Database Integration**: Replace arrays with database storage
2. **GUI Implementation**: Create a graphical user interface
3. **Order Status Tracking**: Add order status updates
4. **Payment Integration**: Include payment processing
5. **Inventory Management**: Real-time stock tracking
6. **Customer Authentication**: User login and registration
7. **Order History**: Maintain customer order history
8. **Delivery Tracking**: Real-time delivery status
9. **Analytics Dashboard**: Sales and performance metrics
10. **Multi-language Support**: Internationalization

### Bug Reports & Feature Requests
When reporting issues or suggesting features, please include:
- Clear description of the problem/feature
- Steps to reproduce (for bugs)
- Expected vs actual behavior
- System information (OS, compiler version)
- Sample input/output if applicable

---

## 📞 Contact & Support

For questions, suggestions, or support:
- Create an issue in the repository
- Provide detailed information about your query
- Include relevant code snippets if applicable

---

**Note**: This system is designed for educational purposes and demonstrates the practical application of data structures and algorithms in real-world scenarios. The bookstore is based at Jaypee Institute of Information Technology, Noida, UP.

**Last Updated**: August 2025
