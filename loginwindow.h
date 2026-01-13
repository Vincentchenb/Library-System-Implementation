#ifndef LOGINWINDOW_H
#define LOGINWINDOW_H

#include "ui_loginwindow.h"
#include "librarianwindow.h"
#include "library.h"
#include "patronwindow.h"
#include "user.h"

#include <QWidget>

namespace Ui {
class LoginWindow;
}

class LoginWindow : public QWidget
{
    Q_OBJECT

    public:
        explicit LoginWindow(QWidget *parent = nullptr);
        ~LoginWindow();

    private:
        Ui::LoginWindow *ui;

    private slots:
        // FR-1 User identification
        void on_buttonLogin_clicked();
};

#endif // LOGINWINDOW_H
