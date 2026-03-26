#pragma once

#include <QString>

struct DbSettings {
    QString host;
    int port{5432};
    QString dbname;
    QString user;
    QString password;
};

class Config {
public:
    explicit Config(const QString& filePath);

    const DbSettings& dbSettings() const noexcept;
    QString appTitle() const;
    QString sqlRoot() const;

private:
    DbSettings m_dbSettings;
    QString m_appTitle;
    QString m_sqlRoot;
};
