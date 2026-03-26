#pragma once

#include "domain/ProtectionTool.h"

#include <QDialog>

class QLineEdit;
class QTextEdit;
class QDialogButtonBox;

class ToolFormDialog : public QDialog {
    Q_OBJECT

public:
    explicit ToolFormDialog(QWidget* parent = nullptr);

    void setTool(const ProtectionTool& tool);
    ProtectionTool tool() const;
    void setEditMode(bool editMode);

private:
    QLineEdit* m_registryCodeEdit{nullptr};
    QLineEdit* m_nameEdit{nullptr};
    QLineEdit* m_categoryEdit{nullptr};
    QLineEdit* m_developerEdit{nullptr};
    QLineEdit* m_versionEdit{nullptr};
    QLineEdit* m_certificateNumberEdit{nullptr};
    QLineEdit* m_certificateDateEdit{nullptr};
    QLineEdit* m_supportedOsEdit{nullptr};
    QLineEdit* m_licenseTypeEdit{nullptr};
    QTextEdit* m_descriptionEdit{nullptr};
    QDialogButtonBox* m_buttonBox{nullptr};
};
