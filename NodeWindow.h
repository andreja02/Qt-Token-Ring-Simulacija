#ifndef NODEWINDOW_H
#define NODEWINDOW_H

#pragma once
#include <QWidget>
#include <QVector>
#include <QTimer>
#include "node.h"

class NodeWindow : public QWidget {
    Q_OBJECT
public:
    NodeWindow(int nodeCount, QWidget *parent = nullptr);
private slots:
    void passToken();
private:
    QVector<Node*> nodes;
    int tokenIndex = 0;
    QTimer *tokenTimer;
    void highlightTokenHolder(int index);
};



#endif // NODEWINDOW_H
