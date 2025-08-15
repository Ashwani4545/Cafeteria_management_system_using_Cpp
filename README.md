Cafeteria Management System
This is a console-based cafeteria management system written in C. The application is designed to manage a food menu, process customer orders using a queue, and maintain a log of orders using a stack. The system is split into two main user roles: a customer-facing interface and an administrator-only menu.

🛠️ How to Compile
To compile this project, you need a C compiler. Since the code uses functions like system("cls") for clearing the screen, it is best suited for a Windows environment.

You can compile the application using gcc:

gcc cafeteria_management.c -o cafeteria_management.exe

This command will create an executable file named cafeteria_management.exe.

🚀 How to Run
After compiling, you can run the executable from your terminal.

./cafeteria_management.exe

The program will greet you with a welcome message and present the main menu.

✨ Features
The system offers a menu-driven interface with different functionalities for customers and administrators.

Customer Menu
Display Menu: Shows a list of all available food items, their prices, and current stock quantities.

Place Order: Allows a customer to order items from the menu, specifying the quantity. The order is added to a queue for processing.

Display Order Queue: Shows a list of all orders waiting to be processed.

Admin Login: Provides access to the administrative functions.

Exit: Closes the application.

Administrator Menu
The administrator menu is accessible after a successful login. The default credentials are:

Username: admin

Password: 123

The admin can perform the following actions:

Add Food Item: Add new food items to the menu, including name, price, and initial quantity.

Edit Food Item: Modify the name or quantity of an existing food item.

Delete Food Item: Remove a food item from the menu.

Place Order: Place an order on behalf of a customer, similar to the customer menu.

Display Menu: View the full menu.

Display Order Summary: View a summary of all placed orders. This functionality seems to be using a linked list to store the orders.

Display Stack: This displays a stack of orders, which logs the orders as they are placed.

Display Order Queue: This shows the queue of orders waiting to be processed by the kitchen.

Process one Order: Dequeues the next order from the queue and simulates its processing with a loading animation.

Exit: Logs out of the admin menu and returns to the main customer menu.

💾 Data Persistence
The menu data is saved to and loaded from a file named menu.txt. The application automatically handles the creation of this file if it doesn't exist and saves the current menu state upon exiting the admin section. Orders are not saved to a file and are reset upon program restart.