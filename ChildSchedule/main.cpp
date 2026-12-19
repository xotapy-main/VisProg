#include <QApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QQuickStyle>
#include <QPalette>
#include <QUrl>

#include "schedulemodel.h"
#include "exportmanager.h"
#include "remindermanager.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    QCoreApplication::setOrganizationName("StudentProject");
    QCoreApplication::setApplicationName("ChildSchedule");

    // Собственный стиль Light = Basic + скруглённые кнопки (qml/Light).
    QQuickStyle::setStyle("Light");
    QPalette pal;
    pal.setColor(QPalette::Window, QColor("#F4F6FA"));
    pal.setColor(QPalette::Base, QColor(Qt::white));
    pal.setColor(QPalette::AlternateBase, QColor("#F7F9FC"));
    pal.setColor(QPalette::Text, QColor("#24324A"));
    pal.setColor(QPalette::WindowText, QColor("#24324A"));
    pal.setColor(QPalette::Button, QColor("#E9E9EB"));
    pal.setColor(QPalette::ButtonText, QColor("#24324A"));
    pal.setColor(QPalette::Highlight, QColor("#0A84FF"));
    pal.setColor(QPalette::HighlightedText, QColor(Qt::white));
    pal.setColor(QPalette::PlaceholderText, QColor("#738099"));
    pal.setColor(QPalette::ToolTipBase, QColor(Qt::white));
    pal.setColor(QPalette::ToolTipText, QColor("#24324A"));
    QApplication::setPalette(pal);

    ScheduleModel schedule;
    ExportManager exporter(&schedule);
    ReminderManager reminders(&schedule);

    QQmlApplicationEngine engine;
    engine.addImportPath(QStringLiteral("qrc:/qml"));
    engine.rootContext()->setContextProperty("scheduleModel", &schedule);
    engine.rootContext()->setContextProperty("exportManager", &exporter);
    engine.rootContext()->setContextProperty("reminderManager", &reminders);

    const QUrl mainQmlUrl(QStringLiteral("qrc:/qml/Main.qml"));
    engine.load(mainQmlUrl);

    if (engine.rootObjects().isEmpty())
        return -1;

    return app.exec();
}
