#ifndef CART_CHECKOUT_H
#define CART_CHECKOUT_H

#include <iostream>
#include <string>
using namespace std;

class BaseItem {
protected:
    string name;
public:
    BaseItem(string n = "") : name(n) {}
    string getName() { return name; }
};

class CartItem : public BaseItem {
    double price;
    int qty;
public:
    CartItem(string n = "", double p = 0, int q = 0) : BaseItem(n), price(p), qty(q) {}
    double subtotal() { return price * qty; }
    void display() {
        cout << " - " << name << " | $" << price << " x " << qty << " = $" << subtotal() << endl;
    }
};

class Coupon {
    string code;
    double percent;
public:
    Coupon(string c = "NONE", double p = 0) : code(c), percent(p) {}
    double apply(double total) {
        double off = total * (percent / 100.0);
        cout << "[Coupon] " << code << " (-$" << off << ")" << endl;
        return total - off;
    }
};

class CheckoutState {
    string status = "Pending";
public:
    void confirm() {
        status = "Confirmed";
        cout << "[Checkout] Status: " << status << endl;
    }
};

class ShoppingCart {
    CartItem items[10];
    int count = 0;
    CheckoutState state;
    Coupon* coupon = nullptr;
public:
    void addItem(CartItem item) { if (count < 10) items[count++] = item; }
    void attachCoupon(Coupon* c) { coupon = c; }
    double total() {
        double t = 0;
        for (int i = 0; i < count; i++) t += items[i].subtotal();
        return t;
    }
    double checkout() {
        double t = total();
        if (coupon) t = coupon->apply(t);
        state.confirm();
        return t;
    }
    void show() {
        for (int i = 0; i < count; i++) items[i].display();
        cout << "Cart Total: $" << total() << endl;
    }
};

class OrderReceipt {
    int id;
    string customer;
    double amount;
public:
    OrderReceipt(int i, string c, double a) : id(i), customer(c), amount(a) {}
    void print(ShoppingCart& cart) {
        cout << "\n=== RECEIPT #" << id << " (" << customer << ") ===" << endl;
        cart.show();
        cout << "Total Paid: $" << amount << "\n=====================" << endl;
    }
};

inline void runCartCheckoutDemo() {
    ShoppingCart cart;
    cart.addItem(CartItem("Wireless Mouse", 25, 2));
    cart.addItem(CartItem("Mechanical Keyboard", 70, 1));
    Coupon coupon("SAVE10", 10);
    cart.attachCoupon(&coupon);
    OrderReceipt receipt(1001, "Syed Haider Raza Kazmi", cart.checkout());
    receipt.print(cart);
}

#endif
