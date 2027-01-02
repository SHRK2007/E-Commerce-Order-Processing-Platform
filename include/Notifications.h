#ifndef NOTIFICATIONS_H
#define NOTIFICATIONS_H

#include <iostream>
#include <string>
using namespace std;

class UserContact {
private:
    string userName;
    string email;
    string phone;
    string preferredChannel;

public:
    UserContact(string name = "User", string mail = "user@example.com",
                string ph = "0300-0000000", string pref = "Email")
        : userName(name), email(mail), phone(ph), preferredChannel(pref) {}

    string getUserName() { return userName; }
    string getEmail() { return email; }
    string getPhone() { return phone; }
    string getPreferredChannel() { return preferredChannel; }
};

class NotificationMessage {
private:
    string eventType;
    string messageBody;

public:
    NotificationMessage(string event = "OrderUpdate", string body = "Your order status changed.")
        : eventType(event), messageBody(body) {}

    string getFormattedMessage() {
        return "[" + eventType + "] " + messageBody;
    }
};

class NotificationChannel {
protected:
    string providerName;

public:
    NotificationChannel(string provider = "Default") : providerName(provider) {}
    virtual void send(UserContact& user, NotificationMessage& msg) = 0;
    virtual ~NotificationChannel() {}
};

class EmailChannel: public NotificationChannel {
public:
    EmailChannel(string server = "smtp.ecommerce.com") : NotificationChannel(server) {}

    void send(UserContact& user, NotificationMessage& msg) override {
        cout << "[Email via " << providerName << "] To: " << user.getEmail()
             << " | " << msg.getFormattedMessage() << endl;
    }
};

class SMSChannel: public NotificationChannel {
public:
    SMSChannel(string gateway = "TwilioPK") : NotificationChannel(gateway) {}

    void send(UserContact& user, NotificationMessage& msg) override {
        cout << "[SMS via " << providerName << "] To: " << user.getPhone()
             << " | " << msg.getFormattedMessage() << endl;
    }
};

class PushChannel : public NotificationChannel {
public:
    PushChannel(string app = "ShopEase App") : NotificationChannel(app) {}

    void send(UserContact& user, NotificationMessage& msg) override {
        cout << "[Push - " << providerName << "] User: " << user.getUserName()
             << " | " << msg.getFormattedMessage() << endl;
    }
};

class NotificationService {
private:
    NotificationMessage lastMessage;
    UserContact* activeUser;

public:
    NotificationService(UserContact* user = nullptr) : activeUser(user) {}

    void setUser(UserContact* user) {
        activeUser = user;
    }

    void dispatch(NotificationChannel& channel, NotificationMessage msg) {
        lastMessage = msg;
        if (activeUser != nullptr) {
            channel.send(*activeUser, lastMessage);
        }
    }
};

inline void runNotificationsDemo() {
    cout << "\n================ NOTIFICATION ENGINE MODULE ================" << endl;
    UserContact user("Taimoor", "taimoorahmadwork69@gmail.com", "0300-1234567", "All");
    NotificationMessage msg("OrderDispatched", "Your Order #1001 has been dispatched!");

    NotificationService service(&user);
    EmailChannel email;
    SMSChannel sms;
    PushChannel push;

    service.dispatch(email, msg);
    service.dispatch(sms, msg);
    service.dispatch(push, msg);
}

#endif
