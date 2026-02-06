#ifndef DATABASEMANAGER_H
#define DATABASEMANAGER_H
#include <QObject>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>

struct RullieraData{
    int pezzi = 0;
    QString dataOra;
    QString stato;
    int mittente = 0;
    int quantita = 0;
    QString statoOrdine;
};


class DatabaseManager : public QObject {
    Q_OBJECT

public:
    DatabaseManager(const QString &path, QObject *parent=nullptr);
    ~DatabaseManager() override;

    int getNumPezzi(int id);
    bool insertValues(int id, int pezzi, const QString &stato, int mittente, int quantita, const QString &stato_ordine);
    RullieraData getValues(int id_rulliera);

private:
    void setupDatabase();
    QString getDatabasePath();
    QString dbPath;
    QSqlDatabase db;
};


#endif
