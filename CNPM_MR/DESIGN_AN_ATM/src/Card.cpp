#include "Card.h"

Card::Card(const std::string& cardNumber, const std::string& pin)
    : cardNumber(cardNumber), pin(pin), blocked(false) {}

std::string Card::getCardNumber() const {
    return cardNumber;
}

bool Card::validatePIN(const std::string& inputPIN) const {
    return !blocked && inputPIN == pin;
}

bool Card::isBlocked() const {
    return blocked;
}

void Card::blockCard() {
    blocked = true;
}
