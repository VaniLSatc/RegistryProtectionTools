#include "Config.h"

#include <QSettings>

Config::Config(const QString& filePath) {
    QSettings settings(filePath, QSettings::IniFormat);

    settings.beginGroup("database");
    m_dbSettings.host = settings.value("host", "127.0.0.1").toString();
    m_dbSettings.port = settings.value("port", 5432).toInt();
    m_dbSettings.dbname = settings.value("dbname", "registry_db").toString();
    m_dbSettings.user = settings.value("user", "registry_app").toString();
    m_dbSettings.password = settings.value("password", "").toString();
    settings.endGroup();

    settings.beginGroup("app");
    m_appTitle = settings.value("title", "Реестр программных средств защиты информации").toString();
    m_sqlRoot = settings.value("sql_root", "sql/queries").toString();
    settings.endGroup();
}

const DbSettings& Config::dbSettings() const noexcept {
    return m_dbSettings;
}

QString Config::appTitle() const {
    return m_appTitle;
}

QString Config::sqlRoot() const {
    return m_sqlRoot;
}
