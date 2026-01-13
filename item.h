#ifndef ITEM_H
#define ITEM_H

#include <QString>
#include <QDate>
#include <QQueue>

class Patron;

enum class ItemType
{
    FictionBook,
    NonFictionBook,
    Magazine,
    Movie,
    VideoGame
};

enum class ItemStatus
{
    Available,
    CheckedOut
};

class Item
{
    private:
        int id;
        QString title;
        QString creator;
        ItemType type;
        ItemStatus status;

        QQueue<Patron*> holdQueue;

        QString dewey;
        QString issueNumber;
        QDate   publicationDate;
        QString genre;
        QString rating;
       
        QDate   dueDate;
        Patron* availableForHoldPatron;

    public:
        Item(int id, const QString& title, const QString& creator, ItemType type);
        virtual ~Item();

        int getId() const;
        const QString& getTitle() const;
        const QString& getCreator() const;
        ItemType getType() const;

        ItemStatus getStatus() const;
        void setStatus(ItemStatus status);

        const QQueue<Patron*>& getHoldQueue() const;
        void addHold(Patron* patron);
        void removeHold(Patron* patron);
        int  getHoldPosition(Patron* patron) const;
        bool hasHolds() const;
        

        const QString& getDewey() const;
        void setDewey(const QString& d);

        const QString& getIssueNumber() const;
        void setIssueNumber(const QString& issue);

        const QDate& getPublicationDate() const;
        void setPublicationDate(const QDate& date);

        const QString& getGenre() const;
        void setGenre(const QString& g);

        const QString& getRating() const;
        void setRating(const QString& r);

        const QDate& getDueDate() const;
        void setDueDate(const QDate& date);

        bool isFirstInHoldQueue(Patron* patron) const;
        // return the patron that has the first position in the hold queue
        Patron* getFirstPatronInHoldQueue() const;
};


class FictionBook : public Item
{
    public:
        FictionBook(int id, const QString& title, const QString& author);
};

class NonFictionBook : public Item
{
    public:
        NonFictionBook(int id, const QString& title, const QString& author, const QString& dewey);
};

class Magazine : public Item
{
    public:
        Magazine(int id, const QString& title, const QString& publisher, const QString& issueNumber, const QDate& publicationDate);
};

class Movie : public Item
{
    public:
        Movie(int id, const QString& title, const QString& director, const QString& genre, const QString& rating);
};

class VideoGame : public Item
{
    public:
        VideoGame(int id, const QString& title, const QString& studio, const QString& genre, const QString& rating);
};

#endif // ITEM_H
