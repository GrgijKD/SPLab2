#pragma once

#include <QSyntaxHighlighter>
#include <QTextCharFormat>
#include <QRegularExpression>
#include <QVector>

class CppHighlighter : public QSyntaxHighlighter {
    Q_OBJECT
public:
    explicit CppHighlighter(QTextDocument* parent = nullptr);

protected:
    void highlightBlock(const QString& text) override;

private:
    struct Rule {
        QRegularExpression pattern;
        QTextCharFormat format;
    };
    QVector<Rule> rules;

    QTextCharFormat stringFormat;
    QTextCharFormat identifierFormat;
    QTextCharFormat errorFormat;

    QTextCharFormat createFormat(const QColor& foreground, const QColor& background = QColor());
};