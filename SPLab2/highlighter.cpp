#define QT_NO_KEYWORDS
#include "highlighter.h"

CppHighlighter::CppHighlighter(QTextDocument* parent) : QSyntaxHighlighter(parent) {
    keywordFormat = createFormat(Qt::blue);
    numberFormat = createFormat(Qt::magenta);
    stringFormat = createFormat(Qt::green);
    operatorFormat = createFormat(Qt::yellow);
    separatorFormat = createFormat(Qt::darkYellow);
    identifierFormat = createFormat(Qt::darkMagenta);
    errorFormat = createFormat(Qt::white, Qt::red);
    commentFormat = createFormat(Qt::gray);
    preprocFormat = createFormat(Qt::cyan);

    keywords = {
        "alignas","alignof","and","and_eq","asm","auto","bool","break","case","catch",
        "char","class","const","constexpr","continue","default","delete","do","double",
        "else","enum","explicit","export","extern","false","float","for","friend","goto",
        "if","inline","int","long","mutable","namespace","new","noexcept","nullptr",
        "operator","private","protected","public","register","return","short","signed",
        "sizeof","static","struct","switch","template","this","throw","true","try",
        "typedef","typename","union","unsigned","using","virtual","void","volatile","while"
    };

    operators = {
        ">>=", "<<=", "++", "--", "==", "!=", "<=", ">=", "&&", "||", "->", "::",
        "+=", "-=", "*=", "/=", "%=", ">>", "<<",
        "+", "-", "*", "/", "%", "=", "&", "|", "^", "~", "!", "<", ">", "?"
    };

    separators = { ';',',','.','(',')','{','}','[',']',':' };
}

QTextCharFormat CppHighlighter::createFormat(const QColor& foreground, const QColor& background) {
    QTextCharFormat format;
    format.setForeground(foreground);
    if (background.isValid())
        format.setBackground(background);
    return format;
}

void CppHighlighter::highlightBlock(const QString& text) {
    QVector<bool> highlighted(text.length(), false);
    setCurrentBlockState(0);

    // Рядки
    QRegularExpression stringRegex(R"(\"(\\.|[^\"])*\"|\'(\\.|[^\'])*\')");
    auto strIt = stringRegex.globalMatch(text);
    while (strIt.hasNext()) {
        auto m = strIt.next();
        setFormat(m.capturedStart(), m.capturedLength(), stringFormat);
        for (int i = m.capturedStart(); i < m.capturedStart() + m.capturedLength(); ++i)
            highlighted[i] = true;
    }

    // Багаторядкові коментарі
    int i = 0;
    int startIndex = 0;
    if (previousBlockState() == 1) {
        startIndex = 0;
        int endIndex = -1;
        for (i; i < text.length() - 1; ++i) {
            if (!highlighted[i] && text[i] == '*' && text[i + 1] == '/') {
                endIndex = i;
                break;
            }
        }
        if (endIndex == -1) {
            for (int i = 0; i < text.length(); ++i) {
                if (!highlighted[i]) {
                    setFormat(i, 1, createFormat(Qt::gray));
                    highlighted[i] = true;
                }
            }
            setCurrentBlockState(1);
            startIndex = text.length();
        }
        else {
            for (int i = 0; i <= endIndex + 1; ++i) {
                if (!highlighted[i]) {
                    setFormat(i, 1, createFormat(Qt::gray));
                    highlighted[i] = true;
                }
            }
            setCurrentBlockState(0);
            startIndex = endIndex + 2;
        }
    }

    for (int i = startIndex; i < text.length() - 1; ++i) {
        if (!highlighted[i] && text[i] == '/' && text[i + 1] == '*') {
            int endIndex = -1;
            for (int j = i + 2; j < text.length() - 1; ++j) {
                if (!highlighted[j] && text[j] == '*' && text[j + 1] == '/') {
                    endIndex = j;
                    break;
                }
            }
            if (endIndex == -1) {
                for (int j = i; j < text.length(); ++j) {
                    if (!highlighted[j]) {
                        setFormat(j, 1, createFormat(Qt::gray));
                        highlighted[j] = true;
                    }
                }
                setCurrentBlockState(1);
                break;
            }
            else {
                for (int j = i; j <= endIndex + 1; ++j) {
                    if (!highlighted[j]) {
                        setFormat(j, 1, createFormat(Qt::gray));
                        highlighted[j] = true;
                    }
                }
                i = endIndex + 1;
            }
        }
    }

    // Однорядкові коментарі
    int single = text.indexOf("//");
    if (single >= 0) {
        setFormat(single, text.length() - single, commentFormat);
        for (int i = single; i < text.length(); ++i)
            highlighted[i] = true;
    }

    // Препроцесор
    if (!text.isEmpty() && text[0] == '#') {
        setFormat(0, text.length(), preprocFormat);
        for (int i = 0; i < text.length(); ++i)
            highlighted[i] = true;
    }

    // Числа
    QRegularExpression hexRe("^0[xX][0-9A-Fa-f]+$");
    QRegularExpression floatRe("^[0-9]+\\.[0-9]+([eE][+-]?[0-9]+)?$");
    QRegularExpression intRe("^[0-9]+$");
    QRegularExpression identRe("^[A-Za-z_][A-Za-z0-9_]*$");

    const int n = text.length();

    while (i < n) {
        if (highlighted[i] || text[i].isSpace()) { ++i; continue; }

        bool matched = false;

        // Оператори
        for (const QString& op : operators) {
            int len = op.length();
            if (i + len <= n && text.mid(i, len) == op) {
                setFormat(i, len, operatorFormat);
                for (int k = i; k < i + len; ++k) highlighted[k] = true;
                i += len;
                matched = true;
                break;
            }
        }
        if (matched) continue;

        // Розділові знаки
        if (separators.contains(text[i])) {
            setFormat(i, 1, separatorFormat);
            highlighted[i] = true;
            ++i;
            continue;
        }

        // Токени
        int j = i;
        while (j < n && !text[j].isSpace() && !separators.contains(text[j])) {
            bool opStart = false;
            for (const QString& op : operators)
                if (!op.isEmpty() && j + op.length() <= n && text.mid(j, op.length()) == op)
                {
                    opStart = true; break;
                }
            if (opStart) break;
            if (highlighted[j]) break;
            ++j;
        }

        QString token = text.mid(i, j - i);
        QTextCharFormat formatToApply = errorFormat;

        if (hexRe.match(token).hasMatch() || floatRe.match(token).hasMatch() || intRe.match(token).hasMatch()) {
            formatToApply = numberFormat;
        }
        else if (keywords.contains(token)) {
            formatToApply = keywordFormat;
        }
        else if (identRe.match(token).hasMatch()) {
            formatToApply = identifierFormat;
        }

        setFormat(i, token.length(), formatToApply);
        for (int k = i; k < j; ++k) highlighted[k] = true;
        i = j;
    }

    // Помилки
    for (int i = 0; i < text.length(); ++i)
        if (!highlighted[i] && !text[i].isSpace())
            setFormat(i, 1, errorFormat);
}