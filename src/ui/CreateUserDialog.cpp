#include "CreateUserDialog.h"

#include <QComboBox>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QLineEdit>
#include <QVBoxLayout>

CreateUserDialog::CreateUserDialog(QWidget* parent)
    : QDialog(parent) {
    setWindowTitle("Добавить пользователя");
    resize(360, 180);

    m_usernameEdit = new QLineEdit(this);
    m_passwordEdit = new QLineEdit(this);
    m_roleCombo = new QComboBox(this);

    m_passwordEdit->setEchoMode(QLineEdit::Password);

    m_roleCombo->addItem("Администратор");
    m_roleCombo->addItem("Редактор");
    m_roleCombo->addItem("Наблюдатель");

    auto* formLayout = new QFormLayout();
    formLayout->addRow("Имя пользователя:", m_usernameEdit);
    formLayout->addRow("Пароль:", m_passwordEdit);
    formLayout->addRow("Роль:", m_roleCombo);

    auto* buttonBox = new QDialogButtonBox(
        QDialogButtonBox::Ok | QDialogButtonBox::Cancel,
        this
    );

    connect(buttonBox, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(buttonBox, &QDialogButtonBox::rejected, this, &QDialog::reject);

    auto* rootLayout = new QVBoxLayout(this);
    rootLayout->addLayout(formLayout);
    rootLayout->addWidget(buttonBox);
}

std::string CreateUserDialog::username() const {
    return m_usernameEdit->text().trimmed().toStdString();
}

std::string CreateUserDialog::password() const {
    return m_passwordEdit->text().toStdString();
}

UserRole CreateUserDialog::role() const {
    switch (m_roleCombo->currentIndex()) {
        case 0: return UserRole::Admin;
        case 1: return UserRole::Editor;
        default: return UserRole::Observer;
    }
}
