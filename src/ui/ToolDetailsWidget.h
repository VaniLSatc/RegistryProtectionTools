#pragma once

#include "domain/ProtectionTool.h"

#include <QWidget>

class QLabel;

class ToolDetailsWidget : public QWidget {
    Q_OBJECT

public:
    explicit ToolDetailsWidget(QWidget* parent = nullptr);

    void setTool(const ProtectionTool* tool);
    void clear();

private:
    QLabel* m_registryCodeValue{nullptr};
    QLabel* m_nameValue{nullptr};
    QLabel* m_categoryValue{nullptr};
    QLabel* m_developerValue{nullptr};
    QLabel* m_versionValue{nullptr};
    QLabel* m_certificateNumberValue{nullptr};
    QLabel* m_certificateDateValue{nullptr};
    QLabel* m_supportedOsValue{nullptr};
    QLabel* m_licenseTypeValue{nullptr};
    QLabel* m_descriptionValue{nullptr};
};
