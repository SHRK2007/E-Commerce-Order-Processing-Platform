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
        bool eligible = days <= maxReturnDays;
        if (eligible)
            cout << "[Policy] Return eligible (" << days << " days <= "
                 << maxReturnDays << " days limit)." << endl;
        else
            cout << "[Policy] Return rejected (exceeded "
                 << maxReturnDays << " days limit)." << endl;
        return eligible;
    }
};

class ReturnRequest {
    int requestId, orderId;
    string reasonCode, status;
public:
    ReturnRequest(int reqId, int ordId, string reason)
        : requestId(reqId), orderId(ordId), reasonCode(reason),
          status("Submitted") {}

    void updateStatus(string newStatus) {
        status = newStatus;
        cout << "[Return #" << requestId << "] Status: " << status << endl;
    }

    int getOrderId() { return orderId; }
    string getReason() { return reasonCode; }
};

class QualityInspection {
    string inspectorName;
public:
    QualityInspection(string name = "Supervisor_1") : inspectorName(name) {}

    bool inspectItem(string condition) {
        bool passed = condition == "Unopened" || condition == "Defective";
        if (passed)
            cout << "[Inspection] Passed by " << inspectorName
                 << " (Condition: " << condition << ")." << endl;
        else
            cout << "[Inspection] Failed by " << inspectorName
                 << " (Customer damaged item)." << endl;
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
        cout << "[Wallet] Credited $" << amount << " to " << ownerName
             << "'s wallet. New Balance: $" << balance << endl;
    }
};

class RefundProcessor {
    double refundAmount;
    ReturnRequest* request;       // Association
    ReturnPolicy policy;          // Composition
    QualityInspection inspection; // Composition
public:
    RefundProcessor(double amount = 0, ReturnRequest* req = nullptr)
        : refundAmount(amount), request(req), policy(14),
          inspection("Inspector Bilal") {}

    virtual ~RefundProcessor() = default;

    virtual double approveRefund() {
        cout << "[Refund] Status: Refunded | Amount: $" << refundAmount << endl;
        return refundAmount;
    }

    void processReturn(int days, string condition) {
        if (request && policy.isEligible(days)) {
            request->updateStatus("Under Inspection");
            if (inspection.inspectItem(condition)) {
                request->updateStatus("Approved");
                approveRefund();
            }
        }
    }
};

// Inheritance
class WalletRefundProcessor : public RefundProcessor {
    DigitalWallet* wallet; // Aggregation
public:
    WalletRefundProcessor(double amount, ReturnRequest* req, DigitalWallet* w)
        : RefundProcessor(amount, req), wallet(w) {}

    double approveRefund() override {
        double amount = RefundProcessor::approveRefund();
        if (wallet)
            wallet->creditAmount(amount);
        return amount;
    }
};

inline void runReturnsRefundsDemo() {
    cout << "\n================ RETURNS & REFUNDS MODULE ================" << endl;
    ReturnRequest req(501, 1001, "DEFECTIVE_ITEM");
    DigitalWallet wallet("Syed Haider Raza Kazmi", 10);
    WalletRefundProcessor processor(45, &req, &wallet);
    processor.processReturn(5, "Defective");
}

#endif
