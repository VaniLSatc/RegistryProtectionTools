#pragma once

#include "service/UserAdminService.h"
#include <QDialog>

class QComboBox;
class QPushButton;
class QTableWidget;

class UserAdminDialog : public QDialog {
    Q_OBJECT

public:
    explicit UserAdminDialog(UserAdminService& service, QWidget* parent = nullptr);

private slots:
    void loadUsers();
    void openCreateUserDialog();
    void changeRole();
    void toggleActive();
    void changePassword();

private:
    UserRole selectedRole() const;
    QString selectedUsername() const;

    UserAdminService& m_service;

    QTableWidget* m_table{nullptr};
    QComboBox* m_roleCombo{nullptr};
    QPushButton* m_addUserButton{nullptr};
    QPushButton* m_changeRoleButton{nullptr};
    QPushButton* m_toggleActiveButton{nullptr};
    QPushButton* m_changePasswordButton{nullptr};
};
