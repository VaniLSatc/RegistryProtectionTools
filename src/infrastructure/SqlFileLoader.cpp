#include "SqlFileLoader.h"

#include <QFile>
#include <QTextStream>
#include <stdexcept>

SqlFileLoader::SqlFileLoader(QString baseDirectory)
    : m_baseDirectory(std::move(baseDirectory)) {}

std::string SqlFileLoader::load(const QString& relativeFilePath) const {
    const QString fullPath = m_baseDirectory + "/" + relativeFilePath;
    QFile file(fullPath);

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        throw std::runtime_error(("Не удалось открыть SQL-файл: " + fullPath).toStdString());
    }

    QTextStream stream(&file);
    stream.setEncoding(QStringConverter::Utf8);

    return stream.readAll().toStdString();
}
