#include "rullieramodel.h"

RullieraModel::RullieraModel(QObject *parent)
    : QObject(parent)
{
}

int RullieraModel::pezzi() const
{
    return m_pezzi;
}

QString RullieraModel::dataOra() const
{
    return m_dataOra;
}

int RullieraModel::quantita() const
{
    return m_quantita;
}

QString RullieraModel::stato() const
{
    return m_stato;
}
