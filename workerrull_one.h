#ifndef WORKERRULL_ONE_H
#define WORKERRULL_ONE_H
#include <QObject>
#include <QThread>
#include "rulliera.h"

class WorkerRull_one : public QObject {
    Q_OBJECT

    Q_PROPERTY(int pezzi READ pezzi NOTIFY pezziChanged)

public:
    explicit Worker(QObject *parent=nullptr);

    int pezzi() const;

public slots:
    void doWork();

signals:
    void pezziChanged();
    void finished();

private:
    Rulliera m_rull;
};

#endif // WORKERRULL_ONE_H
