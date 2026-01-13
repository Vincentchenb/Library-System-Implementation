#include "item.h"

Item::Item(int id, const QString& title, const QString& creator, ItemType type)
    :id(id), title(title), creator(creator), type(type), status(ItemStatus::Available), dueDate(){}

Item::~Item() = default;

int Item::getId() const {return id;}
const QString& Item::getTitle() const {return title;}
const QString& Item::getCreator() const {return creator;}
ItemType Item::getType() const {return type;}
ItemStatus Item::getStatus() const {return status;}

void Item::setStatus(ItemStatus s) {status = s;}


const QQueue<Patron*>& Item::getHoldQueue() const {return holdQueue;}

void Item::addHold(Patron* patron)
{
    if (!patron) return;

    if (getHoldPosition(patron) != -1) return;

    holdQueue.enqueue(patron);
}

void Item::removeHold(Patron* patron)
{
    if (!patron) return;

    QQueue<Patron*> tempQueue;
    while (!holdQueue.isEmpty())
    {
        Patron* p = holdQueue.dequeue();
        if (p != patron)
            tempQueue.enqueue(p);
    }
    holdQueue = tempQueue;
}

int Item::getHoldPosition(Patron* patron) const
{
    if (!patron) return -1;

    for (int i = 0; i < holdQueue.size(); ++i)
    {
        if (holdQueue.at(i) == patron)
            return i;
    }
    return -1;
}

bool Item::isFirstInHoldQueue(Patron* patron) const
{
    if (!patron || holdQueue.isEmpty())
        return false;

    return holdQueue.head() == patron;
}

Patron* Item::getFirstPatronInHoldQueue() const
{
    if (holdQueue.isEmpty())
        return nullptr;

    return holdQueue.head();
}

bool Item::hasHolds() const {return !holdQueue.isEmpty();}

const QString& Item::getDewey() const {return dewey;}
void Item::setDewey(const QString& d) {dewey = d;}

const QString& Item::getIssueNumber() const {return issueNumber;}
void Item::setIssueNumber(const QString& issue) {issueNumber = issue;}

const QDate& Item::getPublicationDate() const {return publicationDate;}
void Item::setPublicationDate(const QDate& date) {publicationDate = date;}

const QString& Item::getGenre() const {return genre;}
void Item::setGenre(const QString& g) {genre = g;}

const QString& Item::getRating() const {return rating;}
void Item::setRating(const QString& r) {rating = r;}

const QDate& Item::getDueDate() const {return dueDate;}
void Item::setDueDate(const QDate& date) {dueDate = date;}


FictionBook::FictionBook(int id, const QString& title, const QString& author)
    :Item(id, title, author, ItemType::FictionBook){}

NonFictionBook::NonFictionBook(int id, const QString& title, const QString& author, const QString& dewey)
    :Item(id, title, author, ItemType::NonFictionBook) {setDewey(dewey);}

Magazine::Magazine(int id, const QString& title, const QString& publisher, const QString& issueNumber, const QDate& publicationDate)
    :Item(id, title, publisher, ItemType::Magazine)
{
    setIssueNumber(issueNumber);
    setPublicationDate(publicationDate);
}

Movie::Movie(int id, const QString& title, const QString& director, const QString& genre, const QString& rating)
    :Item(id, title, director, ItemType::Movie)
{
    setGenre(genre);
    setRating(rating);
}

VideoGame::VideoGame(int id, const QString& title, const QString& studio, const QString& genre, const QString& rating)
    :Item(id, title, studio, ItemType::VideoGame)
{
    setGenre(genre);
    setRating(rating);
}

