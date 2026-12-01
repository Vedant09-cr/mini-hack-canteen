

#include <stdio.h>
#include "canteen.h"

void displayWelcome(void) {
    printf("\n===========================================\n");
    printf("       SMART CANTEEN BILLING SYSTEM        \n");
    printf("===========================================\n");
    printf("Note: 10%% discount on orders above Rs. 500!\n");
}

void displayMenu(const FoodItem menu[], int n) {
    int i;
    printf("\n-------------- CANTEEN MENU --------------\n");
    printf("%-8s %-22s %10s\n", "Code", "Item Name", "Price(Rs)");
    printf("------------------------------------------\n");

    for (i = 0; i < n; i++) {
        printf("%-8d %-22s %10.2f\n",
               menu[i].id, menu[i].name, menu[i].price);
    }
    printf("------------------------------------------\n");
}

void printBill(const FoodItem menu[], int n, float subtotal, float discount,
               int isFinal, int billNo, PaymentMode payMode) {
    int i;
    int empty = 1;

    for (i = 0; i < n; i++) {
        if (menu[i].qty > 0) {
            empty = 0;
            break;
        }
    }

    if (empty == 1) {
        printf("\nNo items ordered yet.\n");
        return;
    }

    float net = subtotal - discount;
    float gst = net * 0.05f;
    float total = net + gst;

    if (isFinal == 1) {
        printf("\n============== FINAL RECEIPT ==============\n");
        printf("Bill No   : %d\n", billNo);

        switch (payMode) {
            case CASH:
                printf("Paid By   : Cash\n");
                break;
            case UPI:
                printf("Paid By   : UPI\n");
                break;
            case CARD:
                printf("Paid By   : Card\n");
                break;
            default:
                printf("Paid By   : Cash\n");
                break;
        }
        printf("-------------------------------------------\n");
    } else {
        printf("\n============== CURRENT BILL ===============\n");
    }

    printf("%-6s %-20s %-5s %9s\n", "Code", "Item", "Qty", "Amount");
    printf("-------------------------------------------\n");

    for (i = 0; i < n; i++) {
        if (menu[i].qty > 0) {
            float amt = menu[i].price * menu[i].qty;
            printf("%-6d %-20s %-5d %9.2f\n",
                   menu[i].id, menu[i].name, menu[i].qty, amt);
        }
    }

    printf("-------------------------------------------\n");
    printf("%-28s Rs. %8.2f\n", "Subtotal:", subtotal);
    printf("%-28s Rs. %8.2f\n", "Discount (10% > 500):", discount);
    printf("%-28s Rs. %8.2f\n", "GST (5%):", gst);
    printf("===========================================\n");
    printf("%-28s Rs. %8.2f\n", "Total Payable:", total);
    printf("===========================================\n");

    if (isFinal == 1) {
        printf("Thank you! Please collect your order.\n");
    }
}

void displayExit(void) {
    printf("\nThank you for using Smart Canteen! Bye!\n\n");
}
