#pragma once
#include <QJsonObject>
#include <QString>
#include <QJsonArray>
#include <memory>
#include <vector>

// Composite: единый интерфейс для отдельного занятия и группы занятий.
class ScheduleComponent {
public:
    virtual ~ScheduleComponent() = default;
    virtual QJsonArray serialize() const = 0;
};

class LessonItem : public ScheduleComponent {
public:
    explicit LessonItem(const QJsonObject &lesson) : m_lesson(lesson) {}
    QJsonArray serialize() const override { return QJsonArray{m_lesson}; }
private:
    QJsonObject m_lesson;
};

class DaySchedule : public ScheduleComponent {
public:
    explicit DaySchedule(const QString &day) : m_day(day) {}
    void add(std::shared_ptr<ScheduleComponent> item) { m_children.push_back(item); }
    QJsonArray serialize() const override;
private:
    QString m_day;
    std::vector<std::shared_ptr<ScheduleComponent>> m_children;
};
