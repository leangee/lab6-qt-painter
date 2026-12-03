#include "canvas.h"
#include <QPainter>
#include <QMouseEvent>
#include <QDebug>
Canvas::Canvas(QWidget *parent) : QWidget(parent) {
    setMinimumSize(420, 280);
    setAutoFillBackground(true);
    setPalette(QPalette(Qt::white));
}
void Canvas::setTool(int tool) { m_tool = tool; }
void Canvas::setColor(const QColor &color) { m_color = color; }
void Canvas::clear() { m_drawings.clear(); update(); }
void Canvas::paintEvent(QPaintEvent *) {
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);
    painter.fillRect(rect(), Qt::white);
    auto draw = [&painter](const Drawing &d) {
        painter.setPen(QPen(d.color, 3, Qt::SolidLine, Qt::RoundCap));
        if (d.tool == 0) painter.drawLine(d.start, d.end);
        else if (d.tool == 1) painter.drawRect(QRect(d.start, d.end).normalized());
        else painter.drawEllipse(QRect(d.start, d.end).normalized());
    };
    for (const Drawing &d : m_drawings) draw(d);
    if (m_drawing) draw(m_current);
}
void Canvas::mousePressEvent(QMouseEvent *event) {
    if (event->button() != Qt::LeftButton) return;
    m_current = {m_tool, event->pos(), event->pos(), m_color};
    m_drawing = true;
}
void Canvas::mouseMoveEvent(QMouseEvent *event) {
    if (!m_drawing) return;
    m_current.end = event->pos();
    update();
}
void Canvas::mouseReleaseEvent(QMouseEvent *event) {
    if (!m_drawing || event->button() != Qt::LeftButton) return;
    m_current.end = event->pos();
    m_drawings.append(m_current);
    m_drawing = false;
    update();
    qDebug() << "[PAINTER] shape added, total:" << m_drawings.size();
}
