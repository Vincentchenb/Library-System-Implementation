#include "library.h"

#include <QString>
#include <QCoreApplication>
#include <QDate>
#include <QDebug>


Library& Library::instance()
{
    static Library inst;
    return inst;
}

Library::Library() = default;

Library::~Library()
{
    for (Item* i : items)
        delete i;
    for (User* u : users)
        delete u;

    if (dbOpen) {db.close();}
}

const QVector<Item*>& Library::getItems() const {return items;}
const QVector<User*>& Library::getUsers() const {return users;}

QVector<Item*>& Library::getItems_() {return items;}
QVector<User*>& Library::getUsers_() {return users;}

User* Library::findUserByName(const QString& name) const
{
    for (User* u : users)
    {
        if (u->getName().compare(name, Qt::CaseInsensitive) == 0)
            return u;
    }
    return nullptr;
}

Item* Library::findItemById(int id) const
{
    for (Item* i : items)
    {
        if (i->getId() == id)
            return i;
    }
    return nullptr;
}

void Library::initLib()
{
    if (!items.isEmpty() || !users.isEmpty())
        return;

    QString dbPath = QCoreApplication::applicationDirPath() + "/hinlibs.sqlite3";
    // qDebug() << "HinLIBS DB path =" << dbPath; 

    if (!openDatabase(dbPath))
    {
        qWarning() << "Failed to open database at" << dbPath;
        return;
    }
    if (!initialDBIfNone())
    {
        qWarning() << "Failed to ensure DB schema";
        return;
    }
    if (!initialDataIfEmpty())
    {
        qWarning() << "Failed to init data";
    }

    // load users / items / holds from DB
    if (!loadUsers()) {qWarning() << "Failed to load users from DB";}
    if (!loadItems()) {qWarning() << "Failed to load items from DB";}
    if (!loadLoansAndHolds()) {qWarning() << "Failed to load loans/holds from DB";}

    // int id = 1;
    // //Fiction
    // items.append(new FictionBook(id++, "Fiction_01", "Auth_F_01"));
    // items.append(new FictionBook(id++, "Fiction_02", "Auth_F_02"));
    // items.append(new FictionBook(id++, "Fiction_03", "Auth_F_03"));
    // items.append(new FictionBook(id++, "Fiction_04", "Auth_F_04"));
    // items.append(new FictionBook(id++, "Fiction_05", "Auth_F_05"));
    // findItemById(4)->setStatus(ItemStatus::CheckedOut);
    // findItemById(5)->setStatus(ItemStatus::CheckedOut);

    // //Non-Fiction
    // items.append(new NonFictionBook(id++, "NonFic_01", "Auth_NF_01", "111.11"));
    // items.append(new NonFictionBook(id++, "NonFic_02", "Auth_NF_02", "222.11"));
    // items.append(new NonFictionBook(id++, "NonFic_03", "Auth_NF_03", "333.11"));
    // items.append(new NonFictionBook(id++, "NonFic_04", "Auth_NF_04", "114.11"));
    // items.append(new NonFictionBook(id++, "NonFic_05", "Auth_NF_05", "514.11"));
    // findItemById(10)->setStatus(ItemStatus::CheckedOut);

    // //Magazine
    // items.append(new Magazine(id++, "Mag_01", "Auth_Mag_01", "IssuNum_01", QDate(2021, 1, 1)));
    // items.append(new Magazine(id++, "Mag_02", "Auth_Mag_02", "IssuNum_02", QDate(2023, 3, 3)));
    // items.append(new Magazine(id++, "Mag_03", "Auth_Mag_03", "IssuNum_03", QDate(2025, 11, 12)));
    // findItemById(13)->setStatus(ItemStatus::CheckedOut);

    // //Movie
    // items.append(new Movie(id++, "Movie_01", "Auth_Mov_01", "Sci-Fi", "PG-13"));
    // items.append(new Movie(id++, "Movie_02", "Auth_Mov_02", "Not Sci-Fi", "PG-16"));
    // items.append(new Movie(id++, "Movie_03", "Auth_Mov_03", "Not Not Sci-Fi", "R"));
    // findItemById(16)->setStatus(ItemStatus::CheckedOut);

    // //Games
    // items.append(new VideoGame(id++, "Game_01", "Auth_Game_01", "Genre_game_01", "Game_rating_01"));
    // items.append(new VideoGame(id++, "Game_02", "Auth_Game_02", "Genre_game_02", "Game_rating_02"));
    // items.append(new VideoGame(id++, "Game_03", "Auth_Game_03", "Genre_game_03", "Game_rating_01"));
    // items.append(new VideoGame(id++, "Game_04", "Auth_Game_04", "Genre_game_04", "Game_rating_02"));

    // //Users
    // users.append(new Patron("Patron_01"));
    // users.append(new Patron("Patron_02"));
    // users.append(new Patron("Patron_03"));
    // users.append(new Patron("Patron_04"));
    // users.append(new Patron("Patron_05"));

    // users.append(new User("Librarian", UserType::Librarian));
    // users.append(new User("Admin_00", UserType::Admin));
}

bool Library::initialDBIfNone()
{
    if (!dbOpen) return false;

    auto exec = [this](const QString& sql) -> bool {
        QSqlQuery q(db);
        if (!q.exec(sql))
        {
            qWarning() << "initialDBIfNone failed for:" << sql
                       << "error:" << q.lastError().text();
            return false;
        }
        return true;
    };

    // users
    if (!exec(
        "CREATE TABLE IF NOT EXISTS users ("
        " id      INTEGER PRIMARY KEY AUTOINCREMENT,"
        " name    TEXT NOT NULL UNIQUE,"
        " type    INTEGER NOT NULL)"
    )) return false;

    // items
    if (!exec(
        "CREATE TABLE IF NOT EXISTS items ("
        " id               INTEGER PRIMARY KEY AUTOINCREMENT,"
        " title            TEXT NOT NULL,"
        " creator          TEXT,"
        " type             INTEGER NOT NULL,"
        " status           INTEGER NOT NULL,"
        " dewey            TEXT,"
        " issue_number     TEXT,"
        " publication_date TEXT,"
        " genre            TEXT,"
        " rating           TEXT,"
        " due_date         TEXT)"
    )) return false;

    // loans
    if (!exec(
        "CREATE TABLE IF NOT EXISTS loans ("
        " id             INTEGER PRIMARY KEY AUTOINCREMENT,"
        " patron_id      INTEGER NOT NULL,"
        " item_id        INTEGER NOT NULL,"
        " checkout_date  TEXT NOT NULL,"
        " due_date       TEXT NOT NULL,"
        " FOREIGN KEY(patron_id) REFERENCES users(id),"
        " FOREIGN KEY(item_id)   REFERENCES items(id))"
    )) return false;

    // holds
    if (!exec(
        "CREATE TABLE IF NOT EXISTS holds ("
        " id         INTEGER PRIMARY KEY AUTOINCREMENT,"
        " patron_id  INTEGER NOT NULL,"
        " item_id    INTEGER NOT NULL,"
        " position   INTEGER NOT NULL,"
        " created_at TEXT NOT NULL,"
        " FOREIGN KEY(patron_id) REFERENCES users(id),"
        " FOREIGN KEY(item_id)   REFERENCES items(id))"
    )) return false;

    return true;
}

bool Library::initialDataIfEmpty()
{
    if (!dbOpen) return false;

    {
        QSqlQuery q(db);
        if (!q.exec("SELECT COUNT(*) FROM users"))
        {
            qWarning() << "initialDataIfEmpty: COUNT(users) failed:"
                       << q.lastError().text();
            return false;
        }
        if (q.next())
        {
            int count = q.value(0).toInt();
            if (count > 0)
                return true;
        }
    }

    if (!db.transaction())
    {
        qWarning() << "initialDataIfEmpty: failed to start transaction";
        return false;
    }

    bool ok = true;

    {
        QSqlQuery q(db);
        q.prepare("INSERT INTO users (name, type) VALUES (?, ?)");

        struct UserSeed { const char* name; int type; };
        const UserSeed seeds[] = {
            {"Patron_01", 0},
            {"Patron_02", 0},
            {"Patron_03", 0},
            {"Patron_04", 0},
            {"Patron_05", 0},
            {"Librarian", 1},
            {"Admin_00", 2},
        };

        for (const auto& us : seeds)
        {
            q.bindValue(0, QString::fromUtf8(us.name));
            q.bindValue(1, us.type);
            if (!q.exec())
            {
                qWarning() << "initialDataIfEmpty: insert user failed:"
                           << us.name << q.lastError().text();
                ok = false;
                break;
            }
        }
    }

    if (ok)
    {
        QSqlQuery q(db);
        q.prepare
        (
            "INSERT INTO items ("
            " id, title, creator, type, status,"
            " dewey, issue_number, publication_date,"
            " genre, rating, due_date"
            ") VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)"
        );

        auto addItem = [&](int id,
                           const QString& title,
                           const QString& creator,
                           int type, int status,
                           const QString& dewey,
                           const QString& issue,
                           const QString& pubDate,
                           const QString& genre,
                           const QString& rating,
                           const QString& dueDate) -> bool
        {
            q.bindValue(0, id);
            q.bindValue(1, title);
            q.bindValue(2, creator);
            q.bindValue(3, type);
            q.bindValue(4, status);
            q.bindValue(5, dewey.isEmpty() ? QVariant(QVariant::String) : QVariant(dewey));
            q.bindValue(6, issue.isEmpty() ? QVariant(QVariant::String) : QVariant(issue));
            q.bindValue(7, pubDate.isEmpty() ? QVariant(QVariant::String) : QVariant(pubDate));
            q.bindValue(8, genre.isEmpty() ? QVariant(QVariant::String) : QVariant(genre));
            q.bindValue(9, rating.isEmpty() ? QVariant(QVariant::String) : QVariant(rating));
            q.bindValue(10, dueDate.isEmpty() ? QVariant(QVariant::String) : QVariant(dueDate));

            if (!q.exec())
            {
                qWarning() << "initialDataIfEmpty: insert item failed:"
                           << title << q.lastError().text();
                return false;
            }
            return true;
        };

        int id = 1;

        // Fiction 1-5
        ok = ok && addItem(id++, "Fiction_01", "Auth_F_01", 0, 0, "", "", "", "", "", "");
        ok = ok && addItem(id++, "Fiction_02", "Auth_F_02", 0, 0, "", "", "", "", "", "");
        ok = ok && addItem(id++, "Fiction_03", "Auth_F_03", 0, 0, "", "", "", "", "", "");
        ok = ok && addItem(id++, "Fiction_04", "Auth_F_04", 0, 0, "", "", "", "", "", "");
        ok = ok && addItem(id++, "Fiction_05", "Auth_F_05", 0, 0, "", "", "", "", "", "");

        // NonFic 6-10
        ok = ok && addItem(id++, "NonFic_01", "Auth_NF_01", 1, 0, "111.11", "", "", "", "", "");
        ok = ok && addItem(id++, "NonFic_02", "Auth_NF_02", 1, 0, "222.11", "", "", "", "", "");
        ok = ok && addItem(id++, "NonFic_03", "Auth_NF_03", 1, 0, "333.11", "", "", "", "", "");
        ok = ok && addItem(id++, "NonFic_04", "Auth_NF_04", 1, 0, "114.11", "", "", "", "", "");
        ok = ok && addItem(id++, "NonFic_05", "Auth_NF_05", 1, 0, "514.11", "", "", "", "", "");

        // Mag 11-13
        ok = ok && addItem(id++, "Mag_01", "Auth_Mag_01", 2, 0, "", "IssuNum_01", "2021-01-01", "", "", "");
        ok = ok && addItem(id++, "Mag_02", "Auth_Mag_02", 2, 0, "", "IssuNum_02", "2023-03-03", "", "", "");
        ok = ok && addItem(id++, "Mag_03", "Auth_Mag_03", 2, 0, "", "IssuNum_03", "2025-11-12", "", "", "");

        // Movie 14-16
        ok = ok && addItem(id++, "Movie_01", "Auth_Mov_01", 3, 0, "", "", "", "Sci-Fi", "PG-13", "");
        ok = ok && addItem(id++, "Movie_02", "Auth_Mov_02", 3, 0, "", "", "", "Not Sci-Fi", "PG-16", "");
        ok = ok && addItem(id++, "Movie_03", "Auth_Mov_03", 3, 0, "", "", "", "Not Not Sci-Fi", "R", "");

        // Game 17-20
        ok = ok && addItem(id++, "Game_01", "Auth_Game_01", 4, 0, "", "", "", "Genre_game_01", "Game_rating_01", "");
        ok = ok && addItem(id++, "Game_02", "Auth_Game_02", 4, 0, "", "", "", "Genre_game_02", "Game_rating_02", "");
        ok = ok && addItem(id++, "Game_03", "Auth_Game_03", 4, 0, "", "", "", "Genre_game_03", "Game_rating_01", "");
        ok = ok && addItem(id++, "Game_04", "Auth_Game_04", 4, 0, "", "", "", "Genre_game_04", "Game_rating_02", "");
    }

    if (ok)
    {
        if (!db.commit())
        {
            qWarning() << "initialDataIfEmpty: commit failed:" << db.lastError().text();
            return false;
        }
        return true;
    }
    else
    {
        db.rollback();
        return false;
    }
}

bool Library::openDatabase(const QString& path)
{
    if (dbOpen)
        return true;

    db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName(path);

    if (!db.open())
    {
        qWarning() << "QSQLITE open error:" << db.lastError().text();
        dbOpen = false;
        return false;
    }

    dbOpen = true;
    return true;
}

bool Library::loadUsers()
{
    if (!dbOpen) return false;

    users.clear();
    usersById.clear();

    QSqlQuery q(db);
    if (!q.exec("SELECT id, name, type FROM users"))
    {
        qWarning() << "loadUsers query error:" << q.lastError().text();
        return false;
    }

    while (q.next()) {
        int id        = q.value(0).toInt();
        QString name  = q.value(1).toString();
        int typeValue = q.value(2).toInt();

        User* u = nullptr;
        UserType t = static_cast<UserType>(typeValue);

        if (t == UserType::Patron)
        {
            Patron* p = new Patron(name);
            u = p;
        }
        else {u = new User(name, t);}

        users.append(u);
        usersById.insert(id, u);
    }

    return true;
}

bool Library::loadItems()
{
    if (!dbOpen) return false;

    items.clear();
    itemsById.clear();

    QSqlQuery q(db);
    if (!q.exec("SELECT id, title, creator, type, status, dewey, "
                "issue_number, publication_date, genre, rating, due_date "
                "FROM items")){
        qWarning() << "loadItems query error:" << q.lastError().text();
        return false;
    }

    while (q.next()) {
        int id          = q.value(0).toInt();
        QString title   = q.value(1).toString();
        QString creator = q.value(2).toString();
        int typeValue   = q.value(3).toInt();
        int statusValue = q.value(4).toInt();
        QString dewey   = q.value(5).toString();
        QString issue   = q.value(6).toString();
        QString pubStr  = q.value(7).toString();
        QString genre   = q.value(8).toString();
        QString rating  = q.value(9).toString();
        QString dueStr  = q.value(10).toString();

        ItemType   type = static_cast<ItemType>(typeValue);
        ItemStatus st   = static_cast<ItemStatus>(statusValue);

        QDate pubDate;
        if (!pubStr.isEmpty()) {pubDate = QDate::fromString(pubStr, Qt::ISODate);}

        QDate dueDate;
        if (!dueStr.isEmpty()) {dueDate = QDate::fromString(dueStr, Qt::ISODate);}

        Item* item = nullptr;

        switch(type)
        {
            case ItemType::FictionBook:
                item = new FictionBook(id, title, creator);
                break;

            case ItemType::NonFictionBook:
                item = new NonFictionBook(id, title, creator, dewey);
                break;

            case ItemType::Magazine:
                item = new Magazine(id, title, creator, issue, pubDate);
                break;

            case ItemType::Movie:
                item = new Movie(id, title, creator, genre, rating);
                break;

            case ItemType::VideoGame:
                item = new VideoGame(id, title, creator, genre, rating);
                break;
        }

        if(!item) continue;

        item->setStatus(st);

        if(dueDate.isValid()){item->setDueDate(dueDate);}

        items.append(item);
        itemsById.insert(id, item);
    }

    return true;
}

bool Library::loadLoansAndHolds()
{
    if (!dbOpen) return false;

    //load loans
    QSqlQuery qLoans(db);
    if (!qLoans.exec("SELECT patron_id, item_id, due_date FROM loans")) {
        qWarning() << "loadLoans query error:" << qLoans.lastError().text();
        return false;
    }

    while (qLoans.next())
    {
        int patronId = qLoans.value(0).toInt();
        int itemId   = qLoans.value(1).toInt();
        QString dueStr = qLoans.value(2).toString();

        User* u  = usersById.value(patronId, nullptr);
        Item* it = itemsById.value(itemId, nullptr);
        if (!u || !it) continue;

        Patron* p = dynamic_cast<Patron*>(u);
        if (!p) continue;

        QDate due;
        if (!dueStr.isEmpty()) {due = QDate::fromString(dueStr, Qt::ISODate);}

        p->addBorrowedItem(itemId);
        it->setStatus(ItemStatus::CheckedOut);
        if (due.isValid()) {it->setDueDate(due);}
    }

    //load holds
    QSqlQuery qHolds(db);
    if (!qHolds.exec("SELECT patron_id, item_id "
                     "FROM holds ORDER BY item_id ASC, position ASC")) {
        qWarning() << "loadHolds query error:" << qHolds.lastError().text();
        return false;
    }

    while (qHolds.next())
    {
        int patronId = qHolds.value(0).toInt();
        int itemId   = qHolds.value(1).toInt();

        User* u  = usersById.value(patronId, nullptr);
        Item* it = itemsById.value(itemId, nullptr);
        if (!u || !it) continue;

        Patron* p = dynamic_cast<Patron*>(u);
        if (!p) continue;

        it->addHold(p);
        p->addHoldItem(itemId);
    }

    return true;
}

//Helper func: pointer -> DB id 
int Library::getUserId(const User* user) const
{
    if (!user) return -1;

    for (auto it = usersById.constBegin(); it != usersById.constEnd(); ++it)
    {
        if (it.value() == user)
            return it.key();
    }
    return -1;
}
int Library::getItemId(const Item* item) const
{
    if (!item) return -1;

    for (auto it = itemsById.constBegin(); it != itemsById.constEnd(); ++it)
    {
        if (it.value() == item)
            return it.key();
    }
    return -1;
}

bool Library::borrowItem(Patron* patron, Item* item)
{
    if (!dbOpen || !patron || !item)
        return false;

    const int itemId   = getItemId(item);
    const int patronId = getUserId(patron);

    if (itemId == -1 || patronId == -1)
        return false;

    // 3 borrow max
    if (patron->borrowedCount() >= 3)
        return false;

    if (patron->hasBorrowedItem(itemId))
        return false;

    if (item->getStatus() != ItemStatus::Available)
        return false;

    if (item->hasHolds())
    {
        const QQueue<Patron*>& queue = item->getHoldQueue();
        if (!queue.isEmpty() && queue.head() != patron)
        {
            return false;
        }

        if (!queue.isEmpty() && queue.head() == patron)
        {
            item->removeHold(patron);
            patron->removeHoldItem(itemId);

            QSqlQuery qDelHold(db);
            qDelHold.prepare("DELETE FROM holds WHERE patron_id = ? AND item_id = ?");
            qDelHold.addBindValue(patronId);
            qDelHold.addBindValue(itemId);
            if (!qDelHold.exec())
            {
                qWarning() << "borrowItem: delete hold failed:" << qDelHold.lastError().text();
            }
        }
    }

    const QDate checkoutDate = QDate::currentDate();
    const QDate dueDate      = checkoutDate.addDays(14);

    QSqlQuery qLoan(db);
    qLoan.prepare(
        "INSERT INTO loans (patron_id, item_id, checkout_date, due_date) "
        "VALUES (?, ?, ?, ?)");
    qLoan.addBindValue(patronId);
    qLoan.addBindValue(itemId);
    qLoan.addBindValue(checkoutDate.toString(Qt::ISODate));
    qLoan.addBindValue(dueDate.toString(Qt::ISODate));

    if (!qLoan.exec())
    {
        qWarning() << "borrowItem: insert into loans failed:" << qLoan.lastError().text();
        return false;
    }

    QSqlQuery qItem(db);
    qItem.prepare("UPDATE items SET status = ?, due_date = ? WHERE id = ?");
    qItem.addBindValue(static_cast<int>(ItemStatus::CheckedOut));
    qItem.addBindValue(dueDate.toString(Qt::ISODate));
    qItem.addBindValue(itemId);

    // rollback
    if (!qItem.exec())
    {
        qWarning() << "borrowItem: update items failed:" << qItem.lastError().text();

        QSqlQuery qRollback(db);
        qRollback.prepare("DELETE FROM loans WHERE patron_id = ? AND item_id = ?");
        qRollback.addBindValue(patronId);
        qRollback.addBindValue(itemId);
        qRollback.exec();

        return false;
    }

    patron->addBorrowedItem(itemId);
    item->setStatus(ItemStatus::CheckedOut);
    item->setDueDate(dueDate);

    return true;
}

bool Library::returnItem(Patron* patron, Item* item)
{
    if (!dbOpen || !patron || !item)
        return false;

    const int itemId   = getItemId(item);
    const int patronId = getUserId(patron);

    if (itemId == -1 || patronId == -1)
        return false;
    if (!patron->hasBorrowedItem(itemId))
        return false;

    QSqlQuery qLoan(db);
    qLoan.prepare("DELETE FROM loans WHERE patron_id = ? AND item_id = ?");
    qLoan.addBindValue(patronId);
    qLoan.addBindValue(itemId);

    if (!qLoan.exec())
    {
        qWarning() << "returnItem: delete from loans failed:" << qLoan.lastError().text();
        return false;
    }

    QSqlQuery qItem(db);
    qItem.prepare("UPDATE items SET status = ?, due_date = ? WHERE id = ?");
    qItem.addBindValue(static_cast<int>(ItemStatus::Available));
    qItem.addBindValue(QString());
    qItem.addBindValue(itemId);

    if (!qItem.exec())
    {
        qWarning() << "returnItem: update items failed:" << qItem.lastError().text();
        return false;
    }

    patron->removeBorrowedItem(itemId);
    item->setStatus(ItemStatus::Available);
    item->setDueDate(QDate());

    return true;
}

bool Library::addHold(Patron* patron, Item* item)
{
    if (!dbOpen || !patron || !item)
        return false;

    int patronId = getUserId(patron);
    int itemId   = getItemId(item);
    
    if (patronId <= 0 || itemId <= 0)
        return false;
    if (patron->hasBorrowedItem(itemId))
        return false;
    if (patron->hasHoldItem(itemId))
        return false;

    if (!db.transaction())
    {
        qWarning() << "addHold: failed to start transaction";
        return false;
    }

    int newPos = 1;
    {
        QSqlQuery q(db);
        q.prepare("SELECT COALESCE(MAX(position), 0) FROM holds WHERE item_id = ?");
        q.addBindValue(itemId);
        if (!q.exec())
        {
            qWarning() << "addHold: SELECT MAX(position) failed:"
                       << q.lastError().text();
            db.rollback();
            return false;
        }
        if (q.next())
        {
            int maxPos = q.value(0).toInt();
            newPos = maxPos + 1;
        }
    }

    {
        QSqlQuery q(db);
        q.prepare(
            "INSERT INTO holds (patron_id, item_id, position, created_at) "
            "VALUES (?, ?, ?, ?)"
        );

        q.addBindValue(patronId);
        q.addBindValue(itemId);
        q.addBindValue(newPos);

        QString nowStr = QDateTime::currentDateTime().toString(Qt::ISODate);
        q.addBindValue(nowStr);

        if (!q.exec())
        {
            qWarning() << "addHold: insert into holds failed:"
                       << q.lastError().text();
            db.rollback();
            return false;
        }
    }

    if (!db.commit())
    {
        qWarning() << "addHold: commit failed:" << db.lastError().text();
        return false;
    }

    item->addHold(patron);
    patron->addHoldItem(itemId);

    return true;
}

bool Library::cancelHold(Patron* patron, Item* item)
{
    if (!dbOpen || !patron || !item)
        return false;

    const int itemId   = getItemId(item);
    const int patronId = getUserId(patron);

    if (itemId == -1 || patronId == -1)
        return false;
    if (!patron->hasHoldItem(itemId))
        return false;

    QSqlQuery q(db);
    q.prepare("DELETE FROM holds WHERE patron_id = ? AND item_id = ?");
    q.addBindValue(patronId);
    q.addBindValue(itemId);

    if (!q.exec())
    {
        qWarning() << "cancelHold: delete from holds failed:" << q.lastError().text();
        return false;
    }

    item->removeHold(patron);
    patron->removeHoldItem(itemId);

    return true;
}

QVector<Patron*> Library::searchPatronsByName(const QString& keyword) const
{
    QVector<Patron*> result;
    QString key = keyword.trimmed();

    for (User* u : users)
    {
        if (!u) continue;
        if (u->getType() != UserType::Patron)
            continue;

        Patron* p = dynamic_cast<Patron*>(u);
        if (!p) continue;

        if (key.isEmpty() ||
            p->getName().contains(key, Qt::CaseInsensitive))
        {
            result.append(p);
        }
    }

    return result;
}

QVector<Item*> Library::getAvailableHoldsForPatron(Patron* patron) const
{
    QVector<Item*> availableHolds;

    if (!patron) return availableHolds;

    const QVector<int> holdItems = patron->getHoldItems();

    for (int itemId : holdItems)
    {
        Item* item = findItemById(itemId);
        if (item &&
            item->getStatus() == ItemStatus::Available &&
            item->hasHolds() &&
            item->isFirstInHoldQueue(patron))
        {
            availableHolds.append(item);
        }
    }

    return availableHolds;
}

Item* Library::createItem(ItemType type,
                          const QString& title,
                          const QString& creator,
                          const QString& dewey,
                          const QString& issueNumber,
                          const QDate& publicationDate,
                          const QString& genre,
                          const QString& rating)
{
    if (!dbOpen)
        return nullptr;

    if (title.trimmed().isEmpty())
        return nullptr;

    // default as available
    ItemStatus status = ItemStatus::Available;

    QSqlQuery q(db);
    q.prepare(
        "INSERT INTO items ("
        " title, creator, type, status, dewey, issue_number, "
        " publication_date, genre, rating, due_date"
        ") VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?)"
    );

    q.addBindValue(title.trimmed());
    q.addBindValue(creator.trimmed());
    q.addBindValue(static_cast<int>(type));
    q.addBindValue(static_cast<int>(status));

    auto bindNullable = [&](const QString& s) {
        if (s.trimmed().isEmpty())
            q.addBindValue(QVariant(QVariant::String));
        else
            q.addBindValue(s.trimmed());
    };

    bindNullable(dewey);
    bindNullable(issueNumber);

    q.addBindValue(QVariant(QVariant::String));

    bindNullable(genre);
    bindNullable(rating);

    q.addBindValue(QVariant(QVariant::String));

    if (!q.exec())
    {
        qWarning() << "createItem: insert into items failed:"
                   << q.lastError().text();
        return nullptr;
    }

    bool ok = false;
    int newId = q.lastInsertId().toInt(&ok);
    if (!ok || newId <= 0)
    {
        qWarning() << "createItem: invalid lastInsertId";
        return nullptr;
    }

    Item* item = nullptr;

    switch (type)
    {
    case ItemType::FictionBook:
        item = new FictionBook(newId, title, creator);
        break;

    case ItemType::NonFictionBook:
        item = new NonFictionBook(newId, title, creator, dewey);
        break;

    case ItemType::Magazine:
        item = new Magazine(newId, title, creator, issueNumber, publicationDate);
        break;

    case ItemType::Movie:
        item = new Movie(newId, title, creator, genre, rating);
        break;

    case ItemType::VideoGame:
        item = new VideoGame(newId, title, creator, genre, rating);
        break;

    default:
        break;
    }

    if (!item)
    {
        QSqlQuery qDel(db);
        qDel.prepare("DELETE FROM items WHERE id = ?");
        qDel.addBindValue(newId);
        qDel.exec();

        return nullptr;
    }

    item->setStatus(status);

    items.append(item);
    itemsById.insert(newId, item);

    return item;
}


bool Library::removeItem(Item* item)
{
    if (!dbOpen || !item)
        return false;

    int itemId = getItemId(item);
    if (itemId <= 0)
        return false;

    // cannot remove borred/hold item
    if (item->getStatus() != ItemStatus::Available)
        return false;
    if (item->hasHolds())
        return false;

    if (!db.transaction())
    {
        qWarning() << "removeItem: failed to start transaction";
        return false;
    }

    bool ok = true;

    // remove from loans table
    {
        QSqlQuery q(db);
        q.prepare("DELETE FROM loans WHERE item_id = ?");
        q.addBindValue(itemId);
        if (!q.exec())
        {
            qWarning() << "removeItem: delete from loans failed:"
                       << q.lastError().text();
            ok = false;
        }
    }

    // remove from holds
    if (ok)
    {
        QSqlQuery q(db);
        q.prepare("DELETE FROM holds WHERE item_id = ?");
        q.addBindValue(itemId);
        if (!q.exec())
        {
            qWarning() << "removeItem: delete from holds failed:"
                       << q.lastError().text();
            ok = false;
        }
    }

    // remove from items
    if (ok)
    {
        QSqlQuery q(db);
        q.prepare("DELETE FROM items WHERE id = ?");
        q.addBindValue(itemId);
        if (!q.exec())
        {
            qWarning() << "removeItem: delete from items failed:"
                       << q.lastError().text();
            ok = false;
        }
    }

    // rollback if failed
    if (ok)
    {
        if (!db.commit())
        {
            qWarning() << "removeItem: commit failed:" << db.lastError().text();
            ok = false;
        }
    }
    else
    {
        db.rollback();
    }

    if (!ok)
        return false;

    for (User* u : users)
    {
        Patron* p = dynamic_cast<Patron*>(u);
        if (!p) continue;

        if (p->hasBorrowedItem(itemId))
            p->removeBorrowedItem(itemId);
        if (p->hasHoldItem(itemId))
            p->removeHoldItem(itemId);
    }

    itemsById.remove(itemId);

    for (int i = 0; i < items.size(); ++i)
    {
        if (items[i] == item)
        {
            items.remove(i);
            break;
        }
    }

    delete item;
    return true;
}


