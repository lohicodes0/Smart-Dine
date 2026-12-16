#include <stdio.h>
#include <string.h>

#define MAX 50

// CUSTOMER STRUCTURE
struct Customer
{
    char name[30];
    char phone[15];
    char address[50];
};

// RESTAURANT STRUCTURE
struct Restaurant
{
    int id;
    char name[40];
    char location[40];
    char type[30];
};

// FOOD STRUCTURE
struct Food
{
    int id;
    char name[30];
    float price;
};

// GLOBAL VARIABLES
struct Customer c;
struct Restaurant r[3] =
{
    {1, "Spicy Hub", "Guntur", "Family Restaurant"},
    {2, "Food Court", "Perecherla", "Fast Food"},
    {3, "Royal Dine", "Guntur", "Multi Cuisine"}
};

struct Food f[5] =
{
    {1, "Veg Biryani", 120},
    {2, "Chicken Biryani", 180},
    {3, "Pizza", 150},
    {4, "Burger", 100},
    {5, "Ice Cream", 60}
};

int tables[3] = {5, 3, 4};
int reserved[3] = {0, 0, 0};

float total = 0;
int orderCount = 0;

// FUNCTION DECLARATIONS
void customerDetails();
void nearbyRestaurants();
void restaurantDetails();
void availableTables();
void reservation();
void foodMenu();
void payment();
void feedback();

int main()
{
    int choice;

    printf("\n================================");
    printf("\n       SMART DINE SYSTEM");
    printf("\n================================");

    do
    {
        printf("\n\n========== MAIN MENU ==========");
        printf("\n1. Customer Details");
        printf("\n2. Nearby Restaurants");
        printf("\n3. Restaurant Details");
        printf("\n4. Available Tables");
        printf("\n5. Table Reservation");
        printf("\n6. Food Menu and Prices");
        printf("\n7. Payment");
        printf("\n8. Customer Feedback");
        printf("\n9. Exit");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                customerDetails();
                break;

            case 2:
                nearbyRestaurants();
                break;

            case 3:
                restaurantDetails();
                break;

            case 4:
                availableTables();
                break;

            case 5:
                reservation();
                break;

            case 6:
                foodMenu();
                break;

            case 7:
                payment();
                break;

            case 8:
                feedback();
                break;

            case 9:
                printf("\nThank you for using Smart Dine!");
                break;

            default:
                printf("\nInvalid choice!");
        }

    } while(choice != 9);

    return 0;
}

// 1. CUSTOMER DETAILS
void customerDetails()
{
    printf("\n--- CUSTOMER DETAILS ---");

    printf("\nEnter Customer Name: ");
    scanf(" %29[^\n]", c.name);

    printf("Enter Phone Number: ");
    scanf("%14s", c.phone);

    printf("Enter Address: ");
    scanf(" %49[^\n]", c.address);

    printf("\nCustomer Details Saved Successfully!");
}

// 2. NEARBY RESTAURANTS
void nearbyRestaurants()
{
    int i;

    printf("\n--- NEARBY RESTAURANTS ---");

    for(i = 0; i < 3; i++)
    {
        printf("\n%d. %s - %s",
        r[i].id, r[i].name, r[i].location);
    }
}

// 3. RESTAURANT DETAILS
void restaurantDetails()
{
    int i;

    printf("\n--- RESTAURANT DETAILS ---");

    for(i = 0; i < 3; i++)
    {
        printf("\n\nRestaurant ID: %d", r[i].id);
        printf("\nName: %s", r[i].name);
        printf("\nLocation: %s", r[i].location);
        printf("\nType: %s", r[i].type);
    }
}

// 4. AVAILABLE TABLES
void availableTables()
{
    int i;

    printf("\n--- TABLE AVAILABILITY ---");

    for(i = 0; i < 3; i++)
    {
        printf("\n%s", r[i].name);
        printf("\nAvailable Tables: %d",
        tables[i] - reserved[i]);
    }
}

// 5. TABLE RESERVATION
void reservation()
{
    int id, number;

    printf("\n--- TABLE RESERVATION ---");

    printf("\nEnter Restaurant ID (1-3): ");
    scanf("%d", &id);

    if(id < 1 || id > 3)
    {
        printf("\nInvalid Restaurant ID!");
        return;
    }

    printf("Enter Number of Tables: ");
    scanf("%d", &number);

    if(number <= 0)
    {
        printf("\nInvalid table quantity!");
    }
    else if(number <= tables[id-1] - reserved[id-1])
    {
        reserved[id-1] += number;

        printf("\nReservation Successful!");
        printf("\nReservation Status: CONFIRMED");
    }
    else
    {
        printf("\nTables are not available!");
        printf("\nReservation Status: FAILED");
    }
}

// 6. FOOD MENU AND PRICES
void foodMenu()
{
    int choice, quantity, i;

    printf("\n--- FOOD MENU ---");

    for(i = 0; i < 5; i++)
    {
        printf("\n%d. %s - Rs. %.2f",
        f[i].id, f[i].name, f[i].price);
    }

    printf("\nEnter Food ID: ");
    scanf("%d", &choice);

    if(choice < 1 || choice > 5)
    {
        printf("\nInvalid Food ID!");
        return;
    }

    printf("Enter Quantity: ");
    scanf("%d", &quantity);

    if(quantity <= 0)
    {
        printf("\nInvalid Quantity!");
        return;
    }

    total += f[choice-1].price * quantity;
    orderCount++;

    printf("\nFood Added Successfully!");
    printf("\nItem: %s", f[choice-1].name);
    printf("\nAmount: Rs. %.2f",
    f[choice-1].price * quantity);
    printf("\nCurrent Total: Rs. %.2f", total);
}

// 7. PAYMENT
void payment()
{
    int choice;

    if(orderCount == 0)
    {
        printf("\nPlease order food before payment!");
        return;
    }

    printf("\n--- PAYMENT SECTION ---");
    printf("\nTotal Amount: Rs. %.2f", total);

    printf("\n1. Cash");
    printf("\n2. UPI");
    printf("\n3. Debit/Credit Card");

    printf("\nSelect Payment Method: ");
    scanf("%d", &choice);

    switch(choice)
    {
        case 1:
            printf("\nPayment Method: Cash");
            break;

        case 2:
            printf("\nPayment Method: UPI");
            break;

        case 3:
            printf("\nPayment Method: Card");
            break;

        default:
            printf("\nInvalid Payment Method!");
            return;
    }

    printf("\nPayment Successful!");
    printf("\nThank You for Your Order!");

    total = 0;
    orderCount = 0;
}

// 8. CUSTOMER FEEDBACK
void feedback()
{
    int rating;
    char comment[100];

    printf("\n--- CUSTOMER FEEDBACK ---");

    printf("\nRate Our Restaurant (1-5): ");
    scanf("%d", &rating);

    if(rating < 1 || rating > 5)
    {
        printf("\nInvalid Rating!");
        return;
    }

    printf("Enter Your Feedback: ");
    scanf(" %99[^\n]", comment);

    printf("\nThank You for Your Feedback!");
    printf("\nRating: %d/5", rating);
    printf("\nComment: %s", comment);
}
