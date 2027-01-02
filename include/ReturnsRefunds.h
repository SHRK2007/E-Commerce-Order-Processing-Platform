#ifndef RETURNS_REFUNDS_H
#define RETURNS_REFUNDS_H

#include <iostream>
#include <string>
using namespace std;

class ReturnPolicy {
    int maxReturnDays;

public:
    ReturnPolicy(int days = 14) : maxReturnDays(days) {}

    bool isEligible(int days) {
        return days <= maxReturnDays;
    }
};

class ReturnRequest {
    int requestId, orderId;
    string reasonCode, status;

public:
    ReturnRequest(int reqId, int ordId, string reason)
        : requestId(reqId), orderId(ordId),
          reasonCode(reason), status("Submitted") {}

    void updateStatus(string newStatus) {
        status = newStatus;
        cout << "[Return #" << requestId
             << "] Status: " << status << endl;
    }

    int getOrderId() { return orderId; }
    string getReason() { return reasonCode; }
};

class QualityInspection {
    string inspectorName;

public:
    QualityInspection(string name = "Supervisor_1")
        : inspectorName(name) {}

    bool inspectItem(string condition) {
        bool passed = condition == "Unopened" ||
                      condition == "Defective";

        cout << "[Inspection] "
             << (passed ? "Passed" : "Failed")
             << " by " << inspectorName << endl;

        return passed;
    }
};

class DigitalWallet {
    string ownerName;
    double balance;

public:
    DigitalWallet(string owner = "Customer", double amount = 0)
        : ownerName(owner), balance(amount) {}

    void creditAmount(double amount) {
        balance += amount;
        cout << "[Wallet] " << ownerName
             << " | Balance: $" << balance << endl;
    }
};

class RefundProcessor : public ReturnPolicy {
    double refundAmount;
    QualityInspection inspection;
    DigitalWallet* wallet;

public:
    RefundProcessor(double amount = 0, DigitalWallet* w = nullptr)
        : refundAmount(amount), inspection("Inspector Bilal"),
          wallet(w) {}

    double approveRefund() {
        cout << "[Refund] Refunded: $" << refundAmount << endl;

        if (wallet != nullptr)
            wallet->creditAmount(refundAmount);

        return refundAmount;
    }

    void processReturn(ReturnRequest &req, int days,
                       string condition) {
        if (isEligible(days)) {
            req.updateStatus("Under Inspection");

            if (inspection.inspectItem(condition)) {
                req.updateStatus("Approved");
                approveRefund();
            }
        }
    }
};

inline void runReturnsRefundsDemo() {
    cout << "\n===== RETURNS & REFUNDS MODULE =====\n";

    ReturnRequest req(501, 1001, "DEFECTIVE_ITEM");
    DigitalWallet wallet("Syed Haider Raza Kazmi", 10);
    RefundProcessor processor(45, &wallet);

    processor.processReturn(req, 5, "Defective");
}

#endif
