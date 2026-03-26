#include "app/ApplicationContext.h"
#include "infrastructure/Logger.h"
#include "ui/LoginDialog.h"
#include "ui/MainWindow.h"

#include <QApplication>
#include <QMessageBox>
#include <exception>

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);

    try {
        ApplicationContext context("config/app.ini");

        LoginDialog loginDialog(context.authService());
        if (loginDialog.exec() != QDialog::Accepted ||
            !loginDialog.authenticatedUser().has_value()) {
            return 0;
        }

        MainWindow window(
            context.protectionToolService(),
            context.userAdminService(),
            *loginDialog.authenticatedUser()
        );

        window.setWindowTitle(context.appTitle());
        window.show();

        return app.exec();
    } catch (const std::exception& ex) {
        Logger::error(QString::fromUtf8(ex.what()));
        QMessageBox::critical(nullptr, "Критическая ошибка", QString::fromUtf8(ex.what()));
        return 1;
    }
}