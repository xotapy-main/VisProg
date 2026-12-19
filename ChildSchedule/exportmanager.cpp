#include "exportmanager.h"
#include "schedulemodel.h"
#include <QFileDialog>
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QStandardPaths>
ExportManager::ExportManager(ScheduleModel *m,QObject *p):QObject(p),m_model(m){}
void ExportManager::exportJson(){
    QString path=QFileDialog::getSaveFileName(nullptr,"Экспорт расписания","","JSON (*.json)");
    if(path.isEmpty())return; m_model->save();
    QFile src(QStandardPaths::writableLocation(QStandardPaths::AppDataLocation)+"/schedule.json");
    if(src.open(QIODevice::ReadOnly)){QFile dst(path);if(dst.open(QIODevice::WriteOnly)){dst.write(src.readAll());emit message("Расписание экспортировано.");}}
}
void ExportManager::importJson(const QUrl &url){
    QString path=url.isLocalFile()?url.toLocalFile():url.toString();
    if(path.isEmpty()){path=QFileDialog::getOpenFileName(nullptr,"Импорт расписания","","JSON (*.json)");}
    if(path.isEmpty())return;
    QFile f(path); if(!f.open(QIODevice::ReadOnly)){emit message("Не удалось открыть файл.");return;}
    QJsonObject root=QJsonDocument::fromJson(f.readAll()).object();
    QJsonArray arr=root.value("lessons").toArray();
    if(arr.isEmpty()){emit message("В файле нет занятий.");return;}
    m_model->rawLessons().clear();for(auto v:arr)m_model->rawLessons().append(v.toObject());
    m_model->save();m_model->load();emit message("Расписание импортировано.");
}
