#pragma once
#include <QString>
#include <QJsonObject>

class Teacher {
public:
    QString id, name, subject, phone;
    QJsonObject toJson() const;
    static Teacher fromJson(const QJsonObject &obj);
};
