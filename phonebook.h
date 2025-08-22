#pragma once

#include <QMainWindow>
#include <QTableView>
#include <QPushButton>
#include <QVBoxLayout>
#include <QMessageBox>
#include <QSqlDatabase>
#include <QSqlTableModel>
#include <QSqlQuery>
#include <QSqlError>
#include <QSqlRecord>
#include <QInputDialog>
#include <QLineEdit>

class PhoneBook  : public QMainWindow
{
	Q_OBJECT

public:
	PhoneBook(QWidget *parent = nullptr);
	~PhoneBook();

private:
	QSqlTableModel* table;
};

