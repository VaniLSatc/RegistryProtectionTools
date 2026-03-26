#pragma once

#include "domain/UserAccount.h"
#include "service/AuthService.h"
#include <QDialog>
#include <optional>

class QLineEdit;
class QPushButton;

class LoginDialog : public QDialog {
    Q_OBJECT

public:
    explicit LoginDialog(AuthService& authService, QWidget* parent = nullptr);

    std::optional<UserAccount> authenticatedUser() const;

private slots:
    void tryLogin();

private:
    AuthService& m_authService;
    QLineEdit* m_usernameEdit{nullptr};
    QLineEdit* m_passwordEdit{nullptr};
    QPushButton* m_loginButton{nullptr};
    std::optional<UserAccount> m_authenticatedUser;
};
