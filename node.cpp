#include "node.h"
#include <QVBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QHostAddress>

Node::Node(int id, quint16 port, QWidget *parent) : QGroupBox(QString("Čvor %1").arg(id), parent),
    nodeId(id), localPort(port) {

    QVBoxLayout *layout = new QVBoxLayout(this);
    msgInput = new QLineEdit();
    targetInput = new QSpinBox(); targetInput->setRange(0, 4);
    QPushButton *sendBtn = new QPushButton("Dodaj poruku");
    log = new QTextEdit(); log->setReadOnly(true);

    layout->addWidget(new QLabel("Poruka:")); layout->addWidget(msgInput);
    layout->addWidget(new QLabel("Cilj:")); layout->addWidget(targetInput);
    layout->addWidget(sendBtn); layout->addWidget(log);

    connect(sendBtn, &QPushButton::clicked, [=]() {
        pendingMessage = msgInput->text();
        targetId = targetInput->value();
        msgInput->clear();
        log->append("Poruka dodata u red.");
    });

    socket = new QUdpSocket(this);
    socket->bind(localPort);
    connect(socket, &QUdpSocket::readyRead, this, &Node::readPendingDatagrams);
}

void Node::receiveToken() {
    if (!pendingMessage.isEmpty()) {
        sendMessage();
        log->append(QString("Šaljem poruku čvoru %1: %2").arg(targetId).arg(pendingMessage));
        pendingMessage.clear();
    } else {
        log->append("Token primljen, nema poruke.");
    }
}

void Node::sendMessage() {
    QByteArray datagram = QString("MSG:%1:%2:%3")
    .arg(nodeId).arg(targetId).arg(pendingMessage).toUtf8();
    quint16 targetPort = 5000 + targetId;
    socket->writeDatagram(datagram, QHostAddress("127.0.0.1"), targetPort);
}

void Node::readPendingDatagrams() {
    while (socket->hasPendingDatagrams()) {
        QByteArray datagram;
        datagram.resize(int(socket->pendingDatagramSize()));
        socket->readDatagram(datagram.data(), datagram.size());

        QString msg(datagram);
        if (msg.startsWith("MSG:")) {
            QStringList parts = msg.split(":");
            int sender = parts[1].toInt();
            QString content = parts[3];
            log->append(QString("Primljena poruka od čvora %1: %2").arg(sender).arg(content));
        }
    }
}

void Node::setHasToken(bool hasToken) {
    QString style = hasToken ? "QGroupBox { border: 2px solid green; }"
                             : "QGroupBox { border: 1px solid gray; }";
    setStyleSheet(style);
}



