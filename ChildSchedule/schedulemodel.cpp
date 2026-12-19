#include "schedulemodel.h"
#include <QStandardPaths>
#include <QDir>
#include <QFile>
#include <QJsonDocument>
#include <QJsonArray>
#include <QDate>
#include <QMap>
#include <QTime>
#include <QUuid>
#include <QRegularExpression>
#include "schedulecomponent.h"

ScheduleModel::ScheduleModel(QObject *p) : QAbstractListModel(p) { load(); }
QString ScheduleModel::storagePath() const {
    QString dir=QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir().mkpath(dir); return dir+"/schedule.json";
}
void ScheduleModel::load() {
    QFile f(storagePath());
    if (f.open(QIODevice::ReadOnly)) {
        QJsonObject root=QJsonDocument::fromJson(f.readAll()).object();
        m_lessons.clear(); m_children.clear(); m_teachers.clear();
        for (auto v:root.value("lessons").toArray()) m_lessons.append(v.toObject());
        for (auto v:root.value("children").toArray()) m_children.append(Child::fromJson(v.toObject()));
        for (auto v:root.value("teachers").toArray()) m_teachers.append(Teacher::fromJson(v.toObject()));
    }
    if (m_children.isEmpty()) { addChild("Алиса","8"); addChild("Максим","10"); }
    if (m_teachers.isEmpty()) { addTeacher("Анна Смирнова","Английский язык",""); addTeacher("Иван Петров","Музыка",""); }
    if (m_selectedChildId.isEmpty() && !m_children.isEmpty()) m_selectedChildId=m_children.first().id;
    refresh(); emit childrenChanged(); emit teachersChanged();
}
void ScheduleModel::save() {
    QJsonArray ls,cs,ts;

    QMap<QString,std::shared_ptr<DaySchedule>> days;
    for (const auto &o:m_lessons) {
        QString d=o.value("date").toString();
        if (!days.contains(d)) days[d]=std::make_shared<DaySchedule>(d);
        days[d]->add(std::make_shared<LessonItem>(o));
    }
    for (auto it=days.cbegin();it!=days.cend();++it) {
        const auto arr=it.value()->serialize(); for (const auto &v:arr) ls.append(v);
    }
    for (const auto &c:m_children) cs.append(c.toJson());
    for (const auto &t:m_teachers) ts.append(t.toJson());
    QJsonObject root{{"lessons",ls},{"children",cs},{"teachers",ts}};
    QFile f(storagePath()); if (f.open(QIODevice::WriteOnly)) f.write(QJsonDocument(root).toJson(QJsonDocument::Indented));
}
int ScheduleModel::rowCount(const QModelIndex &parent) const {
    if (parent.isValid()) return 0; int n=0; for (const auto &o:m_lessons) if (visible(o)) ++n; return n;
}
QVariant ScheduleModel::data(const QModelIndex &idx,int role) const {
    if (!idx.isValid()) return {};
    int n=-1; const QJsonObject *found=nullptr;
    for (const auto &o:m_lessons) if (visible(o) && ++n==idx.row()) { found=&o; break; }
    if (!found) return {};
    const auto &o=*found;
    switch(role) {
    case IdRole:return o.value("id").toString(); case TitleRole:return o.value("title").toString();
    case SubjectRole:return o.value("subject").toString(); case TeacherRole:return o.value("teacher").toString();
    case DateRole:return o.value("date").toString(); case StartRole:return o.value("startTime").toString();
    case EndRole:return o.value("endTime").toString(); case PlaceRole:return o.value("place").toString();
    case DirectionRole:return o.value("direction").toString(); case ChildIdRole:return o.value("childId").toString();
    } return {};
}
QHash<int,QByteArray> ScheduleModel::roleNames() const {
    return {{IdRole,"lessonId"},{TitleRole,"title"},{SubjectRole,"subject"},{TeacherRole,"teacher"},
            {DateRole,"date"},{StartRole,"startTime"},{EndRole,"endTime"},{PlaceRole,"place"},
            {DirectionRole,"direction"},{ChildIdRole,"childId"}};
}
bool ScheduleModel::visible(const QJsonObject &o) const {
    if (!m_selectedChildId.isEmpty() && o.value("childId").toString()!=m_selectedChildId) return false;
    if (!m_direction.isEmpty() && m_direction!="Все направления" && o.value("direction").toString()!=m_direction) return false;
    if (!m_search.trimmed().isEmpty()) {
        QString hay=(o.value("title").toString()+" "+o.value("subject").toString()+" "+o.value("teacher").toString()+" "+o.value("place").toString());
        if (!hay.contains(m_search,Qt::CaseInsensitive)) return false;
    } return true;
}
void ScheduleModel::refresh(){ beginResetModel(); endResetModel(); }
void ScheduleModel::setSelectedChildId(const QString &id){ if(m_selectedChildId==id)return; m_selectedChildId=id; emit selectedChildIdChanged(); refresh(); }
void ScheduleModel::setSearchText(const QString &s){m_search=s;refresh();emit filtersChanged();}
void ScheduleModel::setDirectionFilter(const QString &s){m_direction=s;refresh();emit filtersChanged();}
QVariantList ScheduleModel::childProfiles() const {
    QVariantList a; for(const auto &c:m_children) a.append(QVariantMap{{"id",c.id},{"name",c.name},{"age",c.age}}); return a;
}
QVariantList ScheduleModel::teachers() const {
    QVariantList a; for(const auto &t:m_teachers) a.append(QVariantMap{{"id",t.id},{"name",t.name},{"subject",t.subject},{"phone",t.phone}}); return a;
}
void ScheduleModel::addChild(const QString &name,const QString &age) {
    if(name.trimmed().isEmpty()) return; Child c; c.id=QUuid::createUuid().toString(QUuid::WithoutBraces); c.name=name.trimmed(); c.age=age;
    m_children.append(c); if(m_selectedChildId.isEmpty()) setSelectedChildId(c.id); save(); emit childrenChanged();
}
void ScheduleModel::addTeacher(const QString &name,const QString &subject,const QString &phone) {
    if(name.trimmed().isEmpty()) return; Teacher t; t.id=QUuid::createUuid().toString(QUuid::WithoutBraces); t.name=name.trimmed(); t.subject=subject; t.phone=phone;
    m_teachers.append(t); save(); emit teachersChanged();
}
void ScheduleModel::addLesson(const QString &childId,const QString &title,const QString &subject,const QString &teacher,
 const QString &date,const QString &start,const QString &end,const QString &place,const QString &direction,bool repeatWeekly,const QString &repeatUntil) {
    if(title.trimmed().isEmpty()||!QDate::fromString(date,"yyyy-MM-dd").isValid()||start.isEmpty()) { emit message("Проверьте название, дату и время занятия."); return; }
    QDate first=QDate::fromString(date,"yyyy-MM-dd"), last=repeatWeekly?QDate::fromString(repeatUntil,"yyyy-MM-dd"):first;
    if(!last.isValid()||last<first) last=first;
    for(QDate d=first;d<=last;d=d.addDays(1)) {
        if(repeatWeekly && d!=first && d.dayOfWeek()!=first.dayOfWeek()) continue;
        QJsonObject o{{"id",QUuid::createUuid().toString(QUuid::WithoutBraces)},{"childId",childId},{"title",title},
            {"subject",subject},{"teacher",teacher},{"date",d.toString("yyyy-MM-dd")},{"startTime",start},
            {"endTime",end},{"place",place},{"direction",direction}};
        auto cmd=std::make_unique<AddLessonCommand>(&m_lessons,o); cmd->execute(); m_lastCommand=std::move(cmd);
    }
    save(); refresh(); emit message("Занятие добавлено в расписание.");
}
void ScheduleModel::updateLesson(const QString &id,const QString &title,const QString &subject,const QString &teacher,
 const QString &date,const QString &start,const QString &end,const QString &place,const QString &direction) {
    for(auto &o:m_lessons) if(o.value("id").toString()==id) {
        o.insert("title",title);o.insert("subject",subject);o.insert("teacher",teacher);o.insert("date",date);
        o.insert("startTime",start);o.insert("endTime",end);o.insert("place",place);o.insert("direction",direction);
        save();refresh();emit message("Изменения сохранены.");return;
    }
}
void ScheduleModel::removeLesson(const QString &id) {
    auto cmd=std::make_unique<DeleteLessonCommand>(&m_lessons,id); cmd->execute(); m_lastCommand=std::move(cmd); save();refresh();emit message("Занятие удалено. Можно отменить последнее действие.");
}
void ScheduleModel::undo(){if(m_lastCommand){m_lastCommand->undo();m_lastCommand.reset();save();refresh();emit message("Последнее действие отменено.");}else emit message("Нет действия для отмены.");}
void ScheduleModel::clearFilters(){m_search.clear();m_direction.clear();refresh();emit filtersChanged();}
