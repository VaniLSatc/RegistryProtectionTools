#pragma once

#include <QString>

class Logger {
public:
    static void info(const QString& message);
    static void error(const QString& message);
};
