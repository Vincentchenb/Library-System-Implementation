#ifndef PATRONWINDOW_H
#define PATRONWINDOW_H

#include <QMainWindow>
#include "user.h"
#include "item.h"

namespace Ui {
class PatronWindow;
}

class PatronWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit PatronWindow(Patron* patron, QWidget *parent = nullptr);
    ~PatronWindow();

signals:
    void logoutRequested();

private slots:
    void on_buttonBorrow_clicked();
    void on_buttonPlaceHold_clicked();
    void on_buttonReturn_clicked();
    void on_buttonCancelHold_clicked();
    void on_buttonLogout_clicked();

private:
    Ui::PatronWindow *ui;
    Patron* patron;

    // Refreshes all displays (catalogue and account info)
    void refreshAll();

    // Updates the catalogue table with all library items
    void refreshCatalogue();

    // Updates the account status display with current loans and holds
    void refreshAccount();

    // Helper methods to get selected item IDs from tables
    int selectedCatalogueItemId() const;
    int selectedLoanItemId() const;
    int selectedHoldItemId() const;

    // Conversion methods for display
    QString typeToString(ItemType t) const;
    QString statusToString(ItemStatus s) const;
    void checkAvailableHoldsOnLogin();
};


#endif // PATRONWINDOW_H
