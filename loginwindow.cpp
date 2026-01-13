#include "loginwindow.h"

#include <QMessageBox>

LoginWindow::LoginWindow(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::LoginWindow)
{
    ui->setupUi(this);

    setWindowTitle("HinLIBS Login");

    ui->label1->setText(
        "Please enter your username:\n\n Useable: Patron_0[1-5],Librarian\n ie: 'Patron_03'"
    );
}

LoginWindow::~LoginWindow()
{
    delete ui;
}


void LoginWindow::on_buttonLogin_clicked()
{
    const QString name = ui->line1->text().trimmed();
    if (name.isEmpty())
    {
        QMessageBox::warning(this, tr("HinLIBS"), tr("Please enter a valid username"));
        return;
    }

    Library& lib = Library::instance();
    User* user = lib.findUserByName(name);
    if (!user)
    {
        QMessageBox::warning(this, tr("HinLIBS"), tr("User not found"));
        return;
    }

    switch (user->getType())
    {
    case UserType::Patron:
    {
        Patron* patron = dynamic_cast<Patron*>(user);
        if (!patron)
        {
            QMessageBox::critical(this, tr("HinLIBS"),tr("User type mismatch"));
            return;
        }

        auto* window = new PatronWindow(patron);
        window->setAttribute(Qt::WA_DeleteOnClose);

        connect(window, &PatronWindow::logoutRequested,
                this, [this, window]() {
            window->close();
            this->show();
            ui->line1->clear();
        });

        this->hide();
        window->show();
        break;
    }

    case UserType::Librarian:
    {
        auto* window = new LibrarianWindow(user, this);
        window->setAttribute(Qt::WA_DeleteOnClose);

        connect(window, &LibrarianWindow::logoutRequested,
                this, [this, window]() {
            window->close();
            this->show();
            ui->line1->clear();
        });

        this->hide();
        window->show();
        break;
    }
    

    case UserType::Admin:
        QMessageBox::information(this, tr("HinLIBS"),
                                 tr("Administrator interface is not implemented in D_1"));
        break;
    }
}
