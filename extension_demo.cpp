// Extension demo: adds a new discount, a new add-on and a new notification channel
// WITHOUT editing brewflow.h or any existing class. Shows low coupling and high cohesion.
#include "brewflow.h"

// New discount: Strategy. Order does not change.
class WeekendDiscount : public DiscountStrategy {
public:
    double apply(double amount) const override { return amount * 0.90; }
    string name() const override { return "Weekend special (10% off)"; }
};

// New add-on: Decorator. Wraps any Beverage, like the built-in add-ons.
class ChocolateDrizzle : public AddOn {
public:
    using AddOn::AddOn;
    string description() const override { return inner_->description() + " + Chocolate drizzle"; }
    double cost() const override { return inner_->cost() + 0.50; }
};

// New notification channel: Observer. Order does not change.
class SmsNotification : public OrderObserver {
public:
    void update(const Order& order) override {
        cout << "  [SMS to " << order.customer() << "] Order #" << order.id() << " is " << order.status() << "\n";
    }
};

int main() {
    cout << fixed << setprecision(2);
    OrderManager& shop = OrderManager::instance();

    Order& order = shop.createOrder("Mona");
    auto drink = BeverageFactory::create("mocha_placeholder");  // not on the menu: shows the factory's nullptr path
    if (!drink) drink = BeverageFactory::create("latte");        // fall back to a menu drink
    drink = make_unique<ChocolateDrizzle>(move(drink));          // new add-on
    order.addItem(move(drink));
    order.setDiscount(make_unique<WeekendDiscount>());           // new discount
    order.printReceipt();

    SmsNotification sms;                                         // new channel
    order.attach(&sms);
    order.setStatus("Ready");
    return 0;
}
