#pragma once
#include <QString>
#include <QJsonObject>
#include <QVector>

// Command: каждое изменение можно выполнить и отменить.
class Command {
public:
    virtual ~Command() = default;
    virtual void execute() = 0;
    virtual void undo() = 0;
};

class AddLessonCommand : public Command {
public:
    AddLessonCommand(QVector<QJsonObject> *data, const QJsonObject &lesson);
    void execute() override;
    void undo() override;
private:
    QVector<QJsonObject> *m_data;
    QJsonObject m_lesson;
    bool m_executed = false;
};

class DeleteLessonCommand : public Command {
public:
    DeleteLessonCommand(QVector<QJsonObject> *data, const QString &id);
    void execute() override;
    void undo() override;
private:
    QVector<QJsonObject> *m_data;
    QString m_id;
    QJsonObject m_removed;
    int m_index = -1;
};
