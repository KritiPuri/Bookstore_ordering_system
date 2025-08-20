// Booking System Refactored
#include <iostream>
#include <climits>
#include <string>
#include <algorithm>

using namespace std;

// Constants for graph sizes
#define CITY_AREAS 6
#define CITY_COUNT 7

class Customer {
public:
    string customerName;
    string orderedProduct;
    int productQuantity;
    float totalBill;
    Customer() {}
    Customer(string n, string p, int q, float b)
        : customerName(n), orderedProduct(p), productQuantity(q), totalBill(b) {}
};

class DeliveryOrder {
public:
    Customer customer;
    string deliveryAddress;
    float deliveryFee;
    int deliveryDistance;
    DeliveryOrder* next = nullptr;
    DeliveryOrder(string n, string p, int q, float b, string addr, float fee, int dist)
        : customer(n, p, q, b), deliveryAddress(addr), deliveryFee(fee), deliveryDistance(dist) {}
};

class BookShop {
public:
    string shopName;
    string* products;
    int* prices;
    string shopAddress;
    DeliveryOrder* deliveryHead;
    BookShop() : deliveryHead(nullptr) {}
};

class PickupOrder {
public:
    string customerName;
    string orderedProduct;
    int productQuantity;
    float totalBill;
    int orderID;
    PickupOrder *leftChild, *rightChild;
    PickupOrder(string n, string p, int q, float b, int id)
        : customerName(n), orderedProduct(p), productQuantity(q), totalBill(b), orderID(id)
    {
        leftChild = rightChild = nullptr;
    }
};

BookShop *bookShop = nullptr; // Main shop instance
PickupOrder *pickupRoot = nullptr;
string finalAddress;
int cityDistances[CITY_COUNT]; // City distance array
int areaDistances[CITY_AREAS];
int selectedOption = -1;
int selectedSubOption = -1;
DeliveryOrder *currentDeliveryCustomer = nullptr;

void createDeliveryOrder(string name, string product, int quantity, float bill, string address, float deliveryCharges, int distanceDelivery)
{
    DeliveryOrder *newOrder = new DeliveryOrder(name, product, quantity, bill, address, deliveryCharges, distanceDelivery);

    if (bookShop->deliveryHead == nullptr)
    {
        bookShop->deliveryHead = newOrder;
    }
    else
    {
        DeliveryOrder *temp = bookShop->deliveryHead;
        while (temp->next != nullptr)
        {
            temp = temp->next;
        }

        temp->next = newOrder;
        newOrder->next = nullptr;
    }

    cout << "\n**Order Details**";
    cout << "\n Customer Name : " << name << "\n Order name : " << product << "\n Quantity : " << quantity << "\n Total bill : " << bill;
    cout << "\n Address : " << address << "\n Distance in km : " << distanceDelivery << "\n Delivery charges : " << deliveryCharges << endl;
}

int findMinimumKey(int areaDistances[], bool visitedAreas[])
{
    int minimum = INT_MAX, minIndex;

    for (int v = 0; v < CITY_AREAS; v++)
        if (visitedAreas[v] == false && areaDistances[v] < minimum)
            minimum = areaDistances[v], minIndex = v;

    return minIndex;
}

int findMinimumDistance(int distances[], bool visited[])
{
    int minimum = INT_MAX, minIndex;
    for (int v = 0; v < CITY_COUNT; v++)
        if (visited[v] == false && distances[v] <= minimum)
            minimum = distances[v], minIndex = v;

    return minIndex;
}

//To find the min dist from src to every point
void calculateShortestPaths(int cityGraph[CITY_COUNT][CITY_COUNT], int distances[], int source)
{
    bool visited[CITY_COUNT];

    for (int i = 0; i < CITY_COUNT; i++)
    {
      distances[i] = 0;
      visited[i] = false;
    }

    // distances[source] = 0;
    for (int count = 0; count < CITY_COUNT - 1; count++)
    {
        int u = findMinimumDistance(distances, visited);
        visited[u] = true;
        for (int v = 0; v < CITY_COUNT; v++) //source
        {
           if (!visited[v] && cityGraph[u][v] && distances[u] != INT_MAX && distances[u] + cityGraph[u][v] < distances[v])
           distances[v] = distances[u] + cityGraph[u][v];
        }
    }
}

// To find MST(minimum spanning tree)
void calculateMinimumSpanningTree(int areaGraph[CITY_AREAS][CITY_AREAS], int areaDistances[])
{
    int parent[CITY_AREAS];
    bool visitedAreas[CITY_AREAS];

    for (int i = 0; i < CITY_AREAS; i++){
        areaDistances[i] = INT_MAX;
        visitedAreas[i] = false;
    }
    areaDistances[0] = 0;
    parent[0] = -1;

    for (int count = 0; count < CITY_AREAS - 1; count++)
    {
        int u = findMinimumKey(areaDistances, visitedAreas);
        visitedAreas[u] = true;
        for (int v = 0; v < CITY_AREAS; v++)

            if (areaGraph[u][v] && visitedAreas[v] == false && areaGraph[u][v] < areaDistances[v])
                parent[v] = u, areaDistances[v] = areaGraph[u][v];
    }
}

string cityNames[] = {"Book_Store", "Noida", "Delhi", "Varanasi", "Bathinda", "Ghaziabad", "Ghazipur"};

string noidaAreas[] = {"Noida", "Sector 62", "Vashundhra", "Sector 18", "Gazipur", "Golf Course"};

string delhiAreas[] = {"Delhi", "CP", "Hauz Khas", "Lodhi Lane", "Aerocity", "Southex"};

string varanasiAreas[] = {"Shivpur", "Lanka", "Cantt", "orderly bazaar", "Hollapur", "Durgakund"};

string bathindaAreas[] = {"Bathinda", "Model Town", "Vikas Nagar", "100ft road", "Clifton", "Ajeet sing road"};

int cityGraph[CITY_COUNT][CITY_COUNT] = {{0, 0, 0, 0, 0, 0, 0},
                   {4, 0, 0, 6, 0, 0, 2},
                   {0, 0, 0, 0, 9, 4, 11},
                   {0, 0, 0, 1, 16, 5, 0},
                   {0, 8, 13, 0,10, 6, 0},
                   {0, 0, 4, 3, 17, 0, 7},
                   {0, 0, 0, 0, 13, 0, 7}};

int noidaGraph[CITY_AREAS][CITY_AREAS] = {{0, 4, 4, 0, 0, 0},
                          {4, 0, 2, 0, 0, 0},
                          {4, 2, 0, 3, 2, 4},
                          {0, 0, 3, 0, 0, 3},
                          {0, 0, 2, 0, 0, 3},
                          {0, 0, 4, 3, 3, 0}};

int delhiGraph[CITY_AREAS][CITY_AREAS] = {{0, 4, 0, 2, 0, 0},
                          {4, 0, 3, 1, 0, 6},
                          {0, 3, 0, 4, 0, 7},
                          {2, 1, 4, 0, 9, 0},
                          {0, 0, 0, 9, 0, 5},
                          {0, 6, 7, 0, 5, 0}};

int varanasiGraph[CITY_AREAS][CITY_AREAS] = {{0, 9, 15, 6, 0, 0},
                             {9, 0, 7, 0, 0, 8},
                             {15, 7, 0, 8, 9, 5},
                             {6, 0, 8, 0, 11, 0},
                             {0, 0, 9, 11, 0, 0},
                             {0, 8, 5, 0, 0, 0}};

int bathindaGraph[CITY_AREAS][CITY_AREAS] = {{0, 6, 3, 0, 0, 1},
                             {6, 0, 0, 2, 0, 5},
                             {3, 0, 0, 0, 3, 5},
                             {0, 2, 0, 0, 6, 4},
                             {0, 0, 3, 6, 0, 6},
                             {1, 5, 5, 4, 6, 0}};

int selectCity()
{
    int opt;
    cout << "\nThe delivery is available for following Areas : \n" << endl;

    cout << "\n---------------------------------";
    cout << "\n |CITY CODE |        City       |";
    cout << "\n---------------------------------";
    cout << "\n |     1    |    Varanasi       |" << endl;
    cout << "\n |     2    |    Noida          |" << endl;
    cout << "\n |     3    |    Delhi          |" << endl;
    cout << "\n |     4    |    Bathinda       |" << endl;
    cout << "\n |     5    |    Ghaziabad      |" << endl;
    cout << "\n |     6    |    Ghazipur       |" << endl;
    cout << "---------------------------------\n" << endl;
    cout << "Enter your option :" << endl;
    cin >> opt;
    return opt;
}

int selectDelhiArea()
{
    int opt;
    cout << "\nThe delivery is available for following Areas in Delhi: " << endl;

    cout << "\n--------------------------------";
    cout << "\n |CITY CODE |        AREA      |";
    cout << "\n--------------------------------";
    cout << "\n |     1    |   CP             |" << endl;
    cout << "\n |     2    |   Hauz Khas      |" << endl;
    cout << "\n |     3    |   Lodhi Lane     |" << endl;
    cout << "\n |     4    |   Aerocity       |" << endl;
    cout << "\n |     5    |   Southex        |" << endl;
    cout << "----------------------------------\n" << endl;
    cout << "Enter your option :" << endl;
    cin >> opt;
    return opt;
}

int selectVaranasiArea()
{
    int opt;
    cout << "\nThe delivery is available for following Areas in Varanasi: " << endl;
    cout << "\n---------------------------------";
    cout << "\n |CITY CODE |        AREA       |";
    cout << "\n---------------------------------";
    cout << "\n |     1    |    Shivpur        |" << endl;
    cout << "\n |     2    |    Lanka          |" << endl;
    cout << "\n |     3    |    Cantt          |" << endl;
    cout << "\n |     4    |    Orderly bazaar |" << endl;
    cout << "\n |     5    |    Hollapur       |" << endl;
    cout << "-----------------------------------\n" << endl;
    cout << "Enter your option :" << endl;
    cin >> opt;
    return opt;
}

int selectBathindaArea()
{
    int opt;
    cout << "\nThe delivery is available for following Areas in Bathinda: " << endl;
    cout << "\n-----------------------------------";
    cout << "\n |CITY CODE |        AREA         |";
    cout << "\n-----------------------------------";
    cout << "\n |     1    |    Model Town       |" << endl;
    cout << "\n |     2    |    Vikas Nagar      |" << endl;
    cout << "\n |     3    |    100ft road       |" << endl;
    cout << "\n |     4    |    Cliffton         |" << endl;
    cout << "\n |     5    |    Ajeet Singh Road |" << endl;
    cout << "-------------------------------------\n" << endl;
    cout << "Enter your option :" << endl;
    cin >> opt;
    return opt;
}

int selectNoidaArea()
{
    int option;
    cout << "\nThe delivery is available for following areas in Noida: " << endl;
    cout << "\n-----------------------------------";
    cout << "\n |CITY CODE |        AREA         |";
    cout << "\n-----------------------------------";
    cout << "\n |     1    |    Sector 62        |" << endl;
    cout << "\n |     2    |    Vashundhra       |" << endl;
    cout << "\n |     3    |    Gazipur          |" << endl;
    cout << "\n |     4    |    Sector 18        |" << endl;
    cout << "\n |     5    |    Golf Course      |" << endl;
    cout << "-------------------------------------\n" << endl;
    cout << "Enter your option :" << endl;
    cin >> option;
    return option;
}

int selectSpecificArea(int cityOption)
{
    int opt;
    switch (cityOption)
    {
    case 1:
    {
        calculateMinimumSpanningTree(varanasiGraph, areaDistances);
        opt = selectVaranasiArea();
        finalAddress = varanasiAreas[opt];
    }
    break;

    case 2:
    {
        calculateMinimumSpanningTree(noidaGraph, areaDistances);
        opt = selectNoidaArea();
        finalAddress = noidaAreas[opt];
    }
    break;

    case 3:
    {
        calculateMinimumSpanningTree(delhiGraph, areaDistances);
        opt = selectDelhiArea();
        finalAddress = delhiAreas[opt];
    }
    break;

    case 4:
    {
        calculateMinimumSpanningTree(bathindaGraph, areaDistances);
        opt = selectBathindaArea();
        finalAddress = bathindaAreas[opt];
    }
    break;
    }

    return opt;
}

// Left-Left Rotation
PickupOrder *performLLRotation(PickupOrder *currentRoot)
{
    PickupOrder *newRoot = currentRoot->leftChild;
    PickupOrder *temp = newRoot->rightChild;

    newRoot->rightChild = currentRoot;
    currentRoot->leftChild = temp;

    return newRoot;
}

// Right-Right Rotation
PickupOrder *performRRRotation(PickupOrder *currentRoot)
{
    PickupOrder *newRoot = currentRoot->rightChild;
    PickupOrder *temp = newRoot->leftChild;

    newRoot->leftChild = currentRoot;
    currentRoot->rightChild = temp;

    return newRoot;
}

// Left-Right Rotation
PickupOrder *performLRRotation(PickupOrder *currentRoot)
{
    currentRoot->leftChild = performRRRotation(currentRoot->leftChild);
    return performLLRotation(currentRoot);
}

// Right-Left Rotation
PickupOrder *performRLRotation(PickupOrder *currentRoot)
{
    currentRoot->rightChild = performLLRotation(currentRoot->rightChild);
    return performRRRotation(currentRoot);
}

int calculateHeight(PickupOrder *node)
{
    if (node == nullptr)
        return -1;
    else
    {
        int leftHeight = calculateHeight(node->leftChild);
        int rightHeight = calculateHeight(node->rightChild);

        return (1 + max(leftHeight, rightHeight));
    }
}

int calculateBalanceFactor(PickupOrder *node)
{
    if (!node)
        return 0;

    return calculateHeight(node->leftChild) - calculateHeight(node->rightChild);
}

//  INSERTION in PickupOrder AVL Tree
PickupOrder *insertPickupOrder(string name, int quantity, string product, double bill, int orderID, PickupOrder *currentRoot)
{
    PickupOrder *newNode = new PickupOrder(name, product, quantity, bill, orderID);

    if (currentRoot == nullptr)
    {
        currentRoot = newNode;
    }
    else if (currentRoot->orderID > newNode->orderID)
    {
        currentRoot->leftChild = insertPickupOrder(name, quantity, product, bill, orderID, currentRoot->leftChild);
    }
    else if (currentRoot->orderID < newNode->orderID)
    {
        currentRoot->rightChild = insertPickupOrder(name, quantity, product, bill, orderID, currentRoot->rightChild);
    }
    else
    {
        cout << "No duplicate OrderIDs are allowed " << endl;
        return currentRoot;
    }

    int balanceFactor = calculateBalanceFactor(currentRoot);

    if (balanceFactor > 1)
    {
        // LL
        if (currentRoot->leftChild->orderID > newNode->orderID)
        {
            return performLLRotation(currentRoot);
        }

        // LR
        if (currentRoot->leftChild->orderID < newNode->orderID)
        {
            return performLRRotation(currentRoot);
        }
    }
    else if (balanceFactor < -1)
    {
        // RR
        if (currentRoot->rightChild->orderID < newNode->orderID)
        {
            return performRRRotation(currentRoot);
        }

        // RL
        if (currentRoot->rightChild->orderID > newNode->orderID)
        {
            return performRLRotation(currentRoot);
        }
    }

    return currentRoot;
}

void displayHomeDeliveryOrders()
{
    if (bookShop->deliveryHead == nullptr)
    {
        cout << "There are no orders for Home Delivery customers yet" << endl;
    }
    else
    {
        DeliveryOrder *current = bookShop->deliveryHead;
        while (current != nullptr)
        {
            cout << "-----------------------------------------------------" << endl;
            cout << "               Home Delivery Details                 " << endl;
            cout << "Customer Name : " << current->customer.customerName << endl;
            cout << "Product Name : " << current->customer.orderedProduct << endl;
            cout << "Quantity : " << current->customer.productQuantity << endl;
            cout << "Delivery Charges : " << current->deliveryFee << endl;
            cout << "Delivery Distance : " << current->deliveryDistance << "KM" << endl;
            cout << "Bill : " << current->customer.totalBill << " RS/_" << endl;
            cout << "Delivery Address : " << current->deliveryAddress << endl;
            cout << "-----------------------------------------------------" << endl;

            current = current->next;
        }
    }
}

void displayPickupOrderDetails(PickupOrder *order)
{
    cout << "\n----------------------------------" << endl;
    cout << "Name :" << order->customerName << endl;
    cout << "Product :" << order->orderedProduct << endl;
    cout << "Quantity : " << order->productQuantity << endl;
    cout << "Bill : " << order->totalBill << endl;
    cout << "Order ID: " << order->orderID << endl;
    cout << "-----------------------------------\n" << endl;
}

PickupOrder *displayAllPickupOrders(PickupOrder *currentRoot)
{
    if (currentRoot)
    {
        displayAllPickupOrders(currentRoot->leftChild);
        displayPickupOrderDetails(currentRoot);
        displayAllPickupOrders(currentRoot->rightChild);
    }

    return currentRoot;
}

int main()
{
    bookShop = new BookShop;
    bookShop->shopName = "Books_Store";
    bookShop->shopAddress = "Jaypee Institute of Information Technology, Noida, UP";
    bookShop->products = new string[12]{"", "Shoe Dog", "Atomic Habits", "Wings of Fire", "A good girl guides to murder", "Three men in a boat", "The Canterville Ghost", "Invisible Man", "Godan", "Gaban", "It starts with us", "it ends with us"};
    bookShop->prices = new int[12]{0, 450, 300, 200, 250, 150, 500, 350, 250, 550, 150, 200}; // 11 products
    int choice = -1;
    do
    {
        cout << endl << "BOOK YOUR ORDER " << endl;
        cout << "1. Display the products and prices" << endl;
        cout << "2. Place order for Pickup" << endl;
        cout << "3. Place order for Home Delivery " << endl;
        cout << "4. Display all Delivery Orders" << endl;
        cout << "5. Display all Pickup Orders" << endl;
        cout << "0. EXIT " << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        string customerName;
        int orderQuantity;
        int productNumber;
        float totalBill = 0;
        string deliveryAddress;
        int orderID;
        int deliveryDistance = 0;

        switch (choice)
        {
        case 1:
        {
            cout << "Items : ";
            cout << "\n---------------------------------------------------------------------";
            cout << "\n | ITEM NO. |             ITEM NAME               | ORIGINAL PRICE  |";
            cout << "\n---------------------------------------------------------------------";
            cout << "\n |    1      " << bookShop->products[1] << "                                  450     |" << endl;
            cout << "\n |    2      " << bookShop->products[2] << "                             300     |" << endl;
            cout << "\n |    3      " << bookShop->products[3] << "                             200     |" << endl;
            cout << "\n |    4      " << bookShop->products[4] << "              250     |" << endl;
            cout << "\n |    5      " << bookShop->products[5] << "                       150     |" << endl;
            cout << "\n |    6      " << bookShop->products[6] << "                     500     |" << endl;
            cout << "\n |    7      " << bookShop->products[7] << "                             350     |" << endl;
            cout << "\n |    8      " << bookShop->products[8] << "                                     250     |" << endl;
            cout << "\n |    9      " << bookShop->products[9] << "                                     550     |" << endl;
            cout << "\n |    10     " << bookShop->products[10] << "                         150     |" << endl;
            cout << "\n |    11     " << bookShop->products[11] << "                           200     |" << endl;
            cout << "\n---------------------------------------------------------------------" << endl;
        }
        break;

        case 2:
        {
            cout << "Enter the name of customer: ";
            cin >> customerName;
            cout << "Enter the product Number: ";
            cin >> productNumber;
            cout << "Enter the quantity of the product: ";
            cin >> orderQuantity;
            cout << "Enter orderID of one or two numbers: ";
            cin >> orderID;

            totalBill = orderQuantity * bookShop->prices[productNumber];
            pickupRoot = insertPickupOrder(customerName, orderQuantity, bookShop->products[productNumber], totalBill, orderID, pickupRoot);
            cout << "\n------------------------------------" << endl;
            cout << "* Your order has been placed *" << endl;
            cout << "Total amount : " << totalBill << endl;
            cout << "Order ID :" << orderID << endl;
            cout << "You can get your order from Book Store " << endl;
            cout << "-------------------------------------\n" << endl;
        }
        break;
        case 3:
        {
            calculateShortestPaths(cityGraph, cityDistances, 0);
            do
            {
                selectedOption = selectCity();
            } while (!(selectedOption >= 0 && selectedOption <= 7));

            if (selectedOption == 1 || selectedOption == 2 || selectedOption == 3 || selectedOption == 4)
            {
                do
                {
                    selectedSubOption = selectSpecificArea(selectedOption);
                } while (!(selectedSubOption >= 0 && selectedSubOption <= 4));

                deliveryAddress = cityNames[selectedOption] + " " + finalAddress;
                deliveryDistance = cityDistances[selectedOption] + areaDistances[selectedSubOption]; //if we know additional address
            }
            else
            {
                deliveryAddress = cityNames[selectedOption];
                deliveryDistance = cityDistances[selectedOption];
            }

            cout << "Enter the name of the customer: ";
            cin >> customerName;
            cout << "Enter the product Number: ";
            cin >> productNumber;
            cout << "Enter the quantity of the product: ";
            cin >> orderQuantity;

            int deliveryChargePerKM = 15;
            float deliveryCharge = deliveryChargePerKM * deliveryDistance;
            totalBill = orderQuantity * bookShop->prices[productNumber] + deliveryCharge;
            createDeliveryOrder(customerName, bookShop->products[productNumber], orderQuantity, totalBill, deliveryAddress, deliveryCharge, deliveryDistance);
        }
        break;

        case 4:
            displayHomeDeliveryOrders();
            break;

        case 5:
            displayAllPickupOrders(pickupRoot);
            break;
        }
    }
    while (choice != 0);

    cout << "Thank you for coming " << endl;
    
    // Clean up memory
    delete[] bookShop->products;
    delete[] bookShop->prices;
    delete bookShop;
    
    return 0;
}
