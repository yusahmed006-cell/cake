#include <iostream>
#include <string>
#include <fstream>
using namespace std;

// Structure
struct Cake
{
    int id = 0;
    string name = "";
    string cakeType = "";
    string flavor = "";
    float weight = 0;
    string toppings = "";
    float price = 0;
};
// Function to save orders in Excel file
void saveToExcel(Cake c)
{
    ofstream file("CakeOrders.csv", ios::app);

    if (file.is_open())
    {
        if (file.tellp() == 0)
        {
            file << "Order ID,Customer Name,Cake Type,Flavor,Weight,Toppings,Price\n";
        }

        file << c.id << ","
            << c.name << ","
            << c.cakeType << ","
            << c.flavor << ","
            << c.weight << ","
            << c.toppings << ","
            << c.price << endl;

        file.close();

        cout << "\nOrder Saved in Excel Successfully!";
    }
    else
    {
        cout << "\nUnable to Open Excel File!";
    }
}
// Pass by Value
void showPrice(float price)
{
    cout << "\nTotal Cake Price: Rs. " << price << endl;
}

// Pass by Reference
void addToppingCharges(float& price)
{
    price = price + 300;
}

// Function to display cake order
void displayCake(Cake c)
{
    cout << "\n===== CAKE ORDER DETAILS =====";
    cout << "\nOrder ID: " << c.id;
    cout << "\nCustomer Name: " << c.name;
    cout << "\nCake Type: " << c.cakeType;
    cout << "\nCake Flavor: " << c.flavor;
    cout << "\nCake Weight: " << c.weight << " KG";
    cout << "\nCake Toppings: " << c.toppings;
    cout << "\nTotal Price: Rs. " << c.price << endl;
}

// Function to search order
void searchOrder(Cake c[], int count, int id)
{
    bool found = false;

    for (int i = 0; i < count; i++)
    {
        if (c[i].id == id)
        {
            displayCake(c[i]);
            found = true;
            break;
        }
    }

    if (found == false)
    {
        cout << "\nOrder ID Not Found!";
    }
}

int main()
{
    Cake c[10] = {};

    int choice = 0;
    int count = 0;
    int typeChoice, flavorChoice, toppingChoice;
    int weightChoice, searchID;

    do
    {
        cout << "\n================================";
        cout << "\n       CUSTOM CAKE ORDER SYSTEM";
        cout << "\n================================";
        cout << "\n1. Place Cake Order";
        cout << "\n2. Display All Orders";
        cout << "\n3. Search Cake Order";
        cout << "\n4. Exit";

        cout << "\n\nEnter Your Choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:

            if (count < 10)
            {
                c[count].id = count + 1;

                cin.ignore(1000, '\n');

                cout << "\nEnter Customer Name: ";
                getline(cin, c[count].name);

                // Cake Type Selection
                cout << "\n===== SELECT CAKE TYPE =====";
                cout << "\n1. Birthday Cake";
                cout << "\n2. Wedding Cake";
                cout << "\n3. Heart Cake";
                cout << "\n4. Custom Cake";

                cout << "\nEnter Cake Choice: ";
                cin >> typeChoice;

                switch (typeChoice)
                {
                case 1:
                    c[count].cakeType = "Birthday Cake";
                    break;

                case 2:
                    c[count].cakeType = "Wedding Cake";
                    break;

                case 3:
                    c[count].cakeType = "Heart Cake";
                    break;

                case 4:
                    c[count].cakeType = "Custom Cake";
                    break;

                default:
                    cout << "\nInvalid Cake Choice!";
                    break;
                }

                if (typeChoice < 1 || typeChoice > 4)
                {
                    cout << "\nPlease Place Order Again.";
                    break;
                }

                // Flavor Selection
                cout << "\n===== SELECT CAKE FLAVOR =====";
                cout << "\n1. Chocolate";
                cout << "\n2. Vanilla";
                cout << "\n3. Red Velvet";
                cout << "\n4. Strawberry";
                cout << "\n5. Lotus Biscoff";

                cout << "\nEnter Flavor Choice: ";
                cin >> flavorChoice;

                switch (flavorChoice)
                {
                case 1:
                    c[count].flavor = "Chocolate";
                    break;

                case 2:
                    c[count].flavor = "Vanilla";
                    break;

                case 3:
                    c[count].flavor = "Red Velvet";
                    break;

                case 4:
                    c[count].flavor = "Strawberry";
                    break;

                case 5:
                    c[count].flavor = "Lotus Biscoff";
                    break;

                default:
                    cout << "\nInvalid Flavor Choice!";
                    break;
                }

                if (flavorChoice < 1 || flavorChoice > 5)
                {
                    cout << "\nPlease Place Order Again.";
                    break;
                }

                // Weight Selection
                cout << "\n===== SELECT CAKE WEIGHT =====";
                cout << "\n1. 1 KG";
                cout << "\n2. 2 KG";
                cout << "\n3. 3 KG";
                cout << "\n4. 4 KG";

                cout << "\nEnter Weight Choice: ";
                cin >> weightChoice;

                if (weightChoice < 1 || weightChoice > 4)
                {
                    cout << "\nInvalid Weight Choice!";
                    break;
                }

                c[count].weight = weightChoice;

                // Topping Selection
                cout << "\n===== SELECT CAKE TOPPINGS =====";
                cout << "\n1. Chocolate Chips";
                cout << "\n2. Strawberries";
                cout << "\n3. Oreo";
                cout << "\n4. KitKat";
                cout << "\n5. Fresh Fruits";
                cout << "\n6. None";

                cout << "\nEnter Topping Choice: ";
                cin >> toppingChoice;

                switch (toppingChoice)
                {
                case 1:
                    c[count].toppings = "Chocolate Chips";
                    break;

                case 2:
                    c[count].toppings = "Strawberries";
                    break;

                case 3:
                    c[count].toppings = "Oreo";
                    break;

                case 4:
                    c[count].toppings = "KitKat";
                    break;

                case 5:
                    c[count].toppings = "Fresh Fruits";
                    break;

                case 6:
                    c[count].toppings = "None";
                    break;

                default:
                    cout << "\nInvalid Topping Choice!";
                    break;
                }

                if (toppingChoice < 1 || toppingChoice > 6)
                {
                    cout << "\nPlease Place Order Again.";
                    break;
                }

                // Calculate Price
                c[count].price = c[count].weight * 1000;

                if (toppingChoice != 6)
                {
                    addToppingCharges(c[count].price);
                }

                count++;

                cout << "\nCake Order Placed Successfully!";

                showPrice(c[count - 1].price);
                saveToExcel(c[count - 1]);
            }
            else
            {
                cout << "\nOrder Storage Full!";
            }

            break;

        case 2:

            if (count > 0)
            {
                for (int i = 0; i < count; i++)
                {
                    displayCake(c[i]);
                }
            }
            else
            {
                cout << "\nNo Cake Orders Available!";
            }

            break;

        case 3:

            if (count > 0)
            {
                cout << "\nEnter Order ID to Search: ";
                cin >> searchID;

                searchOrder(c, count, searchID);
            }
            else
            {
                cout << "\nNo Cake Orders Available!";
            }

            break;

        case 4:

            cout << "\nThank You for Choosing Our Cake Shop!";

            break;

        default:

            cout << "\nInvalid Choice! Please Try Again.";
        }

    } while (choice != 4);

    return 0;
}