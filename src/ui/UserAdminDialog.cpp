#include "UserAdminDialog.h"

#include "domain/UserRole.h"
#include "domain/ValidationError.h"
#include "ui/ChangePasswordDialog.h"
#include "ui/CreateUserDialog.h"

#include <QComboBox>
#include <QHeaderView>
#include <QHBoxLayout>
#include <QMessageBox>
#include <QPushButton>
#include <QTableWidget>
#include <QVBoxLayout>
#include <exception>

UserAdminDialog::UserAdminDialog(UserAdminService& service, QWidget* parent)
    : QDialog(parent),
      m_service(service) {
    setWindowTitle("Управление пользователями");
    resize(760, 420);

    m_table = new QTableWidget(this);
    m_table->setColumnCount(3);
    m_table->setHorizontalHeaderLabels({"Пользователь", "Роль", "Активен"});
    m_table->horizontalHeader()->setStretchLastSection(true);
    m_table->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    m_table->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_table->setSelectionMode(QAbstractItemView::SingleSelection);
    m_table->setEditTriggers(QAbstractItemView::NoEditTriggers);

    m_roleCombo = new QComboBox(this);
    m_roleCombo->addItem("Администратор");
    m_roleCombo->addItem("Редактор");
    m_roleCombo->addItem("Наблюдатель");

    m_addUserButton = new QPushButton("Добавить пользователя", this);
    m_changeRoleButton = new QPushButton("Изменить роль", this);
    m_toggleActiveButton = new QPushButton("Активировать / деактивировать", this);
    m_changePasswordButton = new QPushButton("Сменить пароль", this);

    auto* topLayout = new QHBoxLayout();
    topLayout->addWidget(m_addUserButton);
    topLayout->addStretch();
    topLayout->addWidget(m_roleCombo);
    topLayout->addWidget(m_changeRoleButton);
    topLayout->addWidget(m_toggleActiveButton);
    topLayout->addWidget(m_changePasswordButton);

    auto* rootLayout = new QVBoxLayout(this);
    rootLayout->addLayout(topLayout);
    rootLayout->addWidget(m_table);

    connect(m_addUserButton, &QPushButton::clicked, this, &UserAdminDialog::openCreateUserDialog);
    connect(m_changeRoleButton, &QPushButton::clicked, this, &UserAdminDialog::changeRole);
    connect(m_toggleActiveButton, &QPushButton::clicked, this, &UserAdminDialog::toggleActive);
    connect(m_changePasswordButton, &QPushButton::clicked, this, &UserAdminDialog::changePassword);

    loadUsers();
}

void UserAdminDialog::loadUsers() {
    try {
        const auto users = m_service.getAllUsers();

        m_table->setRowCount(static_cast<int>(users.size()));

        for (int i = 0; i < static_cast<int>(users.size()); ++i) {
            const auto& user = users.at(static_cast<std::size_t>(i));
            m_table->setItem(i, 0, new QTableWidgetItem(QString::fromStdString(user.username)));
            m_table->setItem(i, 1, new QTableWidgetItem(toDisplayString(user.role)));
            m_table->setItem(i, 2, new QTableWidgetItem(user.isActive ? "Да" : "Нет"));
        }
    } catch (const std::exception& ex) {
        QMessageBox::critical(this, "Ошибка", QString::fromUtf8(ex.what()));
    }
}

void UserAdminDialog::openCreateUserDialog() {
    CreateUserDialog dialog(this);

    if (dialog.exec() != QDialog::Accepted) {
        return;
    }

    try {
        m_service.createUser(
            dialog.username(),
            dialog.password(),
            dialog.role()
        );
        loadUsers();
    } catch (const std::exception& ex) {
        QMessageBox::critical(this, "Ошибка", QString::fromUtf8(ex.what()));
    }
}

void UserAdminDialog::changeRole() {
    const QString username = selectedUsername();
    if (username.isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Выбери пользователя");
        return;
    }

    try {
        m_service.changeRole(username.toStdString(), selectedRole());
        loadUsers();
    } catch (const std::exception& ex) {
        QMessageBox::critical(this, "Ошибка", QString::fromUtf8(ex.what()));
    }
}

void UserAdminDialog::toggleActive() {
    const int row = m_table->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "Ошибка", "Выбери пользователя");
        return;
    }

    const QString username = selectedUsername();
    const QString activeText = m_table->item(row, 2)->text();
    const bool newActive = activeText != "Да";

    try {
        m_service.setUserActive(username.toStdString(), newActive);
        loadUsers();
    } catch (const std::exception& ex) {
        QMessageBox::critical(this, "Ошибка", QString::fromUtf8(ex.what()));
    }
}

void UserAdminDialog::changePassword() {
    const QString username = selectedUsername();
    if (username.isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Выбери пользователя");
        return;
    }

    ChangePasswordDialog dialog(this);
    if (dialog.exec() != QDialog::Accepted) {
        return;
    }

    if (dialog.password() != dialog.confirmPassword()) {
        QMessageBox::warning(this, "Ошибка", "Пароли не совпадают");
        return;
    }

    try {
        m_service.changePassword(username.toStdString(), dialog.password());
        QMessageBox::information(this, "Успех", "Пароль успешно изменён");
    } catch (const std::exception& ex) {
        QMessageBox::critical(this, "Ошибка", QString::fromUtf8(ex.what()));
    }
}

UserRole UserAdminDialog::selectedRole() const {
    switch (m_roleCombo->currentIndex()) {
        case 0: return UserRole::Admin;
        case 1: return UserRole::Editor;
        default: return UserRole::Observer;
    }
}

QString UserAdminDialog::selectedUsername() const {
    const int row = m_table->currentRow();
    if (row < 0 || m_table->item(row, 0) == nullptr) {
        return {};
    }

    return m_table->item(row, 0)->text();
}