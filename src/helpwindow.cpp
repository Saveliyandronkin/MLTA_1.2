#include "helpwindow.h"
#include <QVBoxLayout>
#include <QHBoxLayout>

HelpWindow::HelpWindow(QWidget* parent) : QDialog(parent) {
    setupUI();
}

void HelpWindow::setupUI() {
    setWindowTitle("Помощь - Руководство пользователя");
    setMinimumSize(600, 500);
    setModal(false); // Не модальное окно, чтобы можно было взаимодействовать с главным окном
    
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    
    // Заголовок
    QLabel* titleLabel = new QLabel("Руководство по использованию программы", this);
    titleLabel->setStyleSheet("font-size: 18px; font-weight: bold; margin: 10px;");
    titleLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(titleLabel);
    
    // Текстовая область с информацией
    textBrowser = new QTextBrowser(this);
    textBrowser->setOpenExternalLinks(true);
    
    QString helpText = 
        "<h2>Назначение программы</h2>"
        "<p>Программа предназначена для построения таблиц истинности логических формул. "
        "Она позволяет вводить логические выражения и автоматически вычисляет результаты "
        "для всех возможных комбинаций значений переменных.</p>"
        
        "<h2>Поддерживаемые операции</h2>"
        "<table border='1' cellpadding='5'>"
        "<tr><th>Символ</th><th>Операция</th><th>Описание</th><th>Пример</th></tr>"
        "<tr><td><b>!</b></td><td>NOT</td><td>Отрицание</td><td>!a</td></tr>"
        "<tr><td><b>&amp;</b></td><td>AND</td><td>Конъюнкция (логическое И)</td><td>a &amp; b</td></tr>"
        "<tr><td><b>|</b></td><td>OR</td><td>Дизъюнкция (логическое ИЛИ)</td><td>a | b</td></tr>"
        "<tr><td><b>^</b></td><td>XOR</td><td>Исключающее ИЛИ</td><td>a ^ b</td></tr>"
        "<tr><td><b>-&gt;</b></td><td>IMPLIES</td><td>Импликация (если... то...)</td><td>a -&gt; b</td></tr>"
        "<tr><td><b>&lt;-&gt;</b></td><td>EQUIV</td><td>Эквивалентность (тогда и только тогда)</td><td>a &lt;-&gt; b</td></tr>"
        "</table>"
        
        "<h2>Приоритет операций</h2>"
        "<p>Операции имеют следующий приоритет (от высшего к низшему):</p>"
        "<ol>"
        "<li><b>!</b> - отрицание</li>"
        "<li><b>&amp;</b> - конъюнкция</li>"
        "<li><b>^</b> - исключающее ИЛИ</li>"
        "<li><b>|</b> - дизъюнкция</li>"
        "<li><b>-&gt;</b> - импликация</li>"
        "<li><b>&lt;-&gt;</b> - эквивалентность</li>"
        "</ol>"
        "<p>Для изменения порядка вычислений используйте круглые скобки <b>( )</b>.</p>"
        
        "<h2>Правила ввода формул</h2>"
        "<ul>"
        "<li><b>Переменные:</b> любые латинские буквы (a-z, A-Z). Регистр важен: 'a' и 'A' - разные переменные.</li>"
        "<li><b>Пробелы:</b> игнорируются, можно использовать для улучшения читаемости.</li>"
        "<li><b>Скобки:</b> используйте круглые скобки для группировки подвыражений.</li>"
        "<li><b>Ограничение:</b> не более 10 различных переменных (для производительности).</li>"
        "</ul>"
        
        "<h2>Примеры формул</h2>"
        "<ul>"
        "<li><code>a &amp; b</code> - конъюнкция a и b</li>"
        "<li><code>!a | b</code> - дизъюнкция отрицания a и b</li>"
        "<li><code>(a -&gt; b) &amp; (b -&gt; a)</code> - a эквивалентно b</li>"
        "<li><code>a ^ b ^ c</code> - исключающее ИЛИ трёх переменных</li>"
        "<li><code>(a &amp; b) &lt;-&gt; !(!a | !b)</code> - закон де Моргана</li>"
        "<li><code>((a -&gt; b) &amp; a) -&gt; b</code> - modus ponens</li>"
        "</ul>"
        
        "<h2>Как пользоваться</h2>"
        "<ol>"
        "<li>Введите логическую формулу в поле ввода</li>"
        "<li>Нажмите кнопку \"Построить таблицу\" или клавишу Enter</li>"
        "<li>Результат отобразится в таблице, где строки показывают все комбинации значений</li>"
        "<li>В последнем столбце отображается результат вычисления формулы</li>"
        "</ol>"
        
        "<h2>Возможные ошибки</h2>"
        "<ul>"
        "<li><b>Пустая формула</b> - введите формулу перед вычислением</li>"
        "<li><b>Синтаксическая ошибка</b> - проверьте правильность записи формулы, баланс скобок</li>"
        "<li><b>Недопустимые символы</b> - используйте только разрешённые символы и операции</li>"
        "<li><b>Слишком много переменных</b> - уменьшите количество различных переменных до 10</li>"
        "</ul>";
    
    textBrowser->setHtml(helpText);
    mainLayout->addWidget(textBrowser);
    
    // Кнопка закрытия
    QHBoxLayout* buttonLayout = new QHBoxLayout();
    closeButton = new QPushButton("Закрыть", this);
    closeButton->setFixedSize(100, 30);
    buttonLayout->addStretch();
    buttonLayout->addWidget(closeButton);
    buttonLayout->addStretch();
    mainLayout->addLayout(buttonLayout);
    
    // Подключаем сигналы
    connect(closeButton, &QPushButton::clicked, this, &HelpWindow::onCloseClicked);
}

void HelpWindow::onCloseClicked() {
    close();
}
