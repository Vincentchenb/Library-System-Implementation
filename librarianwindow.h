#ifndef LIBRARIANWINDOW_H
#define LIBRARIANWINDOW_H

#include <QMainWindow>
#include <QVector>

#include "user.h"
#include "item.h"

namespace Ui {
class LibrarianWindow;
}

class LibrarianWindow : public QMainWindow
{
    Q_OBJECT

    public:
        explicit LibrarianWindow(User* librarian, QWidget *parent = nullptr);
        ~LibrarianWindow();

    signals:
        void logoutRequested();

    private slots:
        void on_buttonAddItem_clicked();
        void on_buttonRemoveItem_clicked();

        void on_buttonSearchPatron_clicked();
        void on_listPatrons_itemSelectionChanged();
        void on_buttonReturnOnBehalf_clicked();

        void on_buttonLogout_clicked();

    private:
        Ui::LibrarianWindow *ui;

        User*   librarianUser = nullptr;
        Patron* selectedPatron = nullptr;
        QVector<Patron*> searchResults;

        // Setup methods for UI components
        void setupCatalogueTable();
        void setupLoansTable();

        // Data refresh methods
        void refreshCatalogue();
        void refreshLoansForSelectedPatron();

        // Helper methods for selection
        int selectedCatalogueItemId() const;
        int selectedLoanItemId() const;

        // Static conversion methods for display
        static QString itemTypeToString(ItemType t);
        static QString itemStatusToString(ItemStatus s);
};
#endif // LIBRARIANWINDOW_H
