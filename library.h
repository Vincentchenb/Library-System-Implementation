#ifndef LIBRARY_H
#define LIBRARY_H

#include "item.h"
#include "user.h"

#include <QVector>
#include <QMap>

#include <QtSql/QSqlDatabase>
#include <QtSql/QSqlQuery>
#include <QtSql/QSqlError>

class Library
{
    private:
        Library();
        ~Library();

        Library(const Library&) = delete;
        Library& operator=(const Library&) = delete;

        QVector<Item*> items;
        QVector<User*> users;

        //DB
        QSqlDatabase db;
        bool dbOpen = false;

        QMap<int, User*> usersById;
        QMap<int, Item*> itemsById;

        int getUserId(const User* user) const;
        int getItemId(const Item* item) const;

        //init DB when build
        bool initialDBIfNone();
        bool initialDataIfEmpty();

    public: 
        static Library& instance();

        const QVector<Item*>& getItems() const;
        const QVector<User*>& getUsers() const;
        QVector<Item*>& getItems_();
        QVector<User*>& getUsers_();

        User* findUserByName(const QString& name) const;
        Item* findItemById(int id) const;

        void initLib();
        bool openDatabase(const QString& path);

        bool loadUsers();
        bool loadItems();
        bool loadLoansAndHolds();

        // Patron method
        bool borrowItem(Patron*, Item*);
        bool returnItem(Patron*, Item*);
        bool addHold(Patron*, Item*);
        bool cancelHold(Patron*, Item*);

        QVector<Item*> getAvailableHoldsForPatron(Patron* patron) const;

        // Librarian method
        QVector<Patron*> searchPatronsByName(const QString& keyword) const;
        bool removeItem(Item* item);
        Item* createItem(ItemType type,
                          const QString& title,
                          const QString& creator,
                          const QString& dewey,
                          const QString& issueNumber,
                          const QDate& publicationDate,
                          const QString& genre,
                          const QString& rating);

};

#endif // LIBRARY_H
