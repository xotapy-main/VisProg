#include "teacher.h"
#include <QUuid>
QJsonObject Teacher::toJson() const {
    return {{ "id", id }, { "name", name }, { "subject", subject }, { "phone", phone }};
}
Teacher Teacher::fromJson(const QJsonObject &o) {
    Teacher t; t.id=o.value("id").toString(QUuid::createUuid().toString(QUuid::WithoutBraces));
    t.name=o.value("name").toString(); t.subject=o.value("subject").toString(); t.phone=o.value("phone").toString(); return t;
}
