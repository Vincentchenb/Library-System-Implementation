#include "librarianwindow.h"
#include "ui_librarianwindow.h"

#include <QMessageBox>
#include <QHeaderView>
#include <QDate>

#include "library.h"

LibrarianWindow::LibrarianWindow(User* librarian, QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::LibrarianWindow),
    librarianUser(librarian)
{
    ui->setupUi(this);

    setWindowTitle("HinLIBS - Librarian");

    setupCatalogueTable();
    setupLoansTable();

    ui->comboBox->clear();
    ui->comboBox->addItem("FictionBook",     static_cast<int>(ItemType::FictionBook));
    ui->comboBox->addItem("NonFictionBook",  static_cast<int>(ItemType::NonFictionBook));
    ui->comboBox->addItem("Magazine",        static_cast<int>(ItemType::Magazine));
    ui->comboBox->addItem("Movie",           static_cast<int>(ItemType::Movie));
    ui->comboBox->addItem("VideoGame",       static_cast<int>(ItemType::VideoGame));

    ui->datePublication->setCalendarPopup(true);
    ui->datePublication->setDate(QDate::currentDate());

    refreshCatalogue();
}

LibrarianWindow::~LibrarianWindow()
{
    delete ui;
}

// Configures the catalogue table with appropriate columns and behavior
void LibrarianWindow::setupCatalogueTable()
{
    QTableWidget* table = ui->tableCatalogue;
    table->setColumnCount(9);
    QStringList headers;
    headers << "ID" << "Title" << "Creator" << "Type" << "Status" << "Dewey/Genre" << "Rating" << "Issue" << "Pub. Date";
    table->setHorizontalHeaderLabels(headers);
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setSelectionMode(QAbstractItemView::SingleSelection);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
}

// Configures the loans table with appropriate columns and behavior
void LibrarianWindow::setupLoansTable()
{
    QTableWidget* table = ui->tableLoans;
    table->setColumnCount(5);
    QStringList headers;
    headers << "ID" << "Title" << "Creator" << "Type" << "Due Date";
    table->setHorizontalHeaderLabels(headers);
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setSelectionMode(QAbstractItemView::SingleSelection);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
}

// Converts ItemType enum to user-friendly string for display
QString LibrarianWindow::itemTypeToString(ItemType t)
{
    switch (t)
    {
    case ItemType::FictionBook:    return "Fiction";
    case ItemType::NonFictionBook: return "Non-Fiction";
    case ItemType::Magazine:       return "Magazine";
    case ItemType::Movie:          return "Movie";
    case ItemType::VideoGame:      return "Video Game";
    }
    return "Unknown";
}

// Converts ItemStatus enum to user-friendly string for display
QString LibrarianWindow::itemStatusToString(ItemStatus s)
{
    switch (s)
    {
    case ItemStatus::Available:   return "Available";
    case ItemStatus::CheckedOut:  return "Checked Out";
    }
    return "Unknown";
}

// Refreshes the catalogue table with all items from the library
void LibrarianWindow::refreshCatalogue()
{
    const QVector<Item*>& items = Library::instance().getItems();
    QTableWidget* table = ui->tableCatalogue;

    table->setRowCount(items.size());

    // Populate table with item data
        for (int row = 0; row < items.size(); ++row)
    {
        Item* it = items.at(row);

        ui->tableCatalogue->setItem(row, 0, new QTableWidgetItem(QString::number(it->getId())));
        ui->tableCatalogue->setItem(row, 1, new QTableWidgetItem(it->getTitle()));
        ui->tableCatalogue->setItem(row, 2, new QTableWidgetItem(it->getCreator()));
        ui->tableCatalogue->setItem(row, 3, new QTableWidgetItem(itemTypeToString(it->getType())));
        ui->tableCatalogue->setItem(row, 4, new QTableWidgetItem(itemStatusToString(it->getStatus())));

        // Initialize type-specific columns
        QString col5 = "-";
        QString col6 = "-";
        QString col7 = "-";
        QString col8 = "-";

        // Fill type-specific information based on item type
        switch (it->getType())
        {
        case ItemType::FictionBook:
            // No additional fields for fiction books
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

    table->resizeRowsToContents();
}

// Returns the ID of the currently selected item in the catalogue table
int LibrarianWindow::selectedCatalogueItemId() const
{
    QTableWidget* table = ui->tableCatalogue;
    QList<QTableWidgetItem*> selection = table->selectedItems();
    if (selection.isEmpty())
        return -1;

    int row = selection.first()->row();
    QTableWidgetItem* idItem = table->item(row, 0);
    if (!idItem)
        return -1;

    bool ok = false;
    int id = idItem->text().toInt(&ok);
    return ok ? id : -1;
}

// Returns the ID of the currently selected loan item in the loans table
int LibrarianWindow::selectedLoanItemId() const
{
    QTableWidget* table = ui->tableLoans;
    QList<QTableWidgetItem*> selection = table->selectedItems();
    if (selection.isEmpty())
        return -1;

    int row = selection.first()->row();
    QTableWidgetItem* idItem = table->item(row, 0);
    if (!idItem)
        return -1;

    bool ok = false;
    int id = idItem->text().toInt(&ok);
    return ok ? id : -1;
}

// Handles adding a new item to the library catalogue
void LibrarianWindow::on_buttonAddItem_clicked()
{
    // Validate item type selection
    int idx = ui->comboBox->currentIndex();
    if (idx < 0)
    {
        QMessageBox::warning(this, "Add Item", "Please select an item type.");
        return;
    }

    ItemType type = static_cast<ItemType>(ui->comboBox->currentData().toInt());

    QString title   = ui->editTitle->text().trimmed();
    QString creator = ui->editCreator->text().trimmed();
    QString dewey   = ui->editDewey->text().trimmed();
    QString issue   = ui->editIssueNumber->text().trimmed();
    QDate   pubDate = ui->datePublication->date();
    QString genre   = ui->editGenre->text().trimmed();
    QString rating  = ui->editRating->text().trimmed();

    // Validate required fields
    if (title.isEmpty())
    {
        QMessageBox::warning(this, "Add Item", "Title is required.");
        return;
    }

    // Validate type-specific required fields
    if (type == ItemType::NonFictionBook && dewey.isEmpty())
    {
        QMessageBox::warning(this, "Add Item",
                             "Dewey code is required for Non-Fiction books.");
        return;
    }
    if (type == ItemType::Magazine && (issue.isEmpty() || !pubDate.isValid()))
    {
        QMessageBox::warning(this, "Add Item",
                             "Issue number and publication date are required for magazines.");
        return;
    }
    if ((type == ItemType::Movie || type == ItemType::VideoGame) &&
        (genre.isEmpty() || rating.isEmpty()))
    {
        QMessageBox::warning(this, "Add Item",
                             "Genre and rating are required for movies and video games.");
        return;
    }

    // Create the new item through the library
    Item* newItem = Library::instance().createItem(
                        type, title, creator,
                        dewey, issue, pubDate,
                        genre, rating);

    if (!newItem)
    {
        QMessageBox::warning(this, "Add Item",
                             "Failed to add item (database error).");
        return;
    }

    // Success message
    QMessageBox::information(this, "Add Item",
                             QString("Item \"%1\" has been added to the catalogue.")
                             .arg(newItem->getTitle()));

    ui->editTitle->clear();
    ui->editCreator->clear();
    ui->editDewey->clear();
    ui->editIssueNumber->clear();
    ui->editGenre->clear();
    ui->editRating->clear();
    ui->datePublication->setDate(QDate::currentDate());

    refreshCatalogue();
}

// Handles removing an item from the library catalogue
void LibrarianWindow::on_buttonRemoveItem_clicked()
{
    // Get selected item ID
    int itemId = selectedCatalogueItemId();
    if (itemId == -1)
    {
        QMessageBox::warning(this, "Remove Item",
                             "Please select an item in the catalogue.");
        return;
    }

    // Find the item object
    Item* it = Library::instance().findItemById(itemId);
    if (!it)
    {
        QMessageBox::warning(this, "Remove Item",
                             "Selected item not found.");
        return;
    }

    // Confirm removal with user
    auto reply = QMessageBox::question(
        this, "Remove Item",
        QString("Are you sure you want to remove \"%1\" from the catalogue?")
            .arg(it->getTitle()),
        QMessageBox::Yes | QMessageBox::No);

    if (reply != QMessageBox::Yes)
        return;

    // Attempt to remove the item
    if (!Library::instance().removeItem(it))
    {
        QMessageBox::warning(this, "Remove Item",
                             "Cannot remove this item because it has active loans or holds,\n"
                             "or a database error occurred.");
        return;
    }

    QMessageBox::information(this, "Remove Item",
                             "Item removed successfully.");

    refreshCatalogue();
    refreshLoansForSelectedPatron();
}

// Handles searching for patrons by name
void LibrarianWindow::on_buttonSearchPatron_clicked()
{
    QString keyword = ui->editPatronSearch->text().trimmed();

    // Perform search
    searchResults = Library::instance().searchPatronsByName(keyword);

    // Display results in list
    ui->listPatrons->clear();
    for (Patron* p : searchResults)
    {
        ui->listPatrons->addItem(p->getName());
    }

    // Clear previous selection
    selectedPatron = nullptr;
    ui->tableLoans->setRowCount(0);

    // Show message if no results found
    if (searchResults.isEmpty())
    {
        QMessageBox::information(this, "Search Patron",
                                 "No patrons found.");
    }
}

// Handles selection change in the patrons list
void LibrarianWindow::on_listPatrons_itemSelectionChanged()
{
    int row = ui->listPatrons->currentRow();
    if (row < 0 || row >= searchResults.size())
    {
        selectedPatron = nullptr;
        ui->tableLoans->setRowCount(0);
        return;
    }

    // Update selected patron and refresh their loans
    selectedPatron = searchResults[row];
    refreshLoansForSelectedPatron();
}

// Refreshes the loans table for the currently selected patron
void LibrarianWindow::refreshLoansForSelectedPatron()
{
    QTableWidget* table = ui->tableLoans;

    if (!selectedPatron)
    {
        table->setRowCount(0);
        return;
    }

    // Get patron's borrowed items
    const QVector<int> borrowed = selectedPatron->getBorrowedItems();
    table->setRowCount(borrowed.size());

    // Populate table with loan information
    for (int row = 0; row < borrowed.size(); ++row)
    {
        int itemId = borrowed.at(row);
        Item* it = Library::instance().findItemById(itemId);
        if (!it) continue;

        int col = 0;

        table->setItem(row, col++, new QTableWidgetItem(QString::number(it->getId())));
        table->setItem(row, col++, new QTableWidgetItem(it->getTitle()));
        table->setItem(row, col++, new QTableWidgetItem(it->getCreator()));
        table->setItem(row, col++, new QTableWidgetItem(itemTypeToString(it->getType())));

        // Format due date for display
        QString dueStr = it->getDueDate().isValid()
                         ? it->getDueDate().toString("yyyy-MM-dd")
                         : "-";
       table->setItem(row, col++, new QTableWidgetItem(dueStr));
    }

    table->resizeRowsToContents();
}

// Handles returning an item on behalf of a patron
void LibrarianWindow::on_buttonReturnOnBehalf_clicked()
{
    // Validate patron selection
    if (!selectedPatron)
    {
        QMessageBox::warning(this, "Return Item",
                             "Please select a patron first.");
        return;
    }

    // Validate loan selection
    int itemId = selectedLoanItemId();
    if (itemId == -1)
    {
        QMessageBox::warning(this, "Return Item",
                             "Please select a loan to return.");
        return;
    }

    // Find the item
    Item* it = Library::instance().findItemById(itemId);
    if (!it)
    {
        QMessageBox::warning(this, "Return Item",
                             "Selected item not found.");
        return;
    }

    // Verify patron actually has this item on loan
    if (!selectedPatron->hasBorrowedItem(itemId))
    {
        QMessageBox::warning(this, "Return Item",
                             "This patron does not have the selected item on loan.");
        return;
    }

    // Perform return operation
    if (!Library::instance().returnItem(selectedPatron, it))
    {
        QMessageBox::warning(this, "Return Item",
                             "Return failed due to a database error.");
        return;
    }

    QMessageBox::information(this, "Return Item",
                             QString("Item \"%1\" has been returned on behalf of %2.")
                             .arg(it->getTitle())
                             .arg(selectedPatron->getName()));

    refreshLoansForSelectedPatron();
    refreshCatalogue();
}

// Handles logout request from librarian
void LibrarianWindow::on_buttonLogout_clicked()
{
    emit logoutRequested();
}



