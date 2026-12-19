#pragma once
#include <QString>
#include <QJsonObject>

class Lesson {
public:
    QString id, childId, title, subject, teacher, date, startTime, endTime, place, direction;
    QJsonObject toJson() const;
    static Lesson fromJson(const QJsonObject &obj);
};
