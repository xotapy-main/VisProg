#include "schedulecomponent.h"
QJsonArray DaySchedule::serialize() const {
    QJsonArray result;
    for (const auto &child : m_children) {
        const QJsonArray items = child->serialize();
        for (const auto &item : items) result.append(item);
    }
    return result;
}
