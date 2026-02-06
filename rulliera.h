#ifndef RULLIERA_H
#define RULLIERA_H
#include <QObject>
#include <QTimer>
#include "modbusclient.h"

class Rulliera //qui vado sostanzialmente a creare l'oggetto rulliera
{
public:
    Rulliera(const int id);
    ~Rulliera();

    void pezzi_iniziali();
    void pezzi_presenti();
    void elimina_rulliera();
    int get_pezzi();
    QString gettimeStamp();
    int getQuantita();
    QString getStato();



private:
    int m_pezzi; // la m davanti indica che la variabile è privata. Convenzione standard Qt.
    int id_rulliera;
    QString m_timestamp;
    QString m_stato;
    int m_mittente;
    int m_quantita;
    QString m_statoOrdine;
    int client_socket;
    bool front_result;
    bool back_result;
    bool front_prectoggle;
    bool back_prectoggle;
    bool current_front_toggle;
    bool current_back_toggle;
    ModbusClient* client; // Puntatore al client Modbus
};
#endif // RULLIERA_H
