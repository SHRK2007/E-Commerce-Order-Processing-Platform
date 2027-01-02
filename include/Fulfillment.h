#ifndef FULFILLMENT_H
#define FULFILLMENT_H

#include <iostream>
#include <string>
#include <vector>
#include <memory>
using namespace std;

// Class 1: Represents the courier/delivery partner assigned to the order
class CourierPartner {
private:
    string courierName;
    string driverName;

public:
    CourierPartner(string company = "FastTrack Express", string driver = "Ali")
        : courierName(company), driverName(driver) {}

    string getCourierName() const { return courierName; }
    string getDriverName() const { return driverName; }

    void assignDelivery(const string& trackingNumber) const {
        cout << "[Courier] " << courierName << " (Driver: " << driverName
             << ") assigned to Tracking #" << trackingNumber << endl;
    }
};

// Class 2: Stores physical details of the shipment package
class Package {
private:
    double weightKg;
    string dimensions;

public:
    Package(double weight = 1.0, string dim = "20x15x10 cm")
        : weightKg(weight), dimensions(dim) {}

    double getWeight() const { return weightKg; }

    void showPackageInfo() const {
        cout << "[Package] Weight: " << weightKg << " kg | Size: " << dimensions << endl;
    }
};

// Class 3 (Base Class - Inheritance): Calculates shipping fee
class ShippingCalculator {
protected:
    string shippingMode;
    double ratePerKg;

public:
    ShippingCalculator(string mode = "Road", double rate = 5.0)
        : shippingMode(mode), ratePerKg(rate) {}

    virtual ~ShippingCalculator() = default;

    virtual double calculateFee(double weightKg) const {
        double fee = weightKg * ratePerKg;
        cout << "[Shipping] Mode: " << shippingMode << " | Fee: $" << fee << endl;
        return fee;
    }
};

// Derived Classes (Inheritance)
class AirShippingCalculator : public ShippingCalculator {
public:
    AirShippingCalculator() : ShippingCalculator("Air", 15.0) {}

    double calculateFee(double weightKg) const override {
        double fuelSurcharge = 10.0;
        double fee = (weightKg * ratePerKg) + fuelSurcharge;
        cout << "[Shipping - Air] Weight: " << weightKg
             << " kg (+$10 surcharge) | Fee: $" << fee << endl;
        return fee;
    }
};

class SeaShippingCalculator : public ShippingCalculator {
public:
    SeaShippingCalculator() : ShippingCalculator("Sea", 3.0) {}
};

class RoadShippingCalculator : public ShippingCalculator {
public:
    RoadShippingCalculator() : ShippingCalculator("Road", 5.0) {}
};

// Class 4 (Aggregation): Warehouse aggregates external CourierPartner* instances
class Warehouse {
private:
    string warehouseName;
    string city;
    vector<CourierPartner*> partnerFleet; // Aggregation: does not own pointers

public:
    Warehouse(string name = "Central Hub", string loc = "Lahore")
        : warehouseName(name), city(loc) {}

    void registerCourier(CourierPartner* partner) {
        if (partner != nullptr) {
            partnerFleet.push_back(partner);
        }
    }

    void packOrder(int orderId) const {
        cout << "[Warehouse] Order #" << orderId << " packed at "
             << warehouseName << " (" << city << ")." << endl;
    }

    void listPartners() const {
        cout << "[Warehouse] Registered partners at " << warehouseName << ": ";
        for (size_t i = 0; i < partnerFleet.size(); ++i) {
            cout << partnerFleet[i]->getCourierName();
            if (i + 1 < partnerFleet.size()) cout << ", ";
        }
        cout << endl;
    }
};

// Class 5 (Association): Tracker associates with a CourierPartner* without owning it
class ShipmentTracker {
private:
    string trackingNumber;
    string currentStage;
    CourierPartner* assignedCourier; // Association link

public:
    ShipmentTracker(string trackNo = "TRK-0000", CourierPartner* courier = nullptr)
        : trackingNumber(trackNo), currentStage("Packed"), assignedCourier(courier) {}

    void setCourier(CourierPartner* courier) {
        assignedCourier = courier;
    }

    void updateStage(const string& newStage) {
        currentStage = newStage;
        cout << "[Tracker " << trackingNumber << "] Status updated to: " << currentStage << endl;
        if (assignedCourier != nullptr && newStage == "Dispatched") {
            cout << "[Association] Notifying courier " << assignedCourier->getCourierName()
                 << " (Driver: " << assignedCourier->getDriverName() << ")" << endl;
        }
    }

    void showStatus() const {
        cout << "[Tracker " << trackingNumber << "] Current Status: " << currentStage << endl;
    }
};

// Class 6 (Composition): Owns Package and ShipmentTracker by value
class FulfillmentShipment {
private:
    int orderId;
    Package package;          // Composition (destroyed with shipment)
    ShipmentTracker tracker;  // Composition (destroyed with shipment)

public:
    FulfillmentShipment(int id, double weight, const string& dims,
                        const string& trackingNo, CourierPartner* courier = nullptr)
        : orderId(id), package(weight, dims), tracker(trackingNo, courier) {}

    double getPackageWeight() const { return package.getWeight(); }

    void displayDetails() const {
        cout << "[Shipment #" << orderId << "] ";
        package.showPackageInfo();
        tracker.showStatus();
    }

    void advanceTo(const string& stage) {
        tracker.updateStage(stage);
    }
};

// Factory helper for polymorphic inheritance usage
inline unique_ptr<ShippingCalculator> makeCalculator(const string& mode) {
    if (mode == "Air") return make_unique<AirShippingCalculator>();
    if (mode == "Sea") return make_unique<SeaShippingCalculator>();
    return make_unique<RoadShippingCalculator>();
}

// Demo function to be called from main.cpp
inline void runFulfillmentDemo() {
    cout << "\n================ FULFILLMENT & LOGISTICS MODULE ================" << endl;

    // Independent CourierPartner (used by Aggregation & Association)
    CourierPartner courier("SwiftLogistics", "Usman");
    courier.assignDelivery("TRK-98451");

    // Aggregation: Warehouse references courier without owning its lifetime
    Warehouse wh("Lahore Main Warehouse", "Lahore");
    wh.registerCourier(&courier);
    wh.packOrder(1001);
    wh.listPartners();

    // Composition + Association: Shipment owns Package & ShipmentTracker; links CourierPartner
    FulfillmentShipment shipment(1001, 2.5, "30x20x15 cm", "TRK-98451", &courier);
    shipment.displayDetails();

    // Inheritance + Polymorphism
    unique_ptr<ShippingCalculator> calc = makeCalculator("Air");
    calc->calculateFee(shipment.getPackageWeight());

    shipment.advanceTo("Dispatched");
    shipment.advanceTo("Out for Delivery");
    shipment.advanceTo("Delivered");
}

#endif
