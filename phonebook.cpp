#include "phonebook.h"

PhoneBook::PhoneBook(QWidget* parent)
    : QMainWindow(parent), table(nullptr)
{
    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName("phonebook.db");
    if (!db.open()) {
        QMessageBox::warning(this, "Error", "Failed to open DB");
        return;
    }

    QSqlQuery query;
    query.exec("CREATE TABLE IF NOT EXISTS contacts "
        "(id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "name TEXT,"
        "phone TEXT)");

    table = new QSqlTableModel(this, db);
    table->setTable("contacts");
    table->select();
    table->setEditStrategy(QSqlTableModel::OnFieldChange);

    QTableView* view = new QTableView;
    view->setModel(table);
    view->setSelectionBehavior(QAbstractItemView::SelectRows);
    view->setSelectionMode(QAbstractItemView::SingleSelection);

    QPushButton* addBtn = new QPushButton("Add");
    QPushButton* delBtn = new QPushButton("Delete");

    connect(addBtn, &QPushButton::clicked, this, 
        [this]() {
            bool ok;
            QString name = QInputDialog::getText(this, "New entry", "Name:", QLineEdit::Normal, "", &ok);
            if (!ok || name.isEmpty()) 
                return;

            QString phone = QInputDialog::getText(this, "New entry", "Phone:", QLineEdit::Normal, "", &ok);
            if (!ok || phone.isEmpty()) 
                return;

            QSqlRecord record = table->record();
            record.setValue("name", name);
            record.setValue("phone", phone);
            table->insertRecord(-1, record);

            if (!table->submitAll())
                QMessageBox::warning(this, "Error", "Failed to add entry");

            table->select();
        }
    );

    connect(delBtn, &QPushButton::clicked, this, 
        [this, view]() {
            QModelIndex index = view->currentIndex();
            if (!index.isValid()) 
                return;

            table->removeRow(index.row());

            if (!table->submitAll())
                QMessageBox::warning(this, "Error", "Failed to add entry");
        
            table->select();
        }
    );

    QWidget* widget = new QWidget;
    QVBoxLayout* layout = new QVBoxLayout(widget);
    layout->addWidget(view);
    layout->addWidget(addBtn);
    layout->addWidget(delBtn);

    setCentralWidget(widget);
    resize(400, 400);
}

PhoneBook::~PhoneBook() {}
