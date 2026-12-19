#include "child.h"
#include <QUuid>
QJsonObject Child::toJson() const {
    return {{ "id", id }, { "name", name }, { "age", age }};
}
Child Child::fromJson(const QJsonObject &o) {
    Child c; c.id=o.value("id").toString(QUuid::createUuid().toString(QUuid::WithoutBraces));
    c.name=o.value("name").toString(); c.age=o.value("age").toString(); return c;
}
