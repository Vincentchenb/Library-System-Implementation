#include "user.h"

User::User(const QString& userName, UserType type):userName(userName), type(type)
{}

User::~User() = default;

const QString& User::getName() const {return userName;}
UserType User::getType() const {return type;}


Patron::Patron(const QString& userName):User(userName, UserType::Patron)
{}

const QVector<int> Patron::getBorrowedItems() const {return borrowedItems;}
const QVector<int> Patron::getHoldItems() const {return holdItems;}

void Patron::addBorrowedItem(int itemId)
{
    if (!borrowedItems.contains(itemId))
        borrowedItems.append(itemId);
}
void Patron::removeBorrowedItem(int itemId) {borrowedItems.removeAll(itemId);}

int Patron::borrowedCount() const {return borrowedItems.size();}
bool Patron::hasBorrowedItem(int itemId) const {return borrowedItems.contains(itemId);}

void Patron::addHoldItem(int itemId)
{
    if (!holdItems.contains(itemId))
        holdItems.append(itemId);
}
void Patron::removeHoldItem(int itemId) {holdItems.removeAll(itemId);}
bool Patron::hasHoldItem(int itemId) const {return holdItems.contains(itemId);}