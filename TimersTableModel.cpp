#include <QSettings>
#include <QTextToSpeech>
#include <QMutex>

#include "TimersTableModel.h"

const QStringList TimersTableModel::COLUMNS{"Name", "Timeout"};
const int TimersTableModel::IND_COL_TEXT{0};
const int TimersTableModel::IND_COL_TIME{1};

TimersTableModel::TimersTableModel(const QString &settingsId, QObject *parent)
    : QAbstractTableModel(parent)
{
    m_settingsKey = "TimersTableModel" + settingsId;
    _loadFromSettings();
}

void TimersTableModel::remove(const QModelIndex &index)
{
    beginRemoveRows(QModelIndex{}, index.row(), index.row());
    const auto &id = m_listOfVariantList[index.row()].last().toString();
    m_timers[index.row()]->stop();
    m_timers.removeAt(index.row());
    m_id_rowIndex.remove(id);
    m_listOfVariantList.removeAt(index.row());
    _saveInSettings();
    endRemoveRows();
}

void TimersTableModel::add(const QString &name, const QTime &time)
{
    beginInsertRows(QModelIndex{}, rowCount(), rowCount());
    const auto &id = name + QDateTime::currentDateTime().toString("yyyyMMdd_hhmmss_zzz");
    m_id_rowIndex[id] = m_listOfVariantList.size();
    m_listOfVariantList << QVariantList{name, time, id};
    m_timers << QSharedPointer<QTimer>::create();
    m_timers.last()->setInterval(QTime{0, 0, 0}.msecsTo(time));
    connect(m_timers.last().data(),
            &QTimer::timeout,
            this,
            [id, this](){
        int rowIndex = m_id_rowIndex[id];
        const auto &text = m_listOfVariantList[rowIndex][IND_COL_TEXT].toString();
        static QMutex mutex;
        mutex.lock();
        static QTextToSpeech *tts = new QTextToSpeech(this);
        tts->say(text);
        mutex.unlock();
    });
    m_timers.last()->start();
    _saveInSettings();
    endInsertRows();
}

QVariant TimersTableModel::headerData(
        int section, Qt::Orientation orientation, int role) const
{
    if (orientation == Qt::Horizontal && role == Qt::DisplayRole)
    {
        return COLUMNS[section];
    }
    return QVariant{};
}

int TimersTableModel::rowCount(const QModelIndex &) const
{
    return m_listOfVariantList.size();
}

int TimersTableModel::columnCount(const QModelIndex &parent) const
{
    return COLUMNS.size();
}

QVariant TimersTableModel::data(const QModelIndex &index, int role) const
{
    if (role == Qt::DisplayRole && index.column() == IND_COL_TIME)
    {
        return m_listOfVariantList[index.row()][index.column()].toTime().toString("hh:mm:ss");
    }
    else if (role == Qt::DisplayRole || role == Qt::EditRole)
    {
        return m_listOfVariantList[index.row()][index.column()];
    }
    return QVariant();
}

bool TimersTableModel::setData(const QModelIndex &index, const QVariant &value, int role)
{
    if (role == Qt::EditRole && value != data(index))
    {
        m_listOfVariantList[index.row()][index.column()] = value;
        if (index.column() == IND_COL_TIME)
        {
            const QTime &time = value.toTime();
            m_timers[index.row()]->setInterval(QTime{0, 0, 0}.msecsTo(time));
        }
    }
    return false;
}

Qt::ItemFlags TimersTableModel::flags(const QModelIndex &index) const
{
    return Qt::ItemIsEditable | Qt::ItemIsSelectable | Qt::ItemIsEnabled;
}

void TimersTableModel::_saveInSettings()
{
    QSettings settings;
    settings.setValue(m_settingsKey, QVariant::fromValue(m_listOfVariantList));
}

void TimersTableModel::_loadFromSettings()
{
    QSettings settings;
    auto listOfVariantList = settings.value(
                m_settingsKey).value<QList<QVariantList>>();
    for (const auto &variantList : listOfVariantList)
    {
        add(variantList[0].toString(), variantList[1].toTime());
    }
}

void TimersTableModel::_update_id_rowIndexes()
{
    for (int i=0; i<m_listOfVariantList.size(); ++i)
    {
        m_id_rowIndex[m_listOfVariantList[i].last().toString()] = i;
    }
}
