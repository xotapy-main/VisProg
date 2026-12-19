#pragma once
#include <QObject>
#include <QUrl>
class ScheduleModel;
class ExportManager : public QObject {
    Q_OBJECT
public:
    explicit ExportManager(ScheduleModel *model, QObject *parent=nullptr);
    Q_INVOKABLE void exportJson();
    Q_INVOKABLE void importJson(const QUrl &url);
signals:
    void message(const QString &text);
private:
    ScheduleModel *m_model;
};
