#include "ProtectionToolTableModel.h"

ProtectionToolTableModel::ProtectionToolTableModel(QObject* parent)
    : QAbstractTableModel(parent) {}

int ProtectionToolTableModel::rowCount(const QModelIndex& parent) const {
    if (parent.isValid()) {
        return 0;
    }
    return static_cast<int>(m_items.size());
}

int ProtectionToolTableModel::columnCount(const QModelIndex& parent) const {
    if (parent.isValid()) {
        return 0;
    }
    return 7;
}

QVariant ProtectionToolTableModel::data(const QModelIndex& index, int role) const {
    if (!index.isValid() || role != Qt::DisplayRole) {
        return {};
    }

    const auto& item = m_items.at(static_cast<std::size_t>(index.row()));

    switch (index.column()) {
        case 0: return QString::fromStdString(item.registryCode);
        case 1: return QString::fromStdString(item.name);
        case 2: return QString::fromStdString(item.category);
        case 3: return QString::fromStdString(item.developer);
        case 4: return QString::fromStdString(item.version);
        case 5: return QString::fromStdString(item.certificateNumber.value_or(""));
        case 6: return QString::fromStdString(item.certificateExpiryDate.value_or(""));
        default: return {};
    }
}

QVariant ProtectionToolTableModel::headerData(int section, Qt::Orientation orientation, int role) const {
    if (orientation != Qt::Horizontal || role != Qt::DisplayRole) {
        return {};
    }

    switch (section) {
        case 0: return "Код реестра";
        case 1: return "Наименование";
        case 2: return "Категория";
        case 3: return "Разработчик";
        case 4: return "Версия";
        case 5: return "Сертификат";
        case 6: return "Срок действия";
        default: return {};
    }
}

void ProtectionToolTableModel::setItems(std::vector<ProtectionTool> items) {
    beginResetModel();
    m_items = std::move(items);
    endResetModel();
}

const ProtectionTool* ProtectionToolTableModel::itemAt(int row) const {
    if (row < 0 || row >= static_cast<int>(m_items.size())) {
        return nullptr;
    }
    return &m_items.at(static_cast<std::size_t>(row));
}
