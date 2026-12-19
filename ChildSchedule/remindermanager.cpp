#include "remindermanager.h"
#include "schedulemodel.h"
#include <QDateTime>
#include <QJsonObject>
ReminderManager::ReminderManager(ScheduleModel *m,QObject *p):QObject(p),m_model(m){
    connect(&m_timer,&QTimer::timeout,this,&ReminderManager::check);m_timer.start(30000);
}
void ReminderManager::setEnabled(bool v){if(m_enabled==v)return;m_enabled=v;emit enabledChanged();}
void ReminderManager::check(){
    if(!m_enabled||!m_model)return;
    const QDateTime now=QDateTime::currentDateTime();
    for(const auto &o:m_model->rawLessons()){
        QDate d=QDate::fromString(o.value("date").toString(),"yyyy-MM-dd");
        QTime t=QTime::fromString(o.value("startTime").toString(),"HH:mm");
        QDateTime lesson(d,t);
        if(lesson.isValid()&&now.secsTo(lesson)>=0&&now.secsTo(lesson)<=60)
            emit reminder("Скоро занятие: "+o.value("title").toString()+" ("+o.value("startTime").toString()+")");
    }
}
