#ifndef CANVAS_H
#define CANVAS_H
#include <QWidget>
#include <QVector>
#include <QColor>
#include <QPoint>
class QMouseEvent;
class QPaintEvent;
struct Drawing {
    int tool;
    QPoint start;
    QPoint end;
    QColor color;
};
class Canvas : public QWidget {
    Q_OBJECT
public:
    explicit Canvas(QWidget *parent = nullptr);
    void setTool(int tool);
    void setColor(const QColor &color);
    void clear();
protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
private:
    QVector<Drawing> m_drawings;
    Drawing m_current;
    bool m_drawing = false;
    int m_tool = 0;
    QColor m_color = Qt::blue;
};
#endif
