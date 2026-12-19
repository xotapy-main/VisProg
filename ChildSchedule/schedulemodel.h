#pragma once
#include <QAbstractListModel>
#include <QVector>
#include <QJsonObject>
#include <QTimer>
#include <memory>
#include "child.h"
#include "teacher.h"
#include "lesson.h"
#include "command.h"

class ScheduleModel : public QAbstractListModel {
    Q_OBJECT
    Q_PROPERTY(QString selectedChildId READ selectedChildId WRITE setSelectedChildId NOTIFY selectedChildIdChanged)
    Q_PROPERTY(QString searchText READ searchText WRITE setSearchText NOTIFY filtersChanged)
    Q_PROPERTY(QString directionFilter READ directionFilter WRITE setDirectionFilter NOTIFY filtersChanged)
    Q_PROPERTY(QVariantList childProfiles READ childProfiles NOTIFY childrenChanged)
    Q_PROPERTY(QVariantList teachers READ teachers NOTIFY teachersChanged)
public:
    enum Roles { IdRole=Qt::UserRole+1, TitleRole, SubjectRole, TeacherRole, DateRole,
                 StartRole, EndRole, PlaceRole, DirectionRole, ChildIdRole };
    explicit ScheduleModel(QObject *parent=nullptr);
    int rowCount(const QModelIndex &parent=QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role) const override;
    QHash<int,QByteArray> roleNames() const override;

    QString selectedChildId() const { return m_selectedChildId; }
    void setSelectedChildId(const QString &id);
    QString searchText() const { return m_search; }
    void setSearchText(const QString &s);
    QString directionFilter() const { return m_direction; }
    void setDirectionFilter(const QString &s);
    QVariantList childProfiles() const;
    QVariantList teachers() const;

    Q_INVOKABLE void addChild(const QString &name, const QString &age);
    Q_INVOKABLE void addTeacher(const QString &name, const QString &subject, const QString &phone);
    Q_INVOKABLE void addLesson(const QString &childId, const QString &title, const QString &subject,
                               const QString &teacher, const QString &date, const QString &start,
                               const QString &end, const QString &place, const QString &direction,
                               bool repeatWeekly=false, const QString &repeatUntil=QString());
    Q_INVOKABLE void updateLesson(const QString &id, const QString &title, const QString &subject,
                                  const QString &teacher, const QString &date, const QString &start,
                                  const QString &end, const QString &place, const QString &direction);
    Q_INVOKABLE void removeLesson(const QString &id);
    Q_INVOKABLE void undo();
    Q_INVOKABLE void clearFilters();
    Q_INVOKABLE int lessonCount() const { return m_lessons.size(); }
    Q_INVOKABLE void save();
    Q_INVOKABLE void load();
    QVector<QJsonObject> &rawLessons() { return m_lessons; }
signals:
    void selectedChildIdChanged();
    void filtersChanged();
    void childrenChanged();
    void teachersChanged();
    void message(const QString &text);
private:
    QVector<QJsonObject> m_lessons;
    QVector<Child> m_children;
    QVector<Teacher> m_teachers;
    QString m_selectedChildId, m_search, m_direction;
    std::unique_ptr<Command> m_lastCommand;
    QString storagePath() const;
    void refresh();
    bool visible(const QJsonObject &o) const;
};
