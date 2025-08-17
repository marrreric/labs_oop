#include "communicator.h"
#include "qjsondocument.h"
#include "qjsonobject.h"


void Communicator::yes() {
    if (readyToRecieve) {
        connect(this, &QUdpSocket::readyRead, this, &Communicator::recieve);
    }
}

Communicator::Communicator(CommParams& pars, QWidget* parent) {
    par = pars;
    readyToRecieve = bind(par.senderHost, par.senderPort,
                          QAbstractSocket::DontShareAddress | QAbstractSocket::ReuseAddressHint);
    if (readyToRecieve) connect(this, QUdpSocket::readyRead, this, Communicator::recieve);
    yes();
}


bool Communicator::isReady() {
    return readyToRecieve;
}

void Communicator::send(QByteArray data) {
    if (readyToRecieve) {
        QJsonDocument doc = QJsonDocument::fromJson(data);
        if (doc.object()["type"].toInt() == 1) {
        }
        writeDatagram(data, par.recieverHost, par.recieverPort);
    }
}

void Communicator::recieve() {
    if (hasPendingDatagrams()) {
        quint64 size = pendingDatagramSize();
        QByteArray msg(size, '\0');
        readDatagram(msg.data(), size);
        emit recieved(msg);
    }
}
