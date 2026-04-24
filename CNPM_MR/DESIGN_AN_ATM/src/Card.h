#ifndef CARD_H
#define CARD_H

#include <string>

class Card {
private:
    std::string cardNumber;
    std::string pin;
    bool blocked;

public:
    Card(const std::string& cardNumber, const std::string& pin);

    std::string getCardNumber() const;
    bool validatePIN(const std::string& inputPIN) const;
    bool isBlocked() const;
    void blockCard();
};

#endif
