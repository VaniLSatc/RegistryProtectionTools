#pragma once

#include <QDialog>
#include <string>

class QLineEdit;

class ChangePasswordDialog : public QDialog {
    Q_OBJECT

public:
    explicit ChangePasswordDialog(QWidget* parent = nullptr);

    std::string password() const;
    std::string confirmPassword() const;

private:
    QLineEdit* m_passwordEdit{nullptr};
    QLineEdit* m_confirmPasswordEdit{nullptr};
};
