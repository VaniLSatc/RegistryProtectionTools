#include "LoginDialog.h"

#include <QFormLayout>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QVBoxLayout>
#include <exception>

LoginDialog::LoginDialog(AuthService& authService, QWidget* parent)
    : QDialog(parent),
      m_authService(authService) {
    setWindowTitle("Вход в систему");
    setModal(true);

    m_usernameEdit = new QLineEdit(this);
    m_passwordEdit = new QLineEdit(this);
    m_loginButton = new QPushButton("Войти", this);

    m_passwordEdit->setEchoMode(QLineEdit::Password);

    auto* formLayout = new QFormLayout();
    formLayout->addRow("Логин:", m_usernameEdit);
    formLayout->addRow("Пароль:", m_passwordEdit);

    auto* rootLayout = new QVBoxLayout(this);
    rootLayout->addLayout(formLayout);
    rootLayout->addWidget(m_loginButton);

    connect(m_loginButton, &QPushButton::clicked, this, &LoginDialog::tryLogin);

    resize(320, 140);
}

std::optional<UserAccount> LoginDialog::authenticatedUser() const {
    return m_authenticatedUser;
}

void LoginDialog::tryLogin() {
    try {
        auto user = m_authService.login(
            m_usernameEdit->text().trimmed().toStdString(),
            m_passwordEdit->text().toStdString()
        );

        if (!user.has_value()) {
            QMessageBox::warning(this, "Ошибка входа", "Неверный логин или пароль");
            return;
        }

        m_authenticatedUser = user;
        accept();
    } catch (const std::exception& ex) {
        QMessageBox::critical(this, "Ошибка", QString::fromUtf8(ex.what()));
    }
}
