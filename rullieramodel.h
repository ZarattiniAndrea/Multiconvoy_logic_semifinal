#ifndef RULLIERAMODEL_H
#define RULLIERAMODEL_H
#include <QObject>

class RullieraModel : public QObject
{
    Q_OBJECT
    Q_PROPERTY(int pezzi READ pezzi NOTIFY pezziChanged)
    Q_PROPERTY(QString dataOra READ dataOra NOTIFY dataOraChanged)
    Q_PROPERTY(int quantita READ quantita NOTIFY quantitaChanged)
    Q_PROPERTY(QString stato READ stato NOTIFY statoChanged)

public:
    RullieraModel(QObject *parent = nullptr);

    int pezzi() const;
    QString dataOra() const;
    int quantita() const;
    QString stato() const;

//Questi public Slots prendono in gresso il segnale emesso dal controller
//e lo rimandano al QML
public slots:
    void setPezzi(int nuoviPezzi) {
        if(m_pezzi == nuoviPezzi) return;
        m_pezzi = nuoviPezzi;
        emit pezziChanged();
    }

    void setDataOra(QString nuovaDataOra) {
        m_dataOra = nuovaDataOra;
        emit dataOraChanged();
    }

    void setQuantita(int quantita) {
        m_quantita = quantita;
        emit quantitaChanged();
    }

    void setStato(QString stato) {
        m_stato = stato;
        emit statoChanged();
    }

//signals sono invece i segnali che VENGONO EMESSI in risposta al effettuato da qualche funzione
signals:
    void pezziChanged();
    void dataOraChanged();
    void quantitaChanged();
    void statoChanged();

private:
    int m_pezzi;
    QString m_dataOra;
    int m_quantita;
    QString m_stato;
};

#endif // RULLIERAMODEL_H
