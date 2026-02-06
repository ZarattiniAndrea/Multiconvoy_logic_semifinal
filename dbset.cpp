#include <iostream>
#include <QGUIApplication>
#include <QDateTime>
#include <QSqlDatabase>
#include <QCoreApplication>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QDir>
#include <QStandardPaths>
#include "dbset.h"
using namespace std;


DatabaseManager::DatabaseManager(const QString &path, QObject *parent): QObject(parent), dbPath(path) {
    db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName(path);

    if(!db.open()){
        qDebug() << "Errore: " << db.lastError().text();
        cerr << "Errore nell'apertura del database!" << endl;
        return;
    }

    setupDatabase();
}

DatabaseManager::~DatabaseManager() {
    if(db.isOpen())
        db.close();
}

void DatabaseManager::setupDatabase(){
    QSqlQuery query;
    if(!query.exec("CREATE TABLE IF NOT EXISTS rulliera("
                    "id_rulliera INTEGER PRIMARY KEY,"
                    "pezzi INTEGER,"
                    "data_ora TIMESTAMP DEFAULT CURRENT_TIMESTAMP,"
                    "stato TEXT,"
                    "mittente INTEGER,"
                    "quantita INTEGER,"
                    "stato_ordine TEXT"
                    ");")){
        qDebug() << "Errore creazione tabella: " << query.lastError().text();
        db.close();
    }

    // inserisco dei primi valori di prova
    if(!query.exec("INSERT OR IGNORE INTO rulliera VALUES (1, 0, CURRENT_TIMESTAMP, 'VUOTA', 0, 0, 'TERMINATO');")){
        qDebug() << "Errore inserimento primi dati di prova" << query.lastError().text();
    }

    // Verifico i dati presenti
    if(!query.exec("SELECT * FROM rulliera"))
        qDebug() << "Errore inserimento primi dati di prova" << query.lastError().text();

    while(query.next()){
        int id_rull = query.value(0).toInt();
        int pezzi = query.value(1).toInt();
        QString timestamp = query.value(2).toString();
        QString stato = query.value(3).toString();
        int mittente = query.value(4).toInt();
        int quantita = query.value(5).toInt();
        QString stato_ordine = query.value(6).toString();

        qDebug() << "Id rull - pezzi - time - stato - mittente - quantita - stato_ordine";
        qDebug() << id_rull << pezzi << timestamp << stato << mittente << quantita << stato_ordine;
    }


    cout << "Database aperto con successo!";
}

int DatabaseManager::getNumPezzi(int id){
    QSqlQuery query(db);

    //uso un placeholder per sicurezza
    query.prepare("SELECT pezzi FROM rulliera WHERE id = :id");
    query.bindValue(":id", id);

    if(!query.exec()){
        qDebug() << "Errore selezione pezzi della rulliera: " << query.lastError().text();
        return -1;
    }

    if(query.next()) { //restituisce true se esiste almeno un record
        int pezzi = query.value(0).toInt();
        return pezzi;
    }else{
        qDebug() << "Rulliera con id " << id << "non trovata!";
        return -1;
    }
}

bool DatabaseManager::insertValues(int id, int pezzi, const QString &stato, int mittente, int quantita, const QString &stato_ordine) {
    if(!db.isOpen()){
        qDebug() << "DB non aperto!";
        return false;
    }

    if(!db.tables().contains("rulliera")){
        qDebug() << "Tabella 'rulliera' non esiste";
        return false;
    }
    QSqlQuery query(db);

    QDateTime now = QDateTime::currentDateTime();
    QString nowStr = now.toString("yyyy-MM-dd HH:mm:ss"); //Formato compatibile con SQLite

    // inserisco i valori
    // preparo la query
    query.prepare("UPDATE rulliera SET "
                  "pezzi = :pezzi, "
                  "data_ora = :data_ora, "
                  "stato = :stato, "
                  "mittente = :mittente, "
                  "quantita = :quantita, "
                  "stato_ordine = :stato_ordine "
                  "WHERE id_rulliera = :id_rulliera");

    // associo i valori
    query.bindValue(":id_rulliera",id);
    query.bindValue(":pezzi",pezzi);
    query.bindValue(":data_ora", nowStr);
    query.bindValue(":stato",stato);
    query.bindValue(":mittente",mittente);
    query.bindValue(":quantita",quantita);
    query.bindValue(":stato_ordine",stato_ordine);

    qDebug() << "Query:" << query.lastQuery();
    qDebug() << "Bind values:" << query.boundValues();

    //eseguo la query
    if(!query.exec()){
        qDebug() << "Errore inserimento record: " << query.lastError().text();
        return false;
    }

    return true;
}

QString DatabaseManager::getDatabasePath(){
    //Ottengo il percorso
    QString appDirPath = QCoreApplication::applicationDirPath();

    //Creo il percorso
    QString dbPath = QDir(appDirPath).filePath("Rulliere.db");

    //Stampo il percorso del db
    qDebug() << "Percorso del database: " << dbPath;

    return dbPath;
}

RullieraData DatabaseManager::getValues(int id_rulliera){
    RullieraData data;

    if(!db.isOpen()){
        qDebug() << "DB non aperto!";
        return data;
    }

    QSqlQuery query(db);
    query.prepare("SELECT pezzi, data_ora, stato, mittente, quantita, stato_ordine FROM rulliera WHERE id_rulliera = :id");
    query.bindValue(":id", id_rulliera);

    if(query.exec() && query.next()){
        data.pezzi = query.value("pezzi").toInt();
        data.dataOra = query.value("data_ora").toString();
        data.stato = query.value("stato").toString();
        data.mittente = query.value("mittente").toInt();
        data.quantita= query.value("quantita").toInt();
        data.statoOrdine = query.value("statoOrdine").toString();
    }

    return data;
}
