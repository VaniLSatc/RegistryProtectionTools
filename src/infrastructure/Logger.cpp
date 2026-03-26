#include "Logger.h"

#include <QDebug>

void Logger::info(const QString& message) {
    qInfo().noquote() << "[INFO]" << message;
}

void Logger::error(const QString& message) {
    qCritical().noquote() << "[ERROR]" << message;
}
