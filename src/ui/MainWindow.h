#pragma once

#include "domain/ProtectionToolFilter.h"
#include "domain/UserAccount.h"
#include "service/ProtectionToolService.h"
#include "service/UserAdminService.h"

#include <QMainWindow>

class QLineEdit;
class QPushButton;
class QTableView;
class QModelIndex;
class ProtectionToolTableModel;
class ToolDetailsWidget;

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(
        ProtectionToolService& service,
        UserAdminService& userAdminService,
        UserAccount currentUser,
        QWidget* parent = nullptr);

private slots:
    void loadData();
    void addTool();
    void editSelectedTool();
    void deleteSelectedTool();
    void updateDetails();
    void openUserAdminDialog();

private:
    std::string selectedRegistryCode() const;
    ProtectionToolFilter buildFilter() const;
    void showError(const QString& message);
    void applyPermissions();

    ProtectionToolService& m_service;
    UserAdminService& m_userAdminService;
    UserAccount m_currentUser;

    QLineEdit* m_searchEdit{nullptr};
    QLineEdit* m_categoryEdit{nullptr};
    QLineEdit* m_developerEdit{nullptr};
    QPushButton* m_searchButton{nullptr};
    QPushButton* m_addButton{nullptr};
    QPushButton* m_editButton{nullptr};
    QPushButton* m_deleteButton{nullptr};
    QPushButton* m_refreshButton{nullptr};
    QPushButton* m_usersButton{nullptr};
    QTableView* m_tableView{nullptr};
    ProtectionToolTableModel* m_tableModel{nullptr};
    ToolDetailsWidget* m_detailsWidget{nullptr};
};
