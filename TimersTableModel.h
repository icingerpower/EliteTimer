#ifndef TIMERSTABLEMODEL_H
#define TIMERSTABLEMODEL_H

#include <QAbstractItemModel>
#include <QSharedPointer>
#include <QTimer>
#include <QTime>

class TimersTableModel : public QAbstractTableModel
{
    Q_OBJECT

public:
    explicit TimersTableModel(const QString &settingsId, QObject *parent = nullptr);

    void remove(const QModelIndex &index);
    void add(const QString &name, const QTime &time);
    // Header:
    QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override;


    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    int columnCount(const QModelIndex &parent = QModelIndex()) const override;

    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;

    bool setData(const QModelIndex &index, const QVariant &value, int role = Qt::EditRole) override;
    Qt::ItemFlags flags(const QModelIndex &index) const override;

private:
    static const QStringList COLUMNS;
    static const int IND_COL_TEXT;
    static const int IND_COL_TIME;
    QList<QVariantList> m_listOfVariantList;
    void _saveInSettings();
    void _loadFromSettings();
    QString m_settingsKey;
    QList<QSharedPointer<QTimer>> m_timers;
    QHash<QString, int> m_id_rowIndex;
    void _update_id_rowIndexes();
};

#endif // TIMERSTABLEMODEL_H
