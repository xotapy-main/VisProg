#pragma once
#include <QObject>
#include <QTimer>
class ScheduleModel;
class ReminderManager : public QObject {
    Q_OBJECT
    Q_PROPERTY(bool enabled READ enabled WRITE setEnabled NOTIFY enabledChanged)
public:
    explicit ReminderManager(ScheduleModel *model, QObject *parent=nullptr);
    bool enabled() const { return m_enabled; }
    void setEnabled(bool value);
signals:
    void enabledChanged();
    void reminder(const QString &text);
private slots:
    void check();
private:
    ScheduleModel *m_model;
    QTimer m_timer;
    bool m_enabled=true;
};
