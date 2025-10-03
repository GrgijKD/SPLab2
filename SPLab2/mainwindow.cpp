#include "mainwindow.h"
#include "highlighter.h"
#include "plainTextEdit.h"

#include <QFile>
#include <QFileDialog>
#include <QTextStream>
#include <QListWidgetItem>
#include <QBrush>

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    QWidget* central = new QWidget(this);
    QVBoxLayout* layout = new QVBoxLayout(central);

    central->setStyleSheet("background-color: #2b2b2b; color: white;");

    editor = new PlainTextEdit(this);
    editor->setStyleSheet("background-color: #1e1e1e; color: white; font-family: Consolas; font-size: 12pt;");
    new CppHighlighter(editor->document());

    btnLoad = new QPushButton("Імпортувати текст програми з .cpp/.h", this);
    btnLoad->setStyleSheet("background-color: #3c3c3c; color: white;");

    connect(btnLoad, &QPushButton::clicked, this, &MainWindow::loadFile);

    legendList = new QListWidget(this);
    legendList->setStyleSheet("background-color: #1e1e1e; color: white; border: 1px solid #444;");
    legendList->setFixedHeight(200);

    auto addLegend = [&](const QString& name, const QColor& color) {
        QListWidgetItem* item = new QListWidgetItem(name, legendList);

        QPixmap pix(20, 20);
        pix.fill(color);
        item->setIcon(QIcon(pix));

        item->setForeground(Qt::white);
        };

    addLegend("Числа", Qt::magenta);
    addLegend("Рядки/Символи", Qt::green);
    addLegend("Директиви препроцесора", Qt::cyan);
    addLegend("Коментарі", Qt::gray);
    addLegend("Зарезервовані слова", Qt::blue);
    addLegend("Оператори", Qt::yellow);
    addLegend("Розділові знаки", Qt::darkYellow);
    addLegend("Ідентифікатори", Qt::darkMagenta);
    addLegend("Невідомі символи", Qt::red);

    layout->addWidget(editor);
    layout->addWidget(btnLoad);
    layout->addWidget(legendList);

    setCentralWidget(central);
    resize(900, 700);
    setWindowTitle("Лексичний аналізатор C++");
}

void MainWindow::loadFile() {
    QString filename = QFileDialog::getOpenFileName(this, "Відкрити C++ файл", "", "C++ Files (*.cpp *.h)");
    if (filename.isEmpty()) return;

    QFile file(filename);
    if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream in(&file);
        editor->setText(in.readAll());
    }
}