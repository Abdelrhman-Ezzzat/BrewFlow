// BrewFlow tests: a small self-contained test runner (no external framework).
// Build and run:  g++ -std=c++17 -Wall -Wextra -pedantic -o tests tests.cpp && ./tests
#include "brewflow.h"
#include <cmath>
#include <sstream>

static int passed = 0, failed = 0;

static void check(bool ok, const string& name) {
    if (ok) { ++passed; cout << "  PASS  " << name << "\n"; }
    else    { ++failed; cout << "  FAIL  " << name << "\n"; }
}
static bool near(double a, double b) { return std::fabs(a - b) < 1e-9; }

// Records what it is told, so tests can inspect notifications.
class RecordingObserver : public OrderObserver {
public:
    vector<string> seen;
    void update(const Order& order) override { seen.push_back(order.status()); }
};

int main() {
    cout << "Decorator\n";
    {
        auto drink = BeverageFactory::create("latte");
        drink = make_unique<ExtraShot>(move(drink));
        drink = make_unique<OatMilk>(move(drink));
        check(near(drink->cost(), 3.50 + 1.00 + 0.75), "latte + extra shot + oat milk costs 5.25");
        check(drink->description() == "Latte + Extra Shot + Oat Milk", "decorator descriptions stack in order");
    }
    {
        auto plain = BeverageFactory::create("espresso");
        check(near(plain->cost(), 2.50), "undecorated espresso costs 2.50");
    }

    cout << "Factory\n";
    {
        check(BeverageFactory::create("latte") != nullptr, "known code creates a drink");
        check(BeverageFactory::create("mocha") == nullptr, "unknown code returns nullptr");
        check(BeverageFactory::create("cappuccino")->description() == "Cappuccino", "cappuccino is created with the right name");
    }

    cout << "Strategy\n";
    {
        check(near(StudentDiscount().apply(100.0), 85.0), "student discount takes 15%");
        check(near(HappyHourDiscount().apply(100.0), 75.0), "happy hour takes 25%");
        check(near(LoyaltyDiscount().apply(10.0), 8.0), "loyalty takes 2.00 off");
        check(near(LoyaltyDiscount().apply(1.0), 0.0), "loyalty never goes below zero");
        check(near(NoDiscount().apply(42.0), 42.0), "no discount leaves the price alone");
    }

    cout << "Observer\n";
    {
        Order order(1, "Ali");
        RecordingObserver a, b;
        order.attach(&a);
        order.attach(&b);
        order.setStatus("Preparing");
        check(a.seen.size() == 1 && a.seen[0] == "Preparing", "registered observer receives the status");
        check(b.seen.size() == 1, "every registered observer is notified");
        order.detach(&b);
        order.setStatus("Ready");
        check(a.seen.size() == 2, "remaining observer still receives updates");
        check(b.seen.size() == 1, "removed observer receives no further updates");
    }

    cout << "Singleton\n";
    {
        OrderManager& first = OrderManager::instance();
        OrderManager& second = OrderManager::instance();
        check(&first == &second, "instance() always returns the same registry");
        int before = first.orderCount();
        Order& o = first.createOrder("Singleton test");
        check(first.orderCount() == before + 1, "creating an order adds it to the shared registry");
        check(second.orderCount() == before + 1, "the other reference sees the same orders");
        check(o.status() == "Placed", "new orders start as Placed");
    }

    cout << "\n" << passed << " passed, " << failed << " failed\n";
    return failed == 0 ? 0 : 1;
}
