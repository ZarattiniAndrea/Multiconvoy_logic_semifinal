#ifndef RULLIERACONTROLLER_H
#define RULLIERACONTROLLER_H
#include <QObject>
#include <QThread>
#include "rulliera.h"

class RullieraController: public QObject
{
    Q_OBJECT
public:
    explicit RullieraController(int id, QObject *parent = nullptr); // Dichiarazione del costruttore

public slots:
    void start();    // Avvio il loop di lavoro
    void stop();     // Fermo il loop

signals:
    // Segnali verso Model/QML
    void pezziAggiornati(int pezzi);
    void dataOraAggiornato(QString dataOra);
    void quantitaAggiornato(int quantita);
    void statoAggiornato(QString stato);
    void finished(); // Segnale quando il thread termina

private:
    int m_id;
    std::unique_ptr<Rulliera> m_rull; // Logica della rulliera
    std::atomic_bool m_running{false}; // flag per il loop sicuro

};

#endif // RULLIERACONTROLLER_H
