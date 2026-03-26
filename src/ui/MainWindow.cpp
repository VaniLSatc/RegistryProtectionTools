#include "MainWindow.h"

#include "domain/ProtectionTool.h"
#include "ui/ToolDetailsWidget.h"
#include "ui/ToolFormDialog.h"
#include "ui/models/ProtectionToolTableModel.h"
#include "ui/UserAdminDialog.h"

#include <QHeaderView>
#include <QHBoxLayout>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QSplitter>
#include <QTableView>
#include <QVBoxLayout>
#include <QWidget>
#include <exception>

MainWindow::MainWindow(
    ProtectionToolService& service,
    UserAdminService& userAdminService,
    UserAccount currentUser,
    QWidget* parent)
    : QMainWindow(parent),
      m_service(service),
      m_userAdminService(userAdminService),
      m_currentUser(std::move(currentUser)) {
    auto* centralWidget = new QWidget(this);
    auto* rootLayout = new QVBoxLayout(centralWidget);

    auto* filterLayout = new QHBoxLayout();
    m_searchEdit = new QLineEdit(this);
    m_categoryEdit = new QLineEdit(this);
    m_developerEdit = new QLineEdit(this);
    m_searchButton = new QPushButton("Поиск", this);
    m_addButton = new QPushButton("Добавить", this);
    m_editButton = new QPushButton("Изменить", this);
    m_deleteButton = new QPushButton("Удалить", this);
    m_refreshButton = new QPushButton("Обновить", this);
    m_usersButton = new QPushButton("Пользователи", this);

    m_searchEdit->setPlaceholderText("Поиск по коду, названию, сертификату");
    m_categoryEdit->setPlaceholderText("Категория");
    m_developerEdit->setPlaceholderText("Разработчик");

    filterLayout->addWidget(m_searchEdit);
    filterLayout->addWidget(m_categoryEdit);
    filterLayout->addWidget(m_developerEdit);
    filterLayout->addWidget(m_searchButton);
    filterLayout->addWidget(m_addButton);
    filterLayout->addWidget(m_editButton);
    filterLayout->addWidget(m_deleteButton);
    filterLayout->addWidget(m_refreshButton);
    filterLayout->addWidget(m_usersButton);

    m_tableModel = new ProtectionToolTableModel(this);
    m_tableView = new QTableView(this);
    m_tableView->setModel(m_tableModel);
    m_tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_tableView->setSelectionMode(QAbstractItemView::SingleSelection);
    m_tableView->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_tableView->horizontalHeader()->setStretchLastSection(true);
    m_tableView->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    m_tableView->verticalHeader()->setVisible(false);

    m_detailsWidget = new ToolDetailsWidget(this);

    auto* splitter = new QSplitter(this);
    splitter->addWidget(m_tableView);
    splitter->addWidget(m_detailsWidget);
    splitter->setStretchFactor(0, 3);
    splitter->setStretchFactor(1, 2);

    rootLayout->addLayout(filterLayout);
    rootLayout->addWidget(splitter);

    setCentralWidget(centralWidget);
    resize(1300, 700);

    connect(m_searchButton, &QPushButton::clicked, this, &MainWindow::loadData);
    connect(m_refreshButton, &QPushButton::clicked, this, &MainWindow::loadData);
    connect(m_addButton, &QPushButton::clicked, this, &MainWindow::addTool);
    connect(m_editButton, &QPushButton::clicked, this, &MainWindow::editSelectedTool);
    connect(m_deleteButton, &QPushButton::clicked, this, &MainWindow::deleteSelectedTool);
    connect(m_usersButton, &QPushButton::clicked, this, &MainWindow::openUserAdminDialog);
    connect(m_tableView->selectionModel(), &QItemSelectionModel::selectionChanged, this, &MainWindow::updateDetails);
    connect(m_tableView, &QTableView::doubleClicked, this, [this](const QModelIndex&) {
        if (m_currentUser.role == UserRole::Admin || m_currentUser.role == UserRole::Editor) {
            editSelectedTool();
        }
    });

    applyPermissions();
    loadData();
}

void MainWindow::applyPermissions() {
    const bool canEditRegistry =
        m_currentUser.role == UserRole::Admin ||
        m_currentUser.role == UserRole::Editor;

    const bool canManageUsers =
        m_currentUser.role == UserRole::Admin;

    m_addButton->setEnabled(canEditRegistry);
    m_editButton->setEnabled(canEditRegistry);
    m_deleteButton->setEnabled(canEditRegistry);
    m_usersButton->setEnabled(canManageUsers);

    setWindowTitle(windowTitle() + " | Пользователь: "
        + QString::fromStdString(m_currentUser.username)
        + " | Роль: "
        + toDisplayString(m_currentUser.role));
}

void MainWindow::openUserAdminDialog() {
    if (m_currentUser.role != UserRole::Admin) {
        showError("Доступ запрещён");
        return;
    }

    UserAdminDialog dialog(m_userAdminService, this);
    dialog.exec();
}

void MainWindow::loadData() {
    try {
        const auto items = m_service.getAll(buildFilter());
        m_tableModel->setItems(items);
        updateDetails();
    } catch (const std::exception& ex) {
        showError(QString::fromUtf8(ex.what()));
    }
}

void MainWindow::addTool() {
    ToolFormDialog dialog(this);
    dialog.setEditMode(false);

    if (dialog.exec() != QDialog::Accepted) {
        return;
    }

    try {
        m_service.add(dialog.tool());
        loadData();
    } catch (const std::exception& ex) {
        showError(QString::fromUtf8(ex.what()));
    }
}

void MainWindow::editSelectedTool() {
    const std::string registryCode = selectedRegistryCode();
    if (registryCode.empty()) {
        showError("Сначала выбери запись для редактирования");
        return;
    }

    try {
        const auto existing = m_service.getByRegistryCode(registryCode);
        if (!existing.has_value()) {
            showError("Выбранная запись не найдена");
            return;
        }

        ToolFormDialog dialog(this);
        dialog.setEditMode(true);
        dialog.setTool(*existing);

        if (dialog.exec() != QDialog::Accepted) {
            return;
        }

        m_service.edit(dialog.tool());
        loadData();
    } catch (const std::exception& ex) {
        showError(QString::fromUtf8(ex.what()));
    }
}

void MainWindow::deleteSelectedTool() {
    const std::string registryCode = selectedRegistryCode();
    if (registryCode.empty()) {
        showError("Сначала выбери запись для удаления");
        return;
    }

    const auto answer = QMessageBox::question(
        this,
        "Подтверждение удаления",
        "Удалить выбранную запись?"
    );

    if (answer != QMessageBox::Yes) {
        return;
    }

    try {
        m_service.deleteByRegistryCode(registryCode);
        loadData();
    } catch (const std::exception& ex) {
        showError(QString::fromUtf8(ex.what()));
    }
}

void MainWindow::updateDetails() {
    const QModelIndex currentIndex = m_tableView->currentIndex();
    if (!currentIndex.isValid()) {
        m_detailsWidget->clear();
        return;
    }

    const ProtectionTool* tool = m_tableModel->itemAt(currentIndex.row());
    m_detailsWidget->setTool(tool);
}

std::string MainWindow::selectedRegistryCode() const {
    const QModelIndex currentIndex = m_tableView->currentIndex();
    if (!currentIndex.isValid()) {
        return {};
    }

    const ProtectionTool* tool = m_tableModel->itemAt(currentIndex.row());
    if (tool == nullptr) {
        return {};
    }

    return tool->registryCode;
}

ProtectionToolFilter MainWindow::buildFilter() const {
    ProtectionToolFilter filter;
    filter.searchText = m_searchEdit->text().trimmed().toStdString();
    filter.category = m_categoryEdit->text().trimmed().toStdString();
    filter.developer = m_developerEdit->text().trimmed().toStdString();
    return filter;
}

void MainWindow::showError(const QString& message) {
    QMessageBox::critical(this, "Ошибка", message);
}
