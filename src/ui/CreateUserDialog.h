#pragma once

#include "domain/UserRole.h"
#include <QDialog>
#include <string>

class QComboBox;
class QLineEdit;

class CreateUserDialog : public QDialog {
    Q_OBJECT

public:
    explicit CreateUserDialog(QWidget* parent = nullptr);

    std::string username() const;
    std::string password() const;
    UserRole role() const;

private:
    QLineEdit* m_usernameEdit{nullptr};
    QLineEdit* m_passwordEdit{nullptr};
    QComboBox* m_roleCombo{nullptr};
};
