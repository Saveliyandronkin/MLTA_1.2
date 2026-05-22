#ifndef HELPWINDOW_H
#define HELPWINDOW_H

#include <QDialog>
#include <QLabel>
#include <QPushButton>
#include <QTextBrowser>
#include <QVBoxLayout>

class HelpWindow : public QDialog {
    Q_OBJECT
    
private:
    QTextBrowser* textBrowser;
    QPushButton* closeButton;
    
    void setupUI();
    
private slots:
    void onCloseClicked();
    
public:
    HelpWindow(QWidget* parent = nullptr);
};

#endif
