#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include <QWidget>
class Canvas;
class QComboBox;
class MainWindow : public QWidget {
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);
private:
    Canvas *m_canvas;
    QComboBox *m_tool;
};
#endif
