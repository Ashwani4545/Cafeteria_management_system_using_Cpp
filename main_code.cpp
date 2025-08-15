#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <limits>
#include <thread>
#include <chrono>

// Using the standard namespace to simplify code
using namespace std;

/******************************************************************************
* Data Structures                              *
******************************************************************************/

// Forward declaration of the FoodItem class
class FoodItem;

class OrderItem {
public:
    string name;
    string customerName;
    float price;
    int quantity;
    OrderItem* next;

    // Constructor to initialize an OrderItem
    OrderItem(const string& itemName, float pricePerUnit, int itemQuantity, const string& custName) {
        name = itemName;
        customerName = custName;
        price = pricePerUnit * itemQuantity;
        quantity = itemQuantity;
        next = nullptr;
    }
};

class OrderQueueNode {
public:
    OrderItem* data;
    OrderQueueNode* next;

    // Constructor to initialize an OrderQueueNode
    OrderQueueNode(OrderItem* orderData) {
        data = orderData;
        next = nullptr;
    }
};

class StackNode {
public:
    int tableNumber;
    string customerName;
    OrderItem* orderInfo;
    StackNode* next;

    // Constructor to initialize a StackNode
    StackNode(const string& custName, OrderItem* orderData) {
        tableNumber = rand() % 10 + 1; // Assign a random table number
        customerName = custName;
        orderInfo = orderData;
        next = nullptr;
    }
};

class User {
public:
    string username;
    string password;

    // Constructor for the User class
    User(const string& uname, const string& pword) {
        username = uname;
        password = pword;
    }
};

class FoodItem {
public:
    string name;
    float price;
    int quantity;
    FoodItem* next;

    // Constructor to initialize a FoodItem
    FoodItem(const string& itemName, float itemPrice, int itemQuantity) {
        name = itemName;
        price = itemPrice;
        quantity = itemQuantity;
        next = nullptr;
    }
};

/******************************************************************************
* Global Variables                                *
******************************************************************************/

User admin("admin", "123");
OrderQueueNode* front = nullptr;
OrderQueueNode* rear = nullptr;

/******************************************************************************
* Authentication check                             *
******************************************************************************/

/**
 * @brief Authenticates a user based on the provided username and password.
 *
 * @param currentUser Pointer to a User class containing the current user's credentials.
 * @return true if authentication is successful, false otherwise.
 */
bool authenticate(const User& currentUser) {
    string username, password;
    cout << "Enter username: ";
    cin >> username;
    cout << "Enter password: ";
    cin >> password;
    
    // Clear the input buffer
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    
    if (currentUser.username == username && currentUser.password == password) {
        return true;
    } else {
        cout << "Authentication failed. Invalid username or password.\n";
        return false;
    }
}

/******************************************************************************
* Food Create,Edit,Delete,Display                          *
******************************************************************************/

/**
 * @brief Adds a new food item to the menu linked list.
 *
 * @param head Pointer to the head of the FoodItem linked list.
 * @param name Name of the food item.
 * @param price Price of the food item.
 * @param quantity Quantity of the food item in stock.
 */
void addFoodItem(FoodItem** head, const string& name, float price, int quantity) {
    FoodItem* newItem = new FoodItem(name, price, quantity);
    newItem->next = *head;
    *head = newItem;
    cout << "Food item added successfully!" << endl;
}

/**
 * @brief Edits the details of a food item in the menu.
 *
 * @param head Pointer to the head of the FoodItem linked list.
 * @param oldName Name of the food item to be edited.
 */
void editFoodItem(FoodItem** head, const string& oldName) {
    FoodItem* current = *head;
    while (current != nullptr) {
        if (current->name == oldName) {
            cout << "Enter the new name for " << oldName << ": ";
            cin >> current->name;
            cout << "Enter the new quantity for " << current->name << ": ";
            cin >> current->quantity;
            cout << "Food item edited successfully!" << endl;
            return;
        }
        current = current->next;
    }
    cout << "Food item not found!" << endl;
}

/**
 * @brief Deletes a food item from the menu linked list based on its name.
 *
 * @param head Pointer to the head of the FoodItem linked list.
 * @param name Name of the food item to be deleted.
 */
void deleteFoodItem(FoodItem** head, const string& name) {
    FoodItem* current = *head;
    FoodItem* prev = nullptr;
    while (current != nullptr) {
        if (current->name == name) {
            if (prev == nullptr) {
                *head = current->next;
            } else {
                prev->next = current->next;
            }
            delete current;
            cout << "Food item deleted successfully!" << endl;
            return;
        }
        prev = current;
        current = current->next;
    }
    cout << "Food item not found!" << endl;
}

/**
 * @brief Displays the current menu with item details in a formatted table.
 *
 * @param head Pointer to the head of the FoodItem linked list.
 */
void displayMenu(FoodItem* head) {
    FoodItem* current = head;
    if (current != nullptr) {
        cout << "=================================================================\n";
        cout << "| No.    | Name                 | Price ($)  | Quantity  |\n";
        cout << "=================================================================\n";
    } else {
        cout << "No items available\n\n";
        return;
    }

    int itemNumber = 1;
    while (current != nullptr) {
        cout.precision(2);
        cout << "| " << left << setw(6) << itemNumber << "| " << left << setw(20) << current->name
             << " | $" << right << setw(8) << fixed << current->price << " | " << right << setw(9) << current->quantity << " |\n";
        current = current->next;
        itemNumber++;
    }
    cout << "=================================================================\n";
}

/******************************************************************************
* Order Create,summary                              *
******************************************************************************/

/**
 * @brief Creates a new OrderItem object with the given parameters.
 *
 * @param name Name of the ordered item.
 * @param pricePerUnit Price per unit of the ordered item.
 * @param quantity Quantity of the ordered item.
 * @param customerName Name of the customer placing the order.
 * @return Pointer to the newly created OrderItem object.
 */
OrderItem* createOrderItem(const string& name, float pricePerUnit, int quantity, const string& customerName) {
    return new OrderItem(name, pricePerUnit, quantity, customerName);
}

/**
 * @brief Places an order for a specified quantity of a food item.
 *
 * @param menu Pointer to the head of the FoodItem linked list representing the menu.
 * @param order Pointer to the head of the OrderItem linked list representing orders.
 * @param name Name of the food item to be ordered.
 * @param quantity Quantity of the food item to be ordered.
 * @param customerName Name of the customer placing the order.
 * @return true if the order is successfully placed, false otherwise.
 */
bool placeOrder(FoodItem** menu, OrderItem** order, const string& name, int quantity, const string& customerName) {
    FoodItem* current = *menu;
    while (current != nullptr) {
        if (current->name == name) {
            if (current->quantity >= quantity) {
                OrderItem* newOrderItem = createOrderItem(name, current->price, quantity, customerName);
                newOrderItem->next = *order;
                *order = newOrderItem;

                current->quantity -= quantity;

                cout << "Order placed successfully for " << customerName << "!" << endl;
                return true;
            } else {
                cout << "Insufficient quantity in stock!" << endl;
                return false;
            }
        }
        current = current->next;
    }
    cout << "Food item not found!" << endl;
    return false;
}

/**
 * @brief Displays a summary of the orders, including customer names, item names, prices, and quantities.
 *
 * @param order Pointer to the head of the OrderItem linked list representing orders.
 */
void displayOrderSummary(OrderItem* order) {
    cout << "======================================================================================\n";
    cout << "|                      O r d e r   S u m m a r y                     |\n";
    cout << "======================================================================================\n";

    if (order == nullptr) {
        cout << "|                      No Order items found!                        |\n";
    } else {
        cout << "| " << left << setw(23) << "Customer Name" << " | " << left << setw(32) << "Item Name"
             << " | " << left << setw(10) << "Price ($)" << " | " << left << setw(8) << "Quantity" << " |\n";
        cout << "------------------------------------------------------------------------------------\n";

        OrderItem* current = order;
        while (current != nullptr) {
            cout.precision(2);
            cout << "| " << left << setw(23) << current->customerName << " | " << left << setw(32) << current->name
                 << " | $" << right << setw(9) << fixed << current->price << " | " << right << setw(8) << current->quantity << " |\n";
            current = current->next;
        }
    }
    cout << "======================================================================================\n";
}

void showtotal(OrderItem* order) {
    cout << "Total Sale: ";
    OrderItem* current = order;
    double total = 0.0;
    while (current != nullptr) {
        total += current->price;
        current = current->next;
    }

    cout.precision(2);
    cout << "$" << fixed << total << endl;
}

float getPriceByName(FoodItem* menu, const string& name) {
    FoodItem* current = menu;
    while (current != nullptr) {
        if (current->name == name) {
            return current->price;
        }
        current = current->next;
    }
    return 0.0;
}

/******************************************************************************
* File Operation                                     *
******************************************************************************/

/**
 * @brief Loads the menu from the "menu.txt" file into a linked list.
 *
 * @return Pointer to the head of the loaded FoodItem linked list.
 */
FoodItem* loadMenuFromFile() {
    FoodItem* head = nullptr;
    ifstream file("menu.txt");
    if (file.is_open()) {
        string name;
        float price;
        int quantity;
        while (file >> name >> price >> quantity) {
            FoodItem* newItem = new FoodItem(name, price, quantity);
            newItem->next = head;
            head = newItem;
        }
        file.close();
    } else {
        cout << "Menu file not found. Starting with an empty menu." << endl;
    }
    return head;
}

/**
 * @brief Saves the current menu to the "menu.txt" file.
 *
 * @param head Pointer to the head of the FoodItem linked list.
 */
void saveMenuToFile(FoodItem* head) {
    ofstream file("menu.txt");
    if (file.is_open()) {
        FoodItem* current = head;
        while (current != nullptr) {
            file.precision(2);
            file << current->name << " " << fixed << current->price << " " << current->quantity << endl;
            current = current->next;
        }
        file.close();
    } else {
        cout << "Error: Unable to save menu items.\n";
    }
}

/**
 * @brief Deletes a food item from the menu file.
 *
 * @param itemName Name of the food item to be deleted.
 */
void deleteItemFromFile(const string& itemName) {
    ifstream file("menu.txt");
    if (!file.is_open()) {
        cout << "Menu file not found.\n";
        return;
    }

    ofstream tempFile("temp_menu.txt");
    if (!tempFile.is_open()) {
        cout << "Error: Unable to create temporary file.\n";
        file.close();
        return;
    }

    string name;
    float price;
    int quantity;
    bool itemFound = false;

    // Read items from the original file, exclude the item to be deleted
    while (file >> name >> price >> quantity) {
        if (name == itemName) {
            itemFound = true;
            continue;
        }
        tempFile.precision(2);
        tempFile << name << " " << fixed << price << " " << quantity << endl;
    }

    file.close();
    tempFile.close();

    remove("menu.txt");
    rename("temp_menu.txt", "menu.txt");

    if (itemFound) {
        cout << "Item \"" << itemName << "\" deleted from the menu." << endl;
    } else {
        cout << "Item \"" << itemName << "\" not found in the menu." << endl;
    }
}

/******************************************************************************
* Stack Operation                                    *
******************************************************************************/

/**
 * @brief Pushes an order onto the stack.
 *
 * @param top Pointer to the Stack.
 * @param customerName The customer's name.
 * @param orderInfo Pointer to the OrderItem associated with the table.
 */
void push(StackNode** top, const string& customerName, OrderItem* orderInfo) {
    StackNode* newNode = new StackNode(customerName, orderInfo);
    if (newNode != nullptr) {
        newNode->next = *top;
        *top = newNode;
    }
}

/**
 * @brief Pops a node from the stack.
 *
 * @param top Pointer to the top of the Stack.
 * @return Pointer to the popped StackNode.
 */
StackNode* pop(StackNode** top) {
    if (*top == nullptr) {
        cout << "Stack is empty.\n";
        return nullptr;
    }

    StackNode* temp = *top;
    *top = (*top)->next;
    delete temp;
    return temp;
}

/**
 * @brief Displays the current stack of orders.
 *
 * @param top Pointer to the top of the Stack.
 */
void displayStack(StackNode* top) {
    if (top != nullptr) {
        cout << "\n=================================================\n";
        cout << "| " << left << setw(15) << "Table Number" << " | " << left << setw(15) << "Customer Name" << " |\n";
        cout << "==================================================\n";

        while (top != nullptr) {
            cout << "| " << left << setw(15) << top->tableNumber << " | " << left << setw(15) << top->customerName << " |\n";
            top = top->next;
        }
        cout << "==================================================\n";
    } else {
        cout << "=================================================\n";
        cout << "                        No Data In stack           \n";
        cout << "=================================================\n";
    }
}

/******************************************************************************
* Queue Operation                                    *
******************************************************************************/

/**
 * @brief Checks if the order queue is empty.
 *
 * @param front Pointer to the front of the OrderQueue.
 * @return true if the order queue is empty, false otherwise.
 */
bool isOrderQueueEmpty(OrderQueueNode** front) {
    return *front == nullptr;
}

/**
 * @brief Enqueues an order item into the order queue.
 *
 * @param front Pointer to the front of the OrderQueue.
 * @param rear Pointer to the rear of the OrderQueue.
 * @param data Pointer to the OrderItem data to be enqueued.
 */
void enqueueOrder(OrderQueueNode** front, OrderQueueNode** rear, OrderItem* data) {
    OrderQueueNode* newNode = new OrderQueueNode(data);
    if (newNode != nullptr) {
        if (*front == nullptr) {
            *front = *rear = newNode;
        } else {
            (*rear)->next = newNode;
            *rear = newNode;
        }
    }
}

/**
 * @brief Dequeues an order from the queue and simulates processing.
 *
 * @param front Pointer to the front of the OrderQueue.
 * @return Pointer to the dequeued node.
 */
OrderQueueNode* dequeueOrder(OrderQueueNode** front) {
    if (*front == nullptr) {
        cout << "Order Queue is empty. No orders to process.\n";
        return nullptr;
    }

    OrderQueueNode* temp = *front;
    *front = (*front)->next;

    cout << "\n=============================================================\n";
    cout << "Processing order: " << temp->data->name << " - Quantity: " << temp->data->quantity << " - Customer: " << temp->data->customerName << endl;
    cout << "Loading";
    
    // Simulate loading with a delay
    for (int i = 0; i < 25; ++i) {
        cout << ".";
        cout.flush();
        this_thread::sleep_for(chrono::milliseconds(50));
    }
    cout << "\n";

    cout << "Order processed: " << temp->data->name << " - Quantity: " << temp->data->quantity << " - Customer: " << temp->data->customerName << endl;

    delete temp->data;
    delete temp;

    return temp;
}

/**
 * @brief Displays the current order queue with order details.
 *
 * @param front Pointer to the front of the OrderQueue.
 */
void displayOrderQueue(OrderQueueNode** front) {
    if (*front != nullptr) {
        cout << "=========================================================================================================\n";
        cout << "| S.No. | Customer Name        | Item Name                    | Quantity   | Price              |\n";
        cout << "=========================================================================================================\n";

        OrderQueueNode* current = *front;
        int serialNumber = 1;
        while (current != nullptr) {
            cout.precision(2);
            cout << "| " << left << setw(5) << serialNumber << " | " << left << setw(20) << current->data->customerName
                 << " | " << left << setw(30) << current->data->name << " | " << left << setw(10)
                 << current->data->quantity << " | $" << right << setw(18) << fixed << current->data->price << " |\n";
            current = current->next;
            serialNumber++;
        }
        cout << "=========================================================================================================\n";
    } else {
        cout << "=========================================================================================================\n";
        cout << " No Order queue\n";
        cout << "=========================================================================================================\n";
    }
}

/******************************************************************************
* Free Memory                                        *
******************************************************************************/

/**
 * @brief Frees the memory allocated for the FoodItem and OrderItem linked lists.
 *
 * @param menu Pointer to the head of the FoodItem linked list.
 * @param order Pointer to the head of the OrderItem linked list.
 */
void freeMenuAndOrder(FoodItem* menu, OrderItem* order) {
    while (menu != nullptr) {
        FoodItem* tempMenu = menu;
        menu = menu->next;
        delete tempMenu;
    }

    while (order != nullptr) {
        OrderItem* tempOrder = order;
        order = order->next;
        delete tempOrder;
    }
}

// Function prototypes
void adminMenu(FoodItem** menu, OrderItem** order, StackNode** top);
void mainMenu(FoodItem** menu, OrderItem** order, StackNode** top);

/**
 * @brief Displays the admin menu and handles user choices.
 *
 * @param menu Pointer to the head of the FoodItem linked list.
 * @param order Pointer to the head of the OrderItem linked list.
 * @param top Pointer to the top of the Stack.
 */
void adminMenu(FoodItem** menu, OrderItem** order, StackNode** top) {
    int choice;
    string itemName, editItemName, customerName;
    float itemPrice;
    int itemQuantity;

    do {
        cout << "\nCafeteria Management System (Admin Menu)\n";
        cout << "1. Add Food Item\n";
        cout << "2. Edit Food Item\n";
        cout << "3. Delete Food Item\n";
        cout << "4. Place Order\n";
        cout << "5. Display Menu\n";
        cout << "6. Display Order Summary\n";
        cout << "7. Display Order Stack\n";
        cout << "8. Display Order Queue\n";
        cout << "9. Process one Order\n";
        cout << "10. Exit Admin Menu\n";
        cout << "Enter your choice: ";
        cin >> choice;

        // Clear the input buffer
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice) {
            case 1:
                cout << "Enter item name: ";
                cin >> itemName;
                cout << "Enter item price: ";
                cin >> itemPrice;
                cout << "Enter item quantity: ";
                cin >> itemQuantity;
                addFoodItem(menu, itemName, itemPrice, itemQuantity);
                break;
            case 2:
                cout << "Enter the name of the item to edit: ";
                cin >> editItemName;
                editFoodItem(menu, editItemName);
                break;
            case 3:
                cout << "Enter item name to delete: ";
                cin >> itemName;
                deleteItemFromFile(itemName);
                deleteFoodItem(menu, itemName);
                break;
            case 4:
                cout << "Enter customer's name: ";
                cin >> customerName;
                cout << "Enter item name to order: ";
                cin >> itemName;
                cout << "Enter quantity to order: ";
                cin >> itemQuantity;
                if (placeOrder(menu, order, itemName, itemQuantity, customerName)) {
                    itemPrice = getPriceByName(*menu, itemName);
                    OrderItem* newOrderItem = createOrderItem(itemName, itemPrice, itemQuantity, customerName);
                    enqueueOrder(&front, &rear, newOrderItem);
                    push(top, customerName, newOrderItem);
                }
                break;
            case 5:
                displayMenu(*menu);
                break;
            case 6:
                displayOrderSummary(*order);
                showtotal(*order);
                break;
            case 7:
                displayStack(*top);
                break;
            case 8:
                displayOrderQueue(&front);
                break;
            case 9:
                dequeueOrder(&front);
                break;
            case 10:
                saveMenuToFile(*menu);
                return;
            default:
                cout << "Invalid choice! Please enter a valid option.\n";
        }
    } while (true);
}

/**
 * @brief Displays the main menu and handles user choices.
 *
 * @param menu Pointer to the head of the FoodItem linked list.
 * @param order Pointer to the head of the OrderItem linked list.
 * @param top Pointer to the top of the Stack.
 */
void mainMenu(FoodItem** menu, OrderItem** order, StackNode** top) {
    int choice;
    string itemName, customerName;
    int itemQuantity;
    bool isAuthenticated = false;

    while (true) {
        cout << "\nWelcome to Cafeteria Management System\n";
        cout << "1. Display Menu\n";
        cout << "2. Place Order\n";
        cout << "3. Display Order Queue\n";
        cout << "4. Admin Login\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        // Clear the input buffer
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice) {
            case 1:
                displayMenu(*menu);
                break;
            case 2:
                cout << "Enter your name: ";
                cin >> customerName;
                cout << "Enter item name to order: ";
                cin >> itemName;
                cout << "Enter quantity to order: ";
                cin >> itemQuantity;
                if (placeOrder(menu, order, itemName, itemQuantity, customerName)) {
                    float itemPrice = getPriceByName(*menu, itemName);
                    OrderItem* newOrderItem = createOrderItem(itemName, itemPrice, itemQuantity, customerName);
                    enqueueOrder(&front, &rear, newOrderItem);
                    push(top, customerName, newOrderItem);
                }
                break;
            case 3:
                displayOrderQueue(&front);
                break;
            case 4:
                isAuthenticated = authenticate(admin);
                if (isAuthenticated) {
                    adminMenu(menu, order, top);
                }
                break;
            case 5:
                // Save the menu to a file before exiting
                saveMenuToFile(*menu);
                // Free all dynamically allocated memory
                freeMenuAndOrder(*menu, *order);
                cout << "\nThank you for using Cafeteria Management System!\n";
                return;
            default:
                cout << "Invalid choice.\n";
        }
    }
}

int main() {
    FoodItem* menu = loadMenuFromFile();
    OrderItem* order = nullptr;
    StackNode* top = nullptr;

    mainMenu(&menu, &order, &top);
    
    return 0;
}
