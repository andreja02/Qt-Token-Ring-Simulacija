#include "MainWindow.h"
#include "NodeWindow.h"
#include <QPushButton>
#include <QVBoxLayout>
#include <QLabel>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
    QWidget *central = new QWidget(this);
    QVBoxLayout *layout = new QVBoxLayout(central);
    nodeCountSpin = new QSpinBox(); nodeCountSpin->setRange(2, 20);
    QPushButton *startBtn = new QPushButton("Pokreni mrežu");

    layout->addWidget(new QLabel("Broj čvorova:"));
    layout->addWidget(nodeCountSpin);
    layout->addWidget(startBtn);
    setCentralWidget(central);

    connect(startBtn, &QPushButton::clicked, this, &MainWindow::launchNetwork);
}



void MainWindow::launchNetwork() {
    int count = nodeCountSpin->value();
    NodeWindow *network = new NodeWindow(count);
    network->show();
    this->close();
}






