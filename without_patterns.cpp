// BEFORE: the same ordering logic written without design patterns.
// Every new drink, add-on, discount or notification means editing this one function.
#include <iostream>
#include <string>
using namespace std;

void placeOrder(const string& drink, bool oat, bool extraShot, const string& discount) {
    double price = 0;
    if (drink == "espresso")        price = 2.50;
    else if (drink == "latte")      price = 3.50;
    else if (drink == "cappuccino") price = 3.25;

    if (oat)       price += 0.75;   // add-ons are hard-coded here
    if (extraShot) price += 1.00;

    if (discount == "student")        price *= 0.85;  // discounts are hard-coded here
    else if (discount == "happy")     price *= 0.75;
    else if (discount == "loyalty")   price = max(0.0, price - 2.0);

    cout << drink << ": $" << price << "\n";
    cout << "Status: Ready\n";   // notification is hard-coded here: only the kitchen is told
}

int main() {
    placeOrder("latte", true, true, "student");
    return 0;
}
