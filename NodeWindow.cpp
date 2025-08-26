#include "NodeWindow.h"
#include <QtMath>
#include <QVBoxLayout>
NodeWindow::NodeWindow(int nodeCount, QWidget *parent) : QWidget(parent) {
    QGridLayout *layout = new QGridLayout(this);
    int columns = 3;
    for (int i = 0; i < nodeCount; ++i) {
        Node *node = new Node(i, 5000 + i);
        nodes.append(node);
        int row = i / columns;
        int col = i % columns;
        layout->addWidget(node, row, col);
    }

    tokenTimer = new QTimer(this);
    connect(tokenTimer, &QTimer::timeout, this, &NodeWindow::passToken);
    tokenTimer->start(2000);
    highlightTokenHolder(tokenIndex);
}


void NodeWindow::passToken() {
    nodes[tokenIndex]->receiveToken();
    tokenIndex = (tokenIndex + 1) % nodes.size();
    highlightTokenHolder(tokenIndex);
}

void NodeWindow::highlightTokenHolder(int index) {
    for (int i = 0; i < nodes.size(); ++i) {
        nodes[i]->setHasToken(i == index);
    }
}
