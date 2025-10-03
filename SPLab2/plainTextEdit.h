#pragma once
#include <QTextEdit>
#include <QMimeData>

class PlainTextEdit : public QTextEdit {
    Q_OBJECT
public:
    using QTextEdit::QTextEdit;

protected:
    void insertFromMimeData(const QMimeData* source) override {
        if (source->hasText()) {
            this->insertPlainText(source->text());
        }
    }
};