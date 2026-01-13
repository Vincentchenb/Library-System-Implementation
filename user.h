#ifndef USER_H
#define USER_H

#include <QString>
#include <QVector>

enum class UserType
{
    Patron,
    Librarian,
    Admin
};

class User
{
    private:
        QString userName;
        UserType type;

    public: 
        User(const QString& userName, UserType type);
        virtual ~User();

    const QString& getName() const;
    UserType getType() const;
};

class Patron : public User 
{
    private:
        QVector<int> borrowedItems;
        QVector<int> holdItems;

    public:
        Patron(const QString& userName);

    const QVector<int> getBorrowedItems() const;
    const QVector<int> getHoldItems() const;

    void addBorrowedItem(int itemId);
    void removeBorrowedItem(int itemId);
    
    int  borrowedCount() const;
    bool hasBorrowedItem(int itemId) const;

    void addHoldItem(int itemId);
    void removeHoldItem(int itemId);
    bool hasHoldItem(int itemId) const;
       
};

#endif // USER_H
