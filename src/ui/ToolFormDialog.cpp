#include "ToolFormDialog.h"

#include <QDialogButtonBox>
#include <QFormLayout>
#include <QLineEdit>
#include <QTextEdit>
#include <QVBoxLayout>

ToolFormDialog::ToolFormDialog(QWidget* parent)
    : QDialog(parent) {
    setWindowTitle("Карточка средства защиты");

    m_registryCodeEdit = new QLineEdit(this);
    m_nameEdit = new QLineEdit(this);
    m_categoryEdit = new QLineEdit(this);
    m_developerEdit = new QLineEdit(this);
    m_versionEdit = new QLineEdit(this);
    m_certificateNumberEdit = new QLineEdit(this);
    m_certificateDateEdit = new QLineEdit(this);
    m_supportedOsEdit = new QLineEdit(this);
    m_licenseTypeEdit = new QLineEdit(this);
    m_descriptionEdit = new QTextEdit(this);

    m_registryCodeEdit->setPlaceholderText("Например: RPSZI-2026-0001");
    m_certificateDateEdit->setPlaceholderText("YYYY-MM-DD");

    auto* formLayout = new QFormLayout();
    formLayout->addRow("Код реестра:", m_registryCodeEdit);
    formLayout->addRow("Наименование:", m_nameEdit);
    formLayout->addRow("Категория:", m_categoryEdit);
    formLayout->addRow("Разработчик:", m_developerEdit);
    formLayout->addRow("Версия:", m_versionEdit);
    formLayout->addRow("Сертификат:", m_certificateNumberEdit);
    formLayout->addRow("Срок действия:", m_certificateDateEdit);
    formLayout->addRow("Поддерживаемые ОС:", m_supportedOsEdit);
    formLayout->addRow("Тип лицензии:", m_licenseTypeEdit);
    formLayout->addRow("Описание:", m_descriptionEdit);

    m_buttonBox = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    connect(m_buttonBox, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(m_buttonBox, &QDialogButtonBox::rejected, this, &QDialog::reject);

    auto* rootLayout = new QVBoxLayout(this);
    rootLayout->addLayout(formLayout);
    rootLayout->addWidget(m_buttonBox);

    resize(500, 420);
}

void ToolFormDialog::setTool(const ProtectionTool& tool) {
    m_registryCodeEdit->setText(QString::fromStdString(tool.registryCode));
    m_nameEdit->setText(QString::fromStdString(tool.name));
    m_categoryEdit->setText(QString::fromStdString(tool.category));
    m_developerEdit->setText(QString::fromStdString(tool.developer));
    m_versionEdit->setText(QString::fromStdString(tool.version));
    m_certificateNumberEdit->setText(QString::fromStdString(tool.certificateNumber.value_or("")));
    m_certificateDateEdit->setText(QString::fromStdString(tool.certificateExpiryDate.value_or("")));
    m_supportedOsEdit->setText(QString::fromStdString(tool.supportedOs.value_or("")));
    m_licenseTypeEdit->setText(QString::fromStdString(tool.licenseType.value_or("")));
    m_descriptionEdit->setPlainText(QString::fromStdString(tool.description.value_or("")));
}

ProtectionTool ToolFormDialog::tool() const {
    ProtectionTool tool;
    tool.registryCode = m_registryCodeEdit->text().trimmed().toStdString();
    tool.name = m_nameEdit->text().trimmed().toStdString();
    tool.category = m_categoryEdit->text().trimmed().toStdString();
    tool.developer = m_developerEdit->text().trimmed().toStdString();
    tool.version = m_versionEdit->text().trimmed().toStdString();

    const QString certificateNumber = m_certificateNumberEdit->text().trimmed();
    const QString certificateDate = m_certificateDateEdit->text().trimmed();
    const QString supportedOs = m_supportedOsEdit->text().trimmed();
    const QString licenseType = m_licenseTypeEdit->text().trimmed();
    const QString description = m_descriptionEdit->toPlainText().trimmed();

    if (!certificateNumber.isEmpty()) {
        tool.certificateNumber = certificateNumber.toStdString();
    }

    if (!certificateDate.isEmpty()) {
        tool.certificateExpiryDate = certificateDate.toStdString();
    }

    if (!supportedOs.isEmpty()) {
        tool.supportedOs = supportedOs.toStdString();
    }

    if (!licenseType.isEmpty()) {
        tool.licenseType = licenseType.toStdString();
    }

    if (!description.isEmpty()) {
        tool.description = description.toStdString();
    }

    return tool;
}

void ToolFormDialog::setEditMode(bool editMode) {
    m_registryCodeEdit->setReadOnly(editMode);
}
