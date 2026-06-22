#include <stdio.h>
#include <string.h>

#define MAX_ITEMS 10
#define MAX_ORDERS 5

struct MenuItem {
    int id;
    char name[30];
    float price;
};

struct Order {
    int itemId;
    int quantity;
};

struct MenuItem menu[MAX_ITEMS];
struct Order orders[MAX_ORDERS];
int menuCount = 0;
int orderCount = 0;

void welcomeScreen() {
    printf("  Welcome to Carteia Restaurant\n");
}

void addMenuItem() {
    if (menuCount >= MAX_ITEMS) {
        printf("Menu is full!\n");
        return;
    }

    printf("Enter Item Name: ");
    scanf("%29s", menu[menuCount].name);  // safer input
    printf("Enter Price: ");
    scanf("%f", &menu[menuCount].price);
    menu[menuCount].id = menuCount + 1;

    printf("Item Added: %s - ₹%.2f\n", menu[menuCount].name, menu[menuCount].price);
    menuCount++;
}

void displayMenu() {
    if (menuCount == 0) {
        printf("Menu is empty!\n");
        return;
    }
    printf("--- Menu ---\n");
    for (int i = 0; i < menuCount; i++) {
        printf("%d. %s - ₹%.2f\n", menu[i].id, menu[i].name, menu[i].price);
    }
    printf("-------------\n");
}

void placeOrder() {
    if (orderCount >= MAX_ORDERS) {
        printf("Order limit reached!\n");
        return;
    }

    if (menuCount == 0) {
        printf("No items available in the menu!\n");
        return;
    }

    displayMenu();
    printf("Enter Item ID to order: ");
    scanf("%d", &orders[orderCount].itemId);

    if (orders[orderCount].itemId < 1 || orders[orderCount].itemId > menuCount) {
        printf("Invalid Item ID!\n");
        return;
    }

    printf("Enter Quantity: ");
    scanf("%d", &orders[orderCount].quantity);

    if (orders[orderCount].quantity <= 0) {
        printf("Invalid quantity!\n");
        return;
    }

    printf("Order placed for %d x %s\n",
           orders[orderCount].quantity,
           menu[orders[orderCount].itemId - 1].name);

    orderCount++;
}

void viewOrders() {
    if (orderCount == 0) {
        printf("No orders placed yet!\n");
        return;
    }

    float total = 0;
    printf("--- Orders ---\n");
    for (int i = 0; i < orderCount; i++) {
        int id = orders[i].itemId - 1;
        float price = menu[id].price * orders[i].quantity;
        printf("%d x %s - ₹%.2f\n", orders[i].quantity, menu[id].name, price);
        total += price;
    }
    printf("Total: ₹%.2f\n", total);
    printf("--------------\n");
}

int main() {
    int choice;
    welcomeScreen();

    do {
        printf("\nMenu:\n");
        printf("1. Add Menu Item\n");
        printf("2. Display Menu\n");
        printf("3. Place Order\n");
        printf("4. View Orders\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addMenuItem(); break;
            case 2: displayMenu(); break;
            case 3: placeOrder(); break;
            case 4: viewOrders(); break;
            case 5: printf("Exiting...\n"); break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 5);

    return 0;  
}
