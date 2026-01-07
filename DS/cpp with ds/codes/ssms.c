#include <stdio.h>
#include <string.h>

struct Customer {
    char name[50];
    char mobileno[100];
};

struct Item {
    char itemName[50];
    int price;
};

void printLine() {
    printf("\n ============================================================================= \n");
}

void displayMenu(struct Item items[], int numItems) {
    printf("\n          _______________________________________ SPORTS ITEMS  _______________________________________\n\n");
    for (int i = 0; i < numItems; ++i) {
        printf(" %2d) %-40s - %5drs", i + 1, items[i].itemName, items[i].price);
        if ((i + 1) % 2 == 0 || i == numItems - 1) {
            printf("\n");
        }
    }
    printf(" ++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++\n");
}

void displayCustomerInfo(struct Customer customer) {
    printf("\n CUSTOMER INFORMATION :\n ");
    printf("\n Customer Name: %s", customer.name);
    printf("\n Customer Mobile NO: %s", customer.mobileno);
    printf("\n ******************************************************************************* \n\n");
}

void printOverallBill(struct Item items[], int itemCounts[], int numItems, struct Customer customer) {
    printLine();
    printf("\n FINAL BILL\n");
    displayCustomerInfo(customer);
    printLine();
    printf("  Item                                 Quantity    Price    Total\n");
    printLine();
    int totalBill = 0;
    for (int i = 0; i < numItems; ++i) {
        if (itemCounts[i] > 0) {
            int total = items[i].price * itemCounts[i];
            printf("  %-35s %6d    %5d    %6d\n", items[i].itemName, itemCounts[i], items[i].price, total);
            totalBill += total;
        }
    }
    printLine();
    printf("\n Total Bill Amount: %d\n", totalBill);
    printLine();
    printf("\nThank you!!!! Do visit again\n");
}

int main() {
    struct Item items[30] = {
        {"MRF cricket kit", 6000}, {"swimming kit", 1000}, {"all bicycles", 8000},
        {"carrom game", 1000}, {"badminton", 350}, {"skating shoes", 1400},
        {"cricket bat", 1200}, {"football", 900}, {"cricket ball (5 pcs)", 500},
        {"volleyball", 600}, {"basketball", 700}, {"sport shoes", 600},
        {"sport t-shirt", 400}, {"track pant", 500}, {"sport carry bag", 1000},
        {"yoga mat", 300}, {"all dumbbells", 800}, {"skateboard", 1500},
        {"bowling kit (pins, bowls)", 3000}, {"skipping rope", 200}, {"indoor games", 400},
        {"shooting gun kit", 1000}, {"boxing gloves", 500}, {"golf kit", 2000},
        {"safety helmet and water bottle combo", 500}, {"ice skate and skating shoes", 6000},
        {"volleyball net", 600}, {"table tennis", 10000}, {"pool", 9000}, {"gym running track machine", 25000}
    };

    struct Customer customer;
    int itemCounts[30] = {0};
    int choice, quantity;

    printf("\t      ***************WELCOME TO DECATHLON SPORTS************** \n");
    printf("\t\t\tDUMAS ROAD, SURAT, PINCODE-395006.\n");
    printf("\t\t\tMOBILE-+91-7046053000\n");

    displayMenu(items, 30);

    printf("\n\n");
    printf("Enter Customer Name: ");
    scanf("%s", customer.name);

    printf("Enter Customer Mobile NO: ");
    scanf("%s", customer.mobileno);

    displayCustomerInfo(customer);

    while (1) {
        printf("\nEnter the number of item (1-30, 31 to exit): ");
        scanf("%d", &choice);

        if (choice == 31) {
            printOverallBill(items, itemCounts, 30, customer);
            break;
        }

        if (choice < 1 || choice > 30) {
            printf("Invalid choice. Please enter a number between 1 and 30.\n");
            continue;
        }

        printf("\nEnter the Quantity of items: ");
        scanf("%d", &quantity);

        itemCounts[choice - 1] += quantity;
    }

    return 0;
}