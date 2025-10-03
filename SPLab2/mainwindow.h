#pragma once

#include <QMainWindow>
#include <QTextEdit>
#include <QPushButton>
#include <QVBoxLayout>
#include <QListWidget>
#include <QWidget>

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    MainWindow(QWidget* parent = nullptr);

private slots:
    void loadFile();

private:
    QTextEdit* editor;
    QPushButton* btnLoad;
    QListWidget* legendList;
};