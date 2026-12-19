#include "lesson.h"
#include <QUuid>
QJsonObject Lesson::toJson() const {
    return {{ "id", id }, {"childId", childId}, {"title", title}, {"subject", subject},
             {"teacher", teacher}, {"date", date}, {"startTime", startTime},
             {"endTime", endTime}, {"place", place}, {"direction", direction}};
}
Lesson Lesson::fromJson(const QJsonObject &o) {
    Lesson l; l.id=o.value("id").toString(QUuid::createUuid().toString(QUuid::WithoutBraces));
    l.childId=o.value("childId").toString(); l.title=o.value("title").toString();
    l.subject=o.value("subject").toString(); l.teacher=o.value("teacher").toString();
    l.date=o.value("date").toString(); l.startTime=o.value("startTime").toString();
    l.endTime=o.value("endTime").toString(); l.place=o.value("place").toString();
    l.direction=o.value("direction").toString(); return l;
}
