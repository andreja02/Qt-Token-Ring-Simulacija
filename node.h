#pragma once
#include <QWidget>
#include <QUdpSocket>
#include <QLineEdit>
#include <QSpinBox>
#include <QTextEdit>
#include <QGroupBox>

class Node : public QGroupBox {
    Q_OBJECT
public:
    Node(int id, quint16 port, QWidget *parent = nullptr);
    void receiveToken();
    void setHasToken(bool hasToken);
private slots:
    void readPendingDatagrams();
private:
    int nodeId;
    quint16 localPort;
    QLineEdit *msgInput;
    QSpinBox *targetInput;
    QTextEdit *log;
    QString pendingMessage;
    int targetId;
    QUdpSocket *socket;
    void sendMessage();
};




