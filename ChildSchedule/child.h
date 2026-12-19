#pragma once
#include <QString>
#include <QJsonObject>

class Child {
public:
    QString id, name, age;
    QJsonObject toJson() const;
    static Child fromJson(const QJsonObject &obj);
};
