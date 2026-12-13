#include <iostream>
#include <iomanip>
#include <string>

using namespace std;

// ============================================================
// FUNCTION OVERLOADING
// ============================================================

// Same function name: reorderCost
// But different parameters.
// C++ decides which function to call based on arguments.

// Used when quantity is an integer.
double reorderCost(int qty, double unitPrice)
{
return qty * unitPrice;
}

// Used when quantity is fractional.
// Example: 2.5 kg
double reorderCost(double qty, double unitPrice)
{
return qty * unitPrice;
}

// Used when tax is also given.
double reorderCost(int qty, double unitPrice, double taxRate)
{
// Calculate original cost first.
double cost = qty * unitPrice;

// Calculate and add tax.
return cost + (cost * taxRate / 100);

}

// ============================================================
// DEFAULT ARGUMENT
// ============================================================

// If discountPercent is not given,
// C++ automatically uses 10%.

double applyDiscount(double price, double discountPercent = 10.0)
{
return price - (price * discountPercent / 100);
}

// ============================================================
// PRODUCT CLASS
// ============================================================

class Product
{
private:

// These variables belong to every Product object.
int productId;
string name;
double price;
int quantity;

public:

// Used to take input from the user.
void acceptDetails()
{
    cout << "Enter Product ID: ";
    cin >> productId;

    cout << "Enter Product Name: ";
    cin >> name;

    cout << "Enter Product Price: ";
    cin >> price;

    cout << "Enter Product Quantity: ";
    cin >> quantity;
}


// const means this function will not change
// the object's data.
void displayDetails() const
{
    cout << left
         << setw(10) << productId
         << setw(15) << name
         << setw(10) << fixed << setprecision(2) << price
         << setw(10) << quantity
         << setw(15) << totalValue()
         << endl;
}


// Calculate total value of one product.
// Formula = price * quantity
double totalValue() const
{
    return price * quantity;
}


// Returns true if quantity is below threshold.
bool isLowStock(int threshold) const
{
    return quantity < threshold;
}


// Getter function to access private name.
string getName() const
{
    return name;
}

};

// ============================================================
// MAIN FUNCTION
// ============================================================

int main()
{
const int SIZE = 5;

// ARRAY OF OBJECTS
//
// This creates 5 Product objects.
//
// products[0]
// products[1]
// products[2]
// products[3]
// products[4]

Product products[SIZE];


// --------------------------------------------------------
// INPUT FOR ALL PRODUCTS
// --------------------------------------------------------

cout << "\n===== ENTER PRODUCT DETAILS =====\n";

for (int i = 0; i < SIZE; i++)
{
    cout << "\nProduct " << i + 1 << endl;

    products[i].acceptDetails();
}


// --------------------------------------------------------
// DISPLAY ALL PRODUCTS
// --------------------------------------------------------

cout << "\n===== INVENTORY REPORT =====\n";

cout << left
     << setw(10) << "ID"
     << setw(15) << "Name"
     << setw(10) << "Price"
     << setw(10) << "Qty"
     << setw(15) << "Total Value"
     << endl;


for (int i = 0; i < SIZE; i++)
{
    products[i].displayDetails();
}


// --------------------------------------------------------
// FIND PRODUCT WITH HIGHEST TOTAL VALUE
// --------------------------------------------------------

// Assume first product is the highest initially.
int maxIndex = 0;


// Compare remaining products with current maximum.
for (int i = 1; i < SIZE; i++)
{
    if (products[i].totalValue() >
        products[maxIndex].totalValue())
    {
        maxIndex = i;
    }
}


cout << "\nHighest Value Product: "
     << products[maxIndex].getName()
     << endl;


// --------------------------------------------------------
// LOW STOCK
// --------------------------------------------------------

int threshold;

cout << "\nEnter Low Stock Threshold: ";
cin >> threshold;


cout << "\nLow Stock Products:\n";

bool found = false;


for (int i = 0; i < SIZE; i++)
{
    if (products[i].isLowStock(threshold))
    {
        cout << products[i].getName() << endl;

        found = true;
    }
}


if (found == false)
{
    cout << "No low stock product found.\n";
}


// --------------------------------------------------------
// FUNCTION OVERLOADING
// --------------------------------------------------------

cout << "\n===== REORDER COST =====\n";

cout << "Integer Quantity Cost: "
     << reorderCost(10, 50.0)
     << endl;


cout << "Fraction Quantity Cost: "
     << reorderCost(2.5, 50.0)
     << endl;


cout << "Cost With Tax: "
     << reorderCost(10, 50.0, 18.0)
     << endl;


// --------------------------------------------------------
// DEFAULT ARGUMENT
// --------------------------------------------------------

// 10% discount will be used automatically.
cout << "\nDefault Discount: "
     << applyDiscount(1000)
     << endl;


// Here we explicitly give 20%.
cout << "20% Discount: "
     << applyDiscount(1000, 20)
     << endl;


return 0;

}