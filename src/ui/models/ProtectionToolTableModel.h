#pragma once

#include "domain/ProtectionTool.h"

#include <QAbstractTableModel>
#include <vector>

class ProtectionToolTableModel : public QAbstractTableModel {
    Q_OBJECT

public:
    explicit ProtectionToolTableModel(QObject* parent = nullptr);

    int rowCount(const QModelIndex& parent = QModelIndex()) const override;
    int columnCount(const QModelIndex& parent = QModelIndex()) const override;
    QVariant data(const QModelIndex& index, int role) const override;
    QVariant headerData(int section, Qt::Orientation orientation, int role) const override;

    void setItems(std::vector<ProtectionTool> items);
    const ProtectionTool* itemAt(int row) const;

private:
    std::vector<ProtectionTool> m_items;
};
