#include "ToolDetailsWidget.h"

#include <QFormLayout>
#include <QLabel>
#include <QVBoxLayout>

ToolDetailsWidget::ToolDetailsWidget(QWidget* parent)
    : QWidget(parent) {
    auto* formLayout = new QFormLayout(this);

    m_registryCodeValue = new QLabel(this);
    m_nameValue = new QLabel(this);
    m_categoryValue = new QLabel(this);
    m_developerValue = new QLabel(this);
    m_versionValue = new QLabel(this);
    m_certificateNumberValue = new QLabel(this);
    m_certificateDateValue = new QLabel(this);
    m_supportedOsValue = new QLabel(this);
    m_licenseTypeValue = new QLabel(this);
    m_descriptionValue = new QLabel(this);

    m_descriptionValue->setWordWrap(true);

    formLayout->addRow("Код реестра:", m_registryCodeValue);
    formLayout->addRow("Наименование:", m_nameValue);
    formLayout->addRow("Категория:", m_categoryValue);
    formLayout->addRow("Разработчик:", m_developerValue);
    formLayout->addRow("Версия:", m_versionValue);
    formLayout->addRow("Сертификат:", m_certificateNumberValue);
    formLayout->addRow("Срок действия:", m_certificateDateValue);
    formLayout->addRow("Поддерживаемые ОС:", m_supportedOsValue);
    formLayout->addRow("Тип лицензии:", m_licenseTypeValue);
    formLayout->addRow("Описание:", m_descriptionValue);

    clear();
}

void ToolDetailsWidget::setTool(const ProtectionTool* tool) {
    if (tool == nullptr) {
        clear();
        return;
    }

    m_registryCodeValue->setText(QString::fromStdString(tool->registryCode));
    m_nameValue->setText(QString::fromStdString(tool->name));
    m_categoryValue->setText(QString::fromStdString(tool->category));
    m_developerValue->setText(QString::fromStdString(tool->developer));
    m_versionValue->setText(QString::fromStdString(tool->version));
    m_certificateNumberValue->setText(QString::fromStdString(tool->certificateNumber.value_or("")));
    m_certificateDateValue->setText(QString::fromStdString(tool->certificateExpiryDate.value_or("")));
    m_supportedOsValue->setText(QString::fromStdString(tool->supportedOs.value_or("")));
    m_licenseTypeValue->setText(QString::fromStdString(tool->licenseType.value_or("")));
    m_descriptionValue->setText(QString::fromStdString(tool->description.value_or("")));
}

void ToolDetailsWidget::clear() {
    m_registryCodeValue->clear();
    m_nameValue->clear();
    m_categoryValue->clear();
    m_developerValue->clear();
    m_versionValue->clear();
    m_certificateNumberValue->clear();
    m_certificateDateValue->clear();
    m_supportedOsValue->clear();
    m_licenseTypeValue->clear();
    m_descriptionValue->clear();
}
