// BrewFlow - header with all pattern classes (header-only so tests and demos can reuse it).
#pragma once
// BrewFlow - Coffee shop order system
// Design patterns used:
//   Decorator  - add-ons (extra shot, oat milk, syrup) wrap a Beverage
//   Factory    - BeverageFactory creates drinks from menu codes
//   Strategy   - interchangeable discount policies applied at checkout
//   Observer   - order status changes notify customer app, kitchen, dashboard
//   Singleton  - OrderManager is the single registry of all orders

#include <algorithm>
#include <iomanip>
#include <iostream>
#include <memory>
#include <string>
#include <vector>
using namespace std;

// ===================== Decorator: Beverage component =====================
class Beverage {
public:
    virtual ~Beverage() = default;
    virtual string description() const = 0;
    virtual double cost() const = 0;
};

class Espresso : public Beverage {
public:
    string description() const override { return "Espresso"; }
    double cost() const override { return 2.50; }
};

class Latte : public Beverage {
public:
    string description() const override { return "Latte"; }
    double cost() const override { return 3.50; }
};

class Cappuccino : public Beverage {
public:
    string description() const override { return "Cappuccino"; }
    double cost() const override { return 3.25; }
};

// Decorator base: wraps another Beverage
class AddOn : public Beverage {
protected:
    unique_ptr<Beverage> inner_;
public:
    explicit AddOn(unique_ptr<Beverage> inner) : inner_(move(inner)) {}
};

class ExtraShot : public AddOn {
public:
    using AddOn::AddOn;
    string description() const override { return inner_->description() + " + Extra Shot"; }
    double cost() const override { return inner_->cost() + 1.00; }
};

class OatMilk : public AddOn {
public:
    using AddOn::AddOn;
    string description() const override { return inner_->description() + " + Oat Milk"; }
    double cost() const override { return inner_->cost() + 0.75; }
};

class VanillaSyrup : public AddOn {
public:
    using AddOn::AddOn;
    string description() const override { return inner_->description() + " + Vanilla Syrup"; }
    double cost() const override { return inner_->cost() + 0.60; }
};

// ===================== Factory: creates drinks from menu codes =====================
class BeverageFactory {
public:
    // Returns nullptr for an unknown code
    static unique_ptr<Beverage> create(const string& code) {
        if (code == "espresso")   return make_unique<Espresso>();
        if (code == "latte")      return make_unique<Latte>();
        if (code == "cappuccino") return make_unique<Cappuccino>();
        return nullptr;
    }
};

// ===================== Strategy: discount policies =====================
class DiscountStrategy {
public:
    virtual ~DiscountStrategy() = default;
    virtual double apply(double amount) const = 0;
    virtual string name() const = 0;
};

class NoDiscount : public DiscountStrategy {
public:
    double apply(double amount) const override { return amount; }
    string name() const override { return "No discount"; }
};

class StudentDiscount : public DiscountStrategy {
public:
    double apply(double amount) const override { return amount * 0.85; }
    string name() const override { return "Student discount (15%)"; }
};

class HappyHourDiscount : public DiscountStrategy {
public:
    double apply(double amount) const override { return amount * 0.75; }
    string name() const override { return "Happy hour (25%)"; }
};

class LoyaltyDiscount : public DiscountStrategy {
public:
    double apply(double amount) const override { return max(0.0, amount - 2.00); }
    string name() const override { return "Loyalty reward (-$2.00)"; }
};

// ===================== Observer: order status notifications =====================
class Order;

class OrderObserver {
public:
    virtual ~OrderObserver() = default;
    virtual void update(const Order& order) = 0;
};

// Order is the subject
class Order {
    int id_;
    string customer_;
    string status_ = "Placed";
    vector<unique_ptr<Beverage>> items_;
    unique_ptr<DiscountStrategy> discount_;
    vector<OrderObserver*> observers_;

public:
    Order(int id, string customer)
        : id_(id), customer_(move(customer)), discount_(make_unique<NoDiscount>()) {}

    int id() const { return id_; }
    const string& customer() const { return customer_; }
    const string& status() const { return status_; }

    void addItem(unique_ptr<Beverage> item) { items_.push_back(move(item)); }
    void setDiscount(unique_ptr<DiscountStrategy> strategy) { discount_ = move(strategy); }

    string itemSummary() const {
        string s;
        for (const auto& item : items_) {
            if (!s.empty()) s += ", ";
            s += item->description();
        }
        return s;
    }

    double subtotal() const {
        double sum = 0;
        for (const auto& item : items_) sum += item->cost();
        return sum;
    }

    double total() const { return discount_->apply(subtotal()); }

    void printReceipt() const {
        cout << "--- Receipt: Order #" << id_ << " (" << customer_ << ") ---\n";
        for (const auto& item : items_)
            cout << "  " << item->description() << "  $" << item->cost() << "\n";
        cout << "  Subtotal: $" << subtotal() << "\n";
        cout << "  " << discount_->name() << "\n";
        cout << "  Total: $" << total() << "\n";
    }

    void attach(OrderObserver* observer) { observers_.push_back(observer); }

    void detach(OrderObserver* observer) {
        observers_.erase(remove(observers_.begin(), observers_.end(), observer),
                         observers_.end());
    }

    void setStatus(const string& newStatus) {
        status_ = newStatus;
        for (auto* observer : observers_) observer->update(*this);
    }
};

class CustomerApp : public OrderObserver {
    string customer_;
public:
    explicit CustomerApp(string customer) : customer_(move(customer)) {}
    void update(const Order& order) override {
        cout << "  [CustomerApp - " << customer_ << "] Order #" << order.id()
             << " is now: " << order.status() << "\n";
    }
};

class KitchenDisplay : public OrderObserver {
public:
    void update(const Order& order) override {
        cout << "  [Kitchen] Order #" << order.id() << " (" << order.status()
             << "): " << order.itemSummary() << "\n";
    }
};

class SellerDashboard : public OrderObserver {
    int events_ = 0;
public:
    void update(const Order& order) override {
        ++events_;
        cout << "  [Dashboard] Event #" << events_ << ": order #" << order.id()
             << " -> " << order.status() << "\n";
    }
};

// ===================== Singleton: single order registry =====================
class OrderManager {
    int nextId_ = 1001;
    vector<unique_ptr<Order>> orders_;

    OrderManager() = default;
public:
    OrderManager(const OrderManager&) = delete;
    OrderManager& operator=(const OrderManager&) = delete;

    static OrderManager& instance() {
        static OrderManager inst;
        return inst;
    }

    Order& createOrder(const string& customer) {
        orders_.push_back(make_unique<Order>(nextId_++, customer));
        return *orders_.back();
    }

    int orderCount() const { return static_cast<int>(orders_.size()); }
};

