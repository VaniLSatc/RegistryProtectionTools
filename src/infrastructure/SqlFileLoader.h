#pragma once

#include <QString>
#include <string>

class SqlFileLoader {
public:
    explicit SqlFileLoader(QString baseDirectory);

    std::string load(const QString& relativeFilePath) const;

private:
    QString m_baseDirectory;
};
