#pragma once

#include <QSyntaxHighlighter>
#include <QTextCharFormat>
#include <QRegularExpression>
#include <QVector>
#include <QStringList>
#include <QSet>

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

    QRegularExpression multiLineCommentStart;
    QRegularExpression multiLineCommentEnd;

    // Формати
    QTextCharFormat keywordFormat;
    QTextCharFormat numberFormat;
    QTextCharFormat stringFormat;
    QTextCharFormat charFormat;
    QTextCharFormat operatorFormat;
    QTextCharFormat separatorFormat;
    QTextCharFormat identifierFormat;
    QTextCharFormat errorFormat;
    QTextCharFormat commentFormat;
    QTextCharFormat preprocFormat;

    // Списки
    QStringList keywords;
    QStringList operators;
    QSet<QChar> separators;

    QTextCharFormat createFormat(const QColor& foreground, const QColor& background = QColor());
};