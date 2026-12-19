#include "command.h"
AddLessonCommand::AddLessonCommand(QVector<QJsonObject> *d, const QJsonObject &l) : m_data(d), m_lesson(l) {}
void AddLessonCommand::execute() { if (m_data) { m_data->append(m_lesson); m_executed=true; } }
void AddLessonCommand::undo() {
    if (!m_data || !m_executed) return;
    for (int i=0;i<m_data->size();++i) if (m_data->at(i).value("id").toString()==m_lesson.value("id").toString()) { m_data->removeAt(i); break; }
    m_executed=false;
}
DeleteLessonCommand::DeleteLessonCommand(QVector<QJsonObject> *d, const QString &id) : m_data(d), m_id(id) {}
void DeleteLessonCommand::execute() {
    if (!m_data) return;
    for (int i=0;i<m_data->size();++i) if (m_data->at(i).value("id").toString()==m_id) {
        m_index=i; m_removed=m_data->at(i); m_data->removeAt(i); break;
    }
}
void DeleteLessonCommand::undo() {
    if (m_data && m_index>=0) { m_data->insert(qMin(m_index,m_data->size()),m_removed); m_index=-1; }
}
