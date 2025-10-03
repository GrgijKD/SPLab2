#include "highlighter.h"

CppHighlighter::CppHighlighter(QTextDocument* parent) : QSyntaxHighlighter(parent) {
    QTextCharFormat keywordFormat = createFormat(Qt::blue);
    QTextCharFormat numberFormat = createFormat(Qt::magenta);
    stringFormat = createFormat(Qt::green);
    QTextCharFormat operatorFormat = createFormat(Qt::yellow);
    QTextCharFormat separatorFormat = createFormat(Qt::darkYellow);
    QTextCharFormat identifierFormat = createFormat(Qt::darkMagenta);
    errorFormat = createFormat(Qt::white, Qt::red);

    // Зарезервовані слова
    QStringList keywords = {
        "alignas","alignof","and","and_eq","asm","auto","bool","break","case","catch",
        "char","class","const","constexpr","continue","default","delete","do","double",
        "else","enum","explicit","export","extern","false","float","for","friend","goto",
        "if","inline","int","long","mutable","namespace","new","noexcept","nullptr",
        "operator","private","protected","public","register","return","short","signed",
        "sizeof","static","struct","switch","template","this","throw","true","try",
        "typedef","typename","union","unsigned","using","virtual","void","volatile","while"
    };
    for (const QString& word : keywords)
        rules.append({ QRegularExpression("\\b" + word + "\\b"), keywordFormat });

    // Ідентифікатори
    rules.append({ QRegularExpression(R"([a-zA-Z_][a-zA-Z0-9_]*)"), identifierFormat });

    // Числа
    rules.append({ QRegularExpression("0[xX][0-9a-fA-F]+"), numberFormat });
    rules.append({ QRegularExpression("[0-9]+\\.[0-9]+([eE][+-]?[0-9]+)?"), numberFormat });
    rules.append({ QRegularExpression("\\b[0-9]+\\b"), numberFormat });

    // Оператори
    rules.append({ QRegularExpression(R"(\+\+|--|==|!=|<=|>=|&&|\|\||->|::|\+=|-=|\*=|/=|%=|\+|\-|\*|\/|%|=|&|\||\^|~|!|<|>|\?)"), operatorFormat });

    // Розділові знаки
    rules.append({ QRegularExpression(R"([;,.\(\)\{\}\[\]:])"), separatorFormat });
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
    QRegularExpression stringRegex(R"(\"(\\.|[^\"])*\"?|\'(\\.|[^\'])*\'?)");
    auto stringIt = stringRegex.globalMatch(text);
    while (stringIt.hasNext()) {
        auto match = stringIt.next();
        setFormat(match.capturedStart(), match.capturedLength(), stringFormat);
        for (int i = match.capturedStart(); i < match.capturedStart() + match.capturedLength(); ++i)
            highlighted[i] = true;
    }

    // Багаторядкові коментарі
    int startIndex = 0;
    if (previousBlockState() == 1) {
        startIndex = 0;
        int endIndex = -1;
        for (int i = 0; i < text.length() - 1; ++i) {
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
    for (int i = 0; i < text.length() - 1; ++i) {
        if (!highlighted[i] && text[i] == '/' && text[i + 1] == '/') {
            for (int j = i; j < text.length(); ++j) {
                if (!highlighted[j]) {
                    setFormat(j, 1, createFormat(Qt::gray));
                    highlighted[j] = true;
                }
            }
            break;
        }
    }

    // Препроцесор
    if (!text.isEmpty() && text[0] == '#') {
        for (int i = 0;i < text.length();++i)
            if (!highlighted[i]) { setFormat(i, 1, createFormat(Qt::cyan)); highlighted[i] = true; }
    }

    // Інше
    for (const auto& rule : rules) {
        auto it = rule.pattern.globalMatch(text);
        while (it.hasNext()) {
            auto match = it.next();
            bool skip = false;
            for (int i = match.capturedStart();i < match.capturedStart() + match.capturedLength();++i)
                if (highlighted[i]) { skip = true; break; }
            if (!skip) {
                setFormat(match.capturedStart(), match.capturedLength(), rule.format);
                for (int i = match.capturedStart();i < match.capturedStart() + match.capturedLength();++i) highlighted[i] = true;
            }
        }
    }

    // Помилки
    for (int i = 0;i < text.length();++i)
        if (!highlighted[i] && !text[i].isSpace()) setFormat(i, 1, errorFormat);
}