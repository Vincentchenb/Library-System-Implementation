#include "patronwindow.h"
#include "ui_patronwindow.h"

#include <QMessageBox>
//#include <QTableWidget>
//#include <QTableWidgetItem>
#include <QHeaderView>
#include <QDate>

#include "library.h"

PatronWindow::PatronWindow(Patron* patron, QWidget *parent):
    QMainWindow(parent),
    ui(new Ui::PatronWindow),
    patron(patron)
{
    ui->setupUi(this);

    setWindowTitle(QString("HinLIBS - Patron: %1").arg(patron->getName()));

    ui->tableCatalogue->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->tableCatalogue->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableCatalogue->setSelectionMode(QAbstractItemView::SingleSelection);

    ui->tableLoans->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->tableLoans->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableLoans->setSelectionMode(QAbstractItemView::SingleSelection);

    ui->tableHolds->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->tableHolds->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableHolds->setSelectionMode(QAbstractItemView::SingleSelection);

    refreshAll();

    checkAvailableHoldsOnLogin();
}

PatronWindow::~PatronWindow() {delete ui;}

// FR-2
QString PatronWindow::typeToString(ItemType t) const
{
    switch (t)
    {
    case ItemType::FictionBook:    return "Fiction Book";
    case ItemType::NonFictionBook: return "Non-Fiction Book";
    case ItemType::Magazine:       return "Magazine";
    case ItemType::Movie:          return "Movie";
    case ItemType::VideoGame:      return "Video Game";
    }
    return "Unknown";
}

// Converts ItemStatus enum to user-friendly string for display
QString PatronWindow::statusToString(ItemStatus s) const
{
    return (s == ItemStatus::Available) ? "Available" : "Checked Out";
}

// Refreshes all displays: catalogue, loans, and holds
void PatronWindow::refreshAll()
{
    refreshCatalogue();
    refreshAccount();
}

// Updates the catalogue table with all items from the library
void PatronWindow::refreshCatalogue()
{
    const auto& items = Library::instance().getItems();

    ui->tableCatalogue->setRowCount(items.size());

    // Populate table with item data
    for (int row = 0; row < items.size(); ++row)
    {
        Item* it = items.at(row);

        // Basic item information
        ui->tableCatalogue->setItem(row, 0, new QTableWidgetItem(QString::number(it->getId())));
        ui->tableCatalogue->setItem(row, 1, new QTableWidgetItem(it->getTitle()));
        ui->tableCatalogue->setItem(row, 2, new QTableWidgetItem(it->getCreator()));
        ui->tableCatalogue->setItem(row, 3, new QTableWidgetItem(typeToString(it->getType())));
        ui->tableCatalogue->setItem(row, 4, new QTableWidgetItem(statusToString(it->getStatus())));

        // Initialize type-specific columns
        QString col5 = "-";
        QString col6 = "-";
        QString col7 = "-";
        QString col8 = "-";

        // Fill type-specific information based on item type
        switch (it->getType())
        {
        case ItemType::FictionBook:
            break;

        case ItemType::NonFictionBook:
            col5 = it->getDewey();
            break;

        case ItemType::Magazine:
            col7 = it->getIssueNumber();
            if (it->getPublicationDate().isValid())
                col8 = it->getPublicationDate().toString("yyyy-MM-dd");
            break;

        case ItemType::Movie:
        case ItemType::VideoGame:
            col5 = it->getGenre();
            col6 = it->getRating();
            break;
        }

        ui->tableCatalogue->setItem(row, 5, new QTableWidgetItem(col5));
        ui->tableCatalogue->setItem(row, 6, new QTableWidgetItem(col6));
        ui->tableCatalogue->setItem(row, 7, new QTableWidgetItem(col7));
        ui->tableCatalogue->setItem(row, 8, new QTableWidgetItem(col8));
    
    }

    ui->tableCatalogue->resizeRowsToContents();
}

// Updates the account status display with current loans and holds information
void PatronWindow::refreshAccount()
{
    QDate today = QDate::currentDate();

    // Update loans table
    const QVector<int> borrowed = patron->getBorrowedItems();
    ui->tableLoans->setRowCount(borrowed.size());

    for (int row = 0; row < borrowed.size(); ++row)
    {
        int itemId = borrowed.at(row);
        Item* it = Library::instance().findItemById(itemId);
        if (!it) continue;

        // Display loan information
        ui->tableLoans->setItem(row, 0, new QTableWidgetItem(QString::number(it->getId())));
        ui->tableLoans->setItem(row, 1, new QTableWidgetItem(it->getTitle()));

        // Calculate and display due date information
        QDate due = it->getDueDate();
        QString dueStr = due.isValid() ? due.toString("yyyy-MM-dd") : "-";
        QString daysStr = "-";

        if (due.isValid())
        {
            int daysRemaining = today.daysTo(due);
            daysStr = QString::number(daysRemaining);
        }

        ui->tableLoans->setItem(row, 2, new QTableWidgetItem(dueStr));
        ui->tableLoans->setItem(row, 3, new QTableWidgetItem(daysStr));
    }
    ui->tableLoans->resizeRowsToContents();

    // Update holds table
    const QVector<int> holds = patron->getHoldItems();
    ui->tableHolds->setRowCount(holds.size());

    for (int row = 0; row < holds.size(); ++row)
    {
        int itemId = holds.at(row);
        Item* it = Library::instance().findItemById(itemId);
        if (!it) continue;

        // Display hold information
        ui->tableHolds->setItem(row, 0, new QTableWidgetItem(QString::number(it->getId())));
        ui->tableHolds->setItem(row, 1, new QTableWidgetItem(it->getTitle()));

        // Display position in hold queue (1-based for user display)
        int pos = it->getHoldPosition(patron); // 0-based
        QString posStr = (pos >= 0) ? QString::number(pos + 1) : "-";
        ui->tableHolds->setItem(row, 2, new QTableWidgetItem(posStr));
    }
    ui->tableHolds->resizeRowsToContents();
}

// Returns the ID of the currently selected item in the catalogue table
int PatronWindow::selectedCatalogueItemId() const
{
    auto ranges = ui->tableCatalogue->selectedRanges();
    if (ranges.isEmpty()) return -1;

    int row = ranges.first().topRow();
    QTableWidgetItem* idItem = ui->tableCatalogue->item(row, 0);
    if (!idItem) return -1;

    bool ok = false;
    int id = idItem->text().toInt(&ok);
    return ok ? id : -1;
}

// Returns the ID of the currently selected item in the loans table
int PatronWindow::selectedLoanItemId() const
{
    auto ranges = ui->tableLoans->selectedRanges();
    if (ranges.isEmpty()) return -1;

    int row = ranges.first().topRow();
    QTableWidgetItem* idItem = ui->tableLoans->item(row, 0);
    if (!idItem) return -1;

    bool ok = false;
    int id = idItem->text().toInt(&ok);
    return ok ? id : -1;
}

// Returns the ID of the currently selected item in the holds table
int PatronWindow::selectedHoldItemId() const
{
    auto ranges = ui->tableHolds->selectedRanges();
    if (ranges.isEmpty()) return -1;

    int row = ranges.first().topRow();
    QTableWidgetItem* idItem = ui->tableHolds->item(row, 0);
    if (!idItem) return -1;

    bool ok = false;
    int id = idItem->text().toInt(&ok);
    return ok ? id : -1;
}

// Handles borrowing a selected item from the catalogue
void PatronWindow::on_buttonBorrow_clicked()
{
    // Get selected item ID
    int itemId = selectedCatalogueItemId();
    if (itemId == -1)
    {
        QMessageBox::warning(this, "Borrow", "Please select a catalogue item.");
        return;
    }

    // Find the item object
    Item* it = Library::instance().findItemById(itemId);
    if (!it)
    {
        QMessageBox::warning(this, "Borrow", "Selected item not found.");
        return;
    }

    // Check item availability
    if (it->getStatus() != ItemStatus::Available)
    {
        QMessageBox::warning(this, "Borrow", "Item not available.");
        return;
    }

    // Check borrowing limit (max 3 items)
    if (patron->borrowedCount() >= 3)
    {
        QMessageBox::warning(this, "Borrow",
                             "You already have 3 active loans.\n"
                             "You cannot borrow more items.");
        return;
    }

    // D2: hold queue position validation
    if (it->hasHolds())
    {
        const QQueue<Patron*>& queue = it->getHoldQueue();
        if (!queue.isEmpty() && queue.head() != patron)
        {
            QMessageBox::warning(this, "Borrow",
                                 "Another patron has a hold on this item.\n"
                                 "Only the first patron in the hold queue may borrow it.");
            return;
        }
    }

    if (!Library::instance().borrowItem(patron, it))
    {
        QMessageBox::warning(this, "Borrow",
                             "Borrow failed due to a rule violation or database error.");
        return;
    }

    QDate due = it->getDueDate();
    QString dueStr = due.isValid() ? due.toString("yyyy-MM-dd") : "-";

    QMessageBox::information(this, "Borrow",
                             QString("Borrowed \"%1\".\nDue date: %2")
                             .arg(it->getTitle())
                             .arg(due.toString("yyyy-MM-dd")));

    refreshAll();
}

// Handles placing a hold on a checked-out item
void PatronWindow::on_buttonPlaceHold_clicked()
{
    // Get selected item ID
    int itemId = selectedCatalogueItemId();
    if (itemId == -1)
    {
        QMessageBox::warning(this, "Place Hold", "Please select an item in the catalogue.");
        return;
    }

    // Find the item object
    Item* it = Library::instance().findItemById(itemId);
    if (!it)
    {
        QMessageBox::warning(this, "Place Hold", "Selected item not found.");
        return;
    }

    // Check if patron already borrowed this item
    if (patron->hasBorrowedItem(itemId)) // Patron check
        {
            QMessageBox::warning(this, "Place Hold",
                                 "You cannot place a hold on an item you have currently borrowed.");
            return;
        }

    // Holds can only be placed on checked-out items
    if (it->getStatus() != ItemStatus::CheckedOut)
    {
        QMessageBox::warning(this, "Place Hold",
                             "Holds can only be placed on checked-out items.");
        return;
    }

    // Check if patron already has a hold on this item
    if (patron->hasHoldItem(itemId))
    {
        QMessageBox::information(this, "Place Hold",
                                 "You already have a hold on this item.");
        return;
    }

    // Attempt to place the hold
    if (!Library::instance().addHold(patron, it))
    {
        QMessageBox::warning(this, "Place Hold",
                             "Failed to place hold due to a database error.");
        return;
    }

    // Success message with queue position
    int pos = it->getHoldPosition(patron);
    QMessageBox::information(this, "Place Hold",
                             QString("Hold placed on \"%1\".\nYour position in the queue: %2")
                             .arg(it->getTitle())
                             .arg(pos + 1));

    refreshAccount();
}

// Handles returning a borrowed item
void PatronWindow::on_buttonReturn_clicked()
{
    // Get selected loan ID
    int itemId = selectedLoanItemId();
    if (itemId == -1)
    {
        QMessageBox::warning(this, "Return", "Please select a loan to return.");
        return;
    }

    // Find the item object
    Item* it = Library::instance().findItemById(itemId);
    if (!it)
    {
        QMessageBox::warning(this, "Return", "Selected item not found.");
        return;
    }

    // Verify patron actually has this item on loan
    if (!patron->hasBorrowedItem(itemId))
    {
        QMessageBox::warning(this, "Return", "This item is not in your active loans.");
        return;
    }

    if (!Library::instance().returnItem(patron, it))
    {
        QMessageBox::warning(this, "Return",
                             "Return failed due to a database error.");
        return;
    }

    QMessageBox::information(this, "Return",
                             QString("Returned \"%1\".").arg(it->getTitle()));

    refreshAll();
}

//  Handles canceling an existing hold
void PatronWindow::on_buttonCancelHold_clicked()
{
    int itemId = selectedHoldItemId();
    if (itemId == -1)
    {
        QMessageBox::warning(this, "Cancel Hold", "Please select a hold to cancel.");
        return;
    }

    // Find the item object
    Item* it = Library::instance().findItemById(itemId);
    if (!it)
    {
        QMessageBox::warning(this, "Cancel Hold", "Selected item not found.");
        return;
    }

    // Verify patron actually has a hold on this item
    if (!patron->hasHoldItem(itemId))
    {
        QMessageBox::warning(this, "Cancel Hold", "You do not have a hold on this item.");
        return;
    }

    // Attempt to cancel the hold
    if (!Library::instance().cancelHold(patron, it))
    {
        QMessageBox::warning(this, "Cancel Hold",
                             "Failed to cancel hold due to a database error.");
        return;
    }

    QMessageBox::information(this, "Cancel Hold",
                             QString("Hold cancelled for \"%1\".").arg(it->getTitle()));

    refreshAccount();
}

// Handles logout request from patron
void PatronWindow::on_buttonLogout_clicked()
{
    emit logoutRequested();
}

// When the patron logs in, check if their hold is now available and will give a notification
void PatronWindow::checkAvailableHoldsOnLogin()
{
    // Get available holds for this patron
    QVector<Item*> availableHolds = Library::instance().getAvailableHoldsForPatron(patron);

    if (!availableHolds.isEmpty())
    {
        QString message;

        if (availableHolds.size() == 1)
        {
            Item* item = availableHolds.first();
            message = QString("Your hold is now available!\n\n"
                            "Title: %1\n"
                            "Creator: %2\n"
                            "Item ID: %3\n\n"
                            "Please borrow this item soon!")
                    .arg(item->getTitle())
                    .arg(item->getCreator())
                    .arg(item->getId());
        }
        else
        {
            message = QString("You have %1 holds that are now available!\n\n").arg(availableHolds.size());

            for (Item* item : availableHolds)
            {
                message += QString("• %1 (ID: %2)\n")
                          .arg(item->getTitle())
                          .arg(item->getId());
            }

            message += "\nPlease borrow these items soon!";
        }

        QMessageBox::information(this, "Hold Available!", message);
    }
}
