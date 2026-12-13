// BrewFlow - console application entry point. The pattern classes live in brewflow.h.
#include "brewflow.h"

// ===================== Client code =====================
int main() {
    cout << fixed << setprecision(2);
    OrderManager& shop = OrderManager::instance();

    CustomerApp aliApp("Ali");
    KitchenDisplay kitchen;
    SellerDashboard dashboard;

    // ---- Order 1: Latte + Extra Shot + Oat Milk, student discount ----
    cout << "=== Order 1 ===\n";
    Order& o1 = shop.createOrder("Ali");
    auto drink1 = BeverageFactory::create("latte");
    drink1 = make_unique<ExtraShot>(move(drink1));
    drink1 = make_unique<OatMilk>(move(drink1));
    o1.addItem(move(drink1));
    o1.setDiscount(make_unique<StudentDiscount>());

    o1.attach(&aliApp);
    o1.attach(&kitchen);
    o1.attach(&dashboard);

    o1.printReceipt();
    cout << "Status updates:\n";
    o1.setStatus("Preparing");
    o1.setStatus("Ready");
    o1.setStatus("Picked up");

    // ---- Order 2: Cappuccino + Vanilla Syrup, happy hour ----
    cout << "\n=== Order 2 ===\n";
    Order& o2 = shop.createOrder("Sara");
    auto drink2 = BeverageFactory::create("cappuccino");
    drink2 = make_unique<VanillaSyrup>(move(drink2));
    o2.addItem(move(drink2));
    o2.setDiscount(make_unique<HappyHourDiscount>());

    o2.attach(&kitchen);
    o2.attach(&dashboard);

    o2.printReceipt();
    cout << "Status updates:\n";
    o2.setStatus("Preparing");
    o2.detach(&kitchen);       // kitchen stops receiving updates for this order
    o2.setStatus("Ready");

    // ---- Order 3: unknown menu code, then loyalty reward ----
    cout << "\n=== Order 3 ===\n";
    Order& o3 = shop.createOrder("Omar");
    auto unknown = BeverageFactory::create("mocha");
    if (!unknown) {
        cout << "Unknown menu code 'mocha', item not added.\n";
    }
    auto drink3 = BeverageFactory::create("espresso");
    if (drink3) o3.addItem(move(drink3));
    o3.setDiscount(make_unique<LoyaltyDiscount>());
    o3.printReceipt();

    cout << "\nOrders in system: " << shop.orderCount() << "\n";
    return 0;
}
