#include "ChangePasswordDialog.h"

#include <QDialogButtonBox>
#include <QFormLayout>
#include <QLineEdit>
#include <QVBoxLayout>

ChangePasswordDialog::ChangePasswordDialog(QWidget* parent)
    : QDialog(parent) {
    setWindowTitle("Сменить пароль");
    resize(360, 150);

    m_passwordEdit = new QLineEdit(this);
    m_confirmPasswordEdit = new QLineEdit(this);

    m_passwordEdit->setEchoMode(QLineEdit::Password);
    m_confirmPasswordEdit->setEchoMode(QLineEdit::Password);

    auto* formLayout = new QFormLayout();
    formLayout->addRow("Новый пароль:", m_passwordEdit);
    formLayout->addRow("Подтверждение:", m_confirmPasswordEdit);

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

std::string ChangePasswordDialog::password() const {
    return m_passwordEdit->text().toStdString();
}

std::string ChangePasswordDialog::confirmPassword() const {
    return m_confirmPasswordEdit->text().toStdString();
}
