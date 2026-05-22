#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTableWidget>
#include <QLineEdit>
#include <QLabel>
#include <QPushButton>
#include <QMenuBar>
#include <QMenu>
#include <QAction>

// Предварительное объявление вместо включения заголовка
struct TruthTable;

class MainWindow : public QMainWindow {
    Q_OBJECT
    
private:
    QLineEdit* formulaInput;
    QTableWidget* tableWidget;
    QLabel* statusLabel;
    QPushButton* calculateButton;
    QLabel* authorLabel;
    
    void setupUI();
    void setupMenuBar();
    void displayTable(const TruthTable& table);
    void displayError(const QString& error);
    
private slots:
    void onCalculateClicked();
    void showHelp();
    
public:
    MainWindow(QWidget* parent = nullptr);
};

#endif
