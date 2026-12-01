// Student 2 (Pratiti Joshi) - Order & Calculation Logic / Backend
// Functions: calculateSubtotal, calculateDiscount, sortMenuByPrice, takeOrders

#include <stdio.h>
#include "canteen.h"

float calculateSubtotal(const FoodItem menu[], int n) {
    float sub = 0.0f;
    int i;

    for (i = 0; i < n; i++) {
        sub += menu[i].price * menu[i].qty;
    }

    return sub;
}

// Ternary operator for 10% discount when subtotal > 500.0
float calculateDiscount(float subtotal) {
    return (subtotal > 500.0f) ? (subtotal * 0.10f) : 0.0f;
}

// Bubble sort using structure assignment
void sortMenuByPrice(FoodItem *menu, int n) {
    int i, j;
    FoodItem temp;

    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - 1 - i; j++) {
            if (menu[j].price > menu[j + 1].price) {
                temp = menu[j];
                menu[j] = menu[j + 1];
                menu[j + 1] = temp;
            }
        }
    }
}

void takeOrders(FoodItem *menu, int n) {
    int code, qty, i, found;
    char ch;

    displayMenu(menu, n);

    do {
        printf("\nEnter item code (0 to go back): ");
        if (scanf("%d", &code) != 1) {
            while (getchar() != '\n');
            printf("Please enter a valid number.\n");
            ch = 'y';
            continue;
        }

        if (code == 0) {
            break;
        }

        // Linear search for item code
        found = -1;
        for (i = 0; i < n; i++) {
            if ((menu + i)->id == code) {
                found = i;
                break;
            }
        }

        if (found == -1) {
            printf("Item code %d not found! Try again.\n", code);
            ch = 'y';
            continue;
        }

        // Pointer to the selected FoodItem structure
        FoodItem *item = &menu[found];

        printf("Enter quantity for %s: ", item->name);
        if (scanf("%d", &qty) != 1) {
            while (getchar() != '\n');
            printf("Invalid quantity!\n");
            ch = 'y';
            continue;
        }

        if (qty <= 0) {
            printf("Quantity should be at least 1.\n");
            ch = 'y';
            continue;
        }

        item->qty += qty;
        printf("Added %d x %s to order.\n", qty, item->name);

        printf("Add more items? (y/n): ");
        scanf(" %c", &ch);
    } while (ch == 'y' || ch == 'Y');
}
