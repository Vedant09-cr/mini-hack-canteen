// Student 3 (Parikshit Rahtore) - Main Control & Data Setup
// Function: main

#include <stdio.h>
#include <stdlib.h>
#include "canteen.h"

int main(void) {
    FoodItem defaultMenu[8] = {
        {101, "Samosa (2 pcs)", 30.0f, 0},
        {102, "Veg Sandwich",   60.0f, 0},
        {103, "Masala Dosa",    80.0f, 0},
        {104, "Paneer Roll",   110.0f, 0},
        {105, "Veg Biryani",   140.0f, 0},
        {106, "Chole Bhature", 120.0f, 0},
        {107, "Cold Coffee",    60.0f, 0},
        {108, "Masala Chai",    20.0f, 0}
    };
    int size = 8;

    // Dynamic memory allocation for array of structures
    FoodItem *menu = malloc(size * sizeof(FoodItem));
    if (menu == NULL) {
        printf("Memory allocation failed.\n");
        return 1;
    }

    int i;
    for (i = 0; i < size; i++) {
        menu[i] = defaultMenu[i];
    }

    int running = 1;
    int choice, payInput;
    PaymentMode payMode;
    int billNo = 1001;

    displayWelcome();

    while (running == 1) {
        printf("\n--- MAIN MENU ---\n");
        printf("1. View Menu\n");
        printf("2. Sort Menu by Price\n");
        printf("3. Order Food\n");
        printf("4. View Current Bill\n");
        printf("5. Print Final Bill\n");
        printf("6. Exit\n");
        printf("Enter choice: ");

        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            printf("Invalid input! Enter 1 to 6.\n");
            continue;
        }

        switch (choice) {
            case 1:
                displayMenu(menu, size);
                break;

            case 2:
                sortMenuByPrice(menu, size);
                printf("\nMenu sorted by price (low to high):\n");
                displayMenu(menu, size);
                break;

            case 3:
                takeOrders(menu, size);
                break;

            case 4: {
                float sub = calculateSubtotal(menu, size);
                float disc = calculateDiscount(sub);
                printBill(menu, size, sub, disc, 0, 0, CASH);
                break;
            }

            case 5: {
                float sub = calculateSubtotal(menu, size);
                if (sub == 0) {
                    printf("\nCart is empty! Order something first.\n");
                    break;
                }

                float disc = calculateDiscount(sub);

                printf("\nSelect Payment Mode:\n");
                printf("1. Cash\n2. UPI\n3. Card\n");
                printf("Choice: ");
                if (scanf("%d", &payInput) != 1 || payInput < 1 || payInput > 3) {
                    while (getchar() != '\n');
                    payInput = 1;
                }
                payMode = (PaymentMode)payInput;

                printBill(menu, size, sub, disc, 1, billNo, payMode);
                billNo++;

                // Reset quantities for next customer
                for (i = 0; i < size; i++) {
                    menu[i].qty = 0;
                }
                break;
            }

            case 6:
                displayExit();
                running = 0;
                break;

            default:
                printf("Wrong choice! Please select 1 to 6.\n");
                break;
        }
    }

    free(menu);
    return 0;
}
