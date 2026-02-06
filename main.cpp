#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QThread>
#include <iostream>
#include "dbset.h"
#include "rulliera.h"
#include "rullieramodel.h"
#include "rullieracontroller.h"
using namespace std;

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    QQmlApplicationEngine engine;

    RullieraModel *model = new RullieraModel;
    RullieraController *controller = new RullieraController(1); //la creazione di un controller
    // (con id associato) comporta la crezione di una nuova rulliera con quell'id

    //creo il thread e ci metto il worker.
    //il worker è colui che implementa il lavoro
    QThread *thread = new QThread; //Creo un nuovo thread
    controller->moveToThread(thread);

    //COLLEGAMENTO TRA CONTROLLER --> MODEL
    QObject::connect(controller, &RullieraController::pezziAggiornati,
                    model, &RullieraModel::setPezzi);
    QObject::connect(controller, &RullieraController::dataOraAggiornato,
                    model, &RullieraModel::setDataOra);
    QObject::connect(controller, &RullieraController::quantitaAggiornato,
                    model, &RullieraModel::setQuantita);
    QObject::connect(controller, &RullieraController::statoAggiornato,
                    model, &RullieraModel::setStato);
    // Avvio thread
    QObject::connect(thread, &QThread::started, controller, &RullieraController::start);

    QObject::connect(controller, &RullieraController::finished, thread, &QThread::quit);
    QObject::connect(thread, &QThread::finished, thread, &QObject::deleteLater);
    QObject::connect(thread, &QThread::finished, controller, &QObject::deleteLater);

    thread->start();


    //QObject::connect(thread, &QThread::started, worker, &WorkerRull_one::doWork); //quando il thread parte inizia doWork
    //QObject::connect(worker, &WorkerRull_one::finished, thread, &QThread::quit); //quando il lvaoro finisce si chiude il thread
    //QObject::connect(worker, &WorkerRull_one::finished, worker, &QObject::deleteLater); //clean della memoria
    //QObject::connect(thread, &QThread::finished, thread, &QObject::deleteLater); //clean della memoria

    engine.rootContext()->setContextProperty("rullieraModel",model);
    QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreationFailed,
        &app,
        []() { QCoreApplication::exit(-1); },
        Qt::QueuedConnection);
    engine.loadFromModule("Frontend_rulliera", "Main");

    if(engine.rootObjects().isEmpty())
        return -1;

    cout << "Sono il main thread!" << endl;
    if(QSqlDatabase::isDriverAvailable("QSQLITE")){
        cout << "SQLite Disponibile" << endl;
    }

    return app.exec();
}
