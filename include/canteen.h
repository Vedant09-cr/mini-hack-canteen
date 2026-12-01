
typedef struct {
    int id;
    char name[50];
    float price;
    int qty;
} FoodItem;


typedef enum {
    CASH = 1,
    UPI,
    CARD
} PaymentMode;


void displayWelcome(void);
void displayMenu(const FoodItem menu[], int n);
void printBill(const FoodItem menu[], int n, float subtotal, float discount,
               int isFinal, int billNo, PaymentMode payMode);
void displayExit(void);


float calculateSubtotal(const FoodItem menu[], int n);
float calculateDiscount(float subtotal);
void sortMenuByPrice(FoodItem *menu, int n);
void takeOrders(FoodItem *menu, int n);


