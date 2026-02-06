#include "rullieracontroller.h"
#include <QObject>
#include <QThread>
#include <iostream>
#include "rulliera.h"

RullieraController::RullieraController(int id, QObject *parent)
    : QObject(parent), m_id(id)
{
}

void RullieraController::start()
{
    m_running = true;
    m_rull = std::make_unique<Rulliera>(m_id);
    // Qui eseguo le istruzioni che ho intenzione di fare con la rulliera
    // (come se fossi nel mio main)
    int pezzi = m_rull->get_pezzi();
    QString dataOra = m_rull->gettimeStamp();
    int quantita = m_rull->getQuantita();
    QString stato = m_rull->getStato();
    cout << "Timestamp nel controller: " <<  qPrintable(dataOra) << endl;
    emit pezziAggiornati(pezzi);
    emit dataOraAggiornato(dataOra);
    emit quantitaAggiornato(quantita);
    emit statoAggiornato(stato);
}

void RullieraController::stop()
{
    m_running = false;
}
