#include "mainwindow.h"
#include "canvas.h"
#include <QComboBox>
#include <QPushButton>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QColorDialog>
MainWindow::MainWindow(QWidget *parent) : QWidget(parent) {
    setWindowTitle("Рисование — QPainter");
    resize(680, 480);
    auto *root = new QVBoxLayout(this);
    auto *bar = new QHBoxLayout;
    m_tool = new QComboBox(this);
    m_tool->addItems({"Линия", "Прямоугольник", "Эллипс"});
    auto *color = new QPushButton("Цвет", this);
    auto *clear = new QPushButton("Очистить", this);
    bar->addWidget(m_tool); bar->addWidget(color); bar->addWidget(clear);
    bar->addStretch();
    root->addLayout(bar);
    m_canvas = new Canvas(this);
    root->addWidget(m_canvas, 1);
    connect(m_tool, qOverload<int>(&QComboBox::currentIndexChanged),
            m_canvas, &Canvas::setTool);
    connect(color, &QPushButton::clicked, this, [this] {
        const QColor c = QColorDialog::getColor(Qt::blue, this, "Выберите цвет");
        if (c.isValid()) m_canvas->setColor(c);
    });
    connect(clear, &QPushButton::clicked, m_canvas, &Canvas::clear);
}
