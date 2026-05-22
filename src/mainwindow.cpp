#include "mainwindow.h"
#include "helpwindow.h"
#include "tokenizer.h"
#include "parser.h"
#include "variable_extractor.h"
#include "truth_table.h"
#include "ast.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QMessageBox>
#include <QTimer>
#include <stdexcept>

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    setupUI();
    setupMenuBar();
}

void MainWindow::setupUI() {
    setWindowTitle("Таблица истинности - Построитель логических формул");
    setMinimumSize(900, 700);
    
    QWidget* centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);
    
    QVBoxLayout* mainLayout = new QVBoxLayout(centralWidget);
    
    // Строка ввода формулы
    QHBoxLayout* inputLayout = new QHBoxLayout();
    QLabel* formulaLabel = new QLabel("Формула:", this);
    formulaLabel->setStyleSheet("font-weight: bold;");
    formulaInput = new QLineEdit(this);
    formulaInput->setPlaceholderText("Пример: (a & b) | !c -> d   |   Используйте скобки для группировки");
    formulaInput->setMinimumHeight(30);
    calculateButton = new QPushButton("Построить таблицу", this);
    calculateButton->setMinimumHeight(30);
    calculateButton->setStyleSheet("QPushButton { background-color: #4CAF50; color: white; font-weight: bold; }"
                                   "QPushButton:hover { background-color: #45a049; }");
    inputLayout->addWidget(formulaLabel);
    inputLayout->addWidget(formulaInput, 1);
    inputLayout->addWidget(calculateButton);
    mainLayout->addLayout(inputLayout);
    
    // Статус
    statusLabel = new QLabel("Введите формулу и нажмите кнопку", this);
    statusLabel->setStyleSheet("padding: 5px; background-color: #f0f0f0;");
    mainLayout->addWidget(statusLabel);
    
    // Таблица
    tableWidget = new QTableWidget(this);
    tableWidget->setAlternatingRowColors(true);
    tableWidget->setStyleSheet("QTableWidget::item { padding: 5px; }"
                               "QTableWidget::item:selected { background-color: #3399ff; color: white; }");
    mainLayout->addWidget(tableWidget);
    
    // ФИО автора
    authorLabel = new QLabel("Автор: Андронкин Савелий Алексеевич (группа 2012)", this);
    authorLabel->setAlignment(Qt::AlignRight);
    authorLabel->setStyleSheet("color: #666; padding: 5px; font-style: italic;");
    mainLayout->addWidget(authorLabel);
    
    // Подключаем сигналы
    connect(calculateButton, &QPushButton::clicked, this, &MainWindow::onCalculateClicked);
    connect(formulaInput, &QLineEdit::returnPressed, this, &MainWindow::onCalculateClicked);
}

void MainWindow::setupMenuBar() {
    // Создаем меню
    QMenuBar* menuBar = new QMenuBar(this);
    setMenuBar(menuBar);
    
    // Меню "Справка"
    QMenu* helpMenu = menuBar->addMenu("&Справка");
    
    // Действие "Помощь"
    QAction* helpAction = new QAction("&Помощь", this);
    helpAction->setShortcut(QKeySequence::HelpContents); // Клавиша F1
    helpAction->setStatusTip("Открыть руководство пользователя");
    connect(helpAction, &QAction::triggered, this, &MainWindow::showHelp);
    helpMenu->addAction(helpAction);
    
    // Разделитель
    helpMenu->addSeparator();
    
    // Действие "О программе"
    QAction* aboutAction = new QAction("&О программе", this);
    aboutAction->setStatusTip("Информация о программе");
    connect(aboutAction, &QAction::triggered, [this]() {
        QMessageBox::about(this, "О программе",
            "<h3>Построитель таблиц истинности</h3>"
            "<p>Версия 1.0</p>"
            "<p>Программа для построения таблиц истинности логических формул</p>"
            "<p><b>Автор:</b> Андронкин Савелий Алексеевич/p>"
            "<p><b>Дисциплина:</b> Математическая логика и теория алгоритмов</p>"
            "<p><b>Номер группы:</b> 2012</p>");
    });
    helpMenu->addAction(aboutAction);
    
    // Меню "Файл" (опционально)
    QMenu* fileMenu = menuBar->addMenu("&Файл");
    
    QAction* exitAction = new QAction("&Выход", this);
    exitAction->setShortcut(QKeySequence::Quit);
    connect(exitAction, &QAction::triggered, this, &QWidget::close);
    fileMenu->addAction(exitAction);
}

void MainWindow::showHelp() {
    HelpWindow* helpWindow = new HelpWindow(this);
    helpWindow->show();
}

void MainWindow::onCalculateClicked() {
    std::string formula = formulaInput->text().toStdString();
    
    if (formula.empty()) {
        displayError("Введите формулу");
        return;
    }
    
    try {
        // 1. Токенизация
        std::vector<Token> tokens = tokenize(formula);
        
        // Проверка на ошибки токенизации
        for (const auto& token : tokens) {
            if (token.type == TOKEN_ERROR) {
                throw std::runtime_error(token.errorMsg);
            }
        }
        
        // 2. Парсинг
        Parser parser(tokens);
        ExprNode* ast = parser.parse();
        
        // 3. Извлечение переменных
        std::vector<char> variables = extractVariables(ast);
        
        // Эта проверка теперь дублирующая, но оставим для надежности
        if (variables.empty()) {
            deleteAST(ast);
            throw std::runtime_error("Формула не содержит переменных. Используйте буквы a-z или A-Z для обозначения переменных");
        }
        
        if (variables.size() > 10) {
            deleteAST(ast);
            throw std::runtime_error("Слишком много переменных (максимум 10). Обнаружено: " + 
                                    std::to_string(variables.size()) + " переменных");
        }
        
        // 4. Генерация таблицы
        TruthTable table = generateTruthTable(ast, variables);
        
        // 5. Отображение таблицы
        displayTable(table);
        
        statusLabel->setText(QString("Готово. Переменных: %1, строк: %2, формула: %3")
            .arg(variables.size())
            .arg(table.rows.size())
            .arg(QString::fromStdString(formula)));
        statusLabel->setStyleSheet("padding: 5px; background-color: #d4edda; color: #155724;");
        
        // Очистка памяти
        deleteAST(ast);
        
        // Сброс стиля статуса через таймер
        QTimer::singleShot(3000, [this]() {
            statusLabel->setStyleSheet("padding: 5px; background-color: #f0f0f0;");
        });
        
    } catch (const std::exception& e) {
        displayError(e.what());
    }
}

void MainWindow::displayTable(const TruthTable& table) {
    int rows = table.rows.size();
    int cols = table.variables.size() + 1;
    
    tableWidget->clear();
    tableWidget->setRowCount(rows);
    tableWidget->setColumnCount(cols);
    
    // Заголовки столбцов
    QStringList headers;
    for (char var : table.variables) {
        headers << QString(var);
    }
    headers << "Результат";
    tableWidget->setHorizontalHeaderLabels(headers);
    
    // Настройка шрифта для заголовков
    QFont headerFont = tableWidget->horizontalHeader()->font();
    headerFont.setBold(true);
    tableWidget->horizontalHeader()->setFont(headerFont);
    
    // Заполнение таблицы
    for (int i = 0; i < rows; i++) {
        const TableRow& row = table.rows[i];
        
        for (size_t j = 0; j < table.variables.size(); j++) {
            char var = table.variables[j];
            bool value = row.values.at(var);
            QTableWidgetItem* item = new QTableWidgetItem(value ? "1" : "0");
            item->setTextAlignment(Qt::AlignCenter);
            item->setFont(QFont("Monospace", 10));
            tableWidget->setItem(i, j, item);
        }
        
        QTableWidgetItem* resultItem = new QTableWidgetItem(row.result ? "1" : "0");
        resultItem->setTextAlignment(Qt::AlignCenter);
        resultItem->setFont(QFont("Monospace", 10, QFont::Bold));
        
        // Выделяем цветом результат
        if (row.result) {
            resultItem->setBackground(QColor(200, 230, 200)); // Светло-зеленый
            resultItem->setForeground(QColor(0, 100, 0));
        } else {
            resultItem->setBackground(QColor(255, 200, 200)); // Светло-красный
            resultItem->setForeground(QColor(139, 0, 0));
        }
        
        tableWidget->setItem(i, cols - 1, resultItem);
    }
    
    // Настройка ширины столбцов
    tableWidget->resizeColumnsToContents();
    tableWidget->horizontalHeader()->setStretchLastSection(true);
    
    // Устанавливаем фиксированную ширину для первых столбцов
    for (int i = 0; i < cols - 1; i++) {
        tableWidget->setColumnWidth(i, 60);
    }
}

void MainWindow::displayError(const QString& error) {
    statusLabel->setText("Ошибка: " + error);
    statusLabel->setStyleSheet("padding: 5px; background-color: #f8d7da; color: #721c24;");
    tableWidget->clear();
    tableWidget->setRowCount(0);
    tableWidget->setColumnCount(0);
    
    QMessageBox::warning(this, "Ошибка", error);
    
    // Сбрасываем стиль через таймер
    QTimer::singleShot(5000, [this]() {
        if (statusLabel->text().startsWith("Ошибка:")) {
            statusLabel->setStyleSheet("padding: 5px; background-color: #f0f0f0;");
            if (formulaInput->text().isEmpty()) {
                statusLabel->setText("Введите формулу и нажмите кнопку");
            } else {
                statusLabel->setText("Введите корректную формулу");
            }
        }
    });
}
