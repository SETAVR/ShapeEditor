#include "drawingcanvas.h"

#include <QDebug>
#include <QMouseEvent>
#include <QPainter>
#include <QPalette>

DrawingCanvas::DrawingCanvas(QWidget *parent) : QWidget(parent)
{
    setMinimumSize(480, 360);
    QPalette pal = palette();
    pal.setColor(QPalette::Window, Qt::white);
    setPalette(pal);
    setAutoFillBackground(true);
    qDebug() << "[CREATE] DrawingCanvas";
}

void DrawingCanvas::setTool(Tool tool)
{
    m_tool = tool;
    qDebug() << "[TOOL]" << static_cast<int>(tool);
}

void DrawingCanvas::setColor(const QColor &color)
{
    m_color = color;
    qDebug() << "[COLOR]" << color.name();
}

void DrawingCanvas::setAntialiasing(bool on)
{
    m_antialiasing = on;
    update();
    qDebug() << "[AA]" << on;
}

void DrawingCanvas::clear()
{
    m_shapes.clear();
    m_drawing = false;
    update();
    emit shapesChanged(0);
    qDebug() << "[CLEAR]";
}

void DrawingCanvas::paintEvent(QPaintEvent *)
{
    // Рисование выполняется только здесь, из сохранённых данных.
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, m_antialiasing);
    for (const Shape &shape : m_shapes)
        drawShape(painter, shape);
    if (m_drawing)
        drawShape(painter, m_current);
    qDebug() << "[PAINT] shapes:" << shapeCount()
             << (m_drawing ? "+ rubber-band" : "") << "| AA:" << m_antialiasing;
}

void DrawingCanvas::drawShape(QPainter &painter, const Shape &shape) const
{
    painter.setPen(QPen(shape.penColor, shape.penWidth));
    const QRect rect = QRect(shape.start, shape.end).normalized();
    switch (shape.tool) {
    case Tool::Line:
        painter.setBrush(Qt::NoBrush);
        painter.drawLine(shape.start, shape.end);
        break;
    case Tool::Rect:
        painter.setBrush(QBrush(shape.fillColor));
        painter.drawRect(rect);
        break;
    case Tool::Ellipse:
        painter.setBrush(QBrush(shape.fillColor));
        painter.drawEllipse(rect);
        break;
    }
}

void DrawingCanvas::mousePressEvent(QMouseEvent *event)
{
    if (event->button() != Qt::LeftButton) {
        QWidget::mousePressEvent(event);
        return;
    }
    m_drawing = true;
    m_current = Shape();
    m_current.tool = m_tool;
    m_current.penColor = m_color;
    m_current.fillColor = m_color;
    m_current.fillColor.setAlpha(60);
    m_current.start = event->position().toPoint();
    m_current.end = m_current.start;
    qDebug() << "[MOUSE] press" << m_current.start << "tool:" << static_cast<int>(m_tool);
    update();
}

void DrawingCanvas::mouseMoveEvent(QMouseEvent *event)
{
    if (!m_drawing) {
        QWidget::mouseMoveEvent(event);
        return;
    }
    m_current.end = event->position().toPoint();
    update();
}

void DrawingCanvas::mouseReleaseEvent(QMouseEvent *event)
{
    if (event->button() != Qt::LeftButton || !m_drawing) {
        QWidget::mouseReleaseEvent(event);
        return;
    }
    m_current.end = event->position().toPoint();
    m_shapes.append(m_current);
    m_drawing = false;
    qDebug() << "[MOUSE] release" << m_current.end << "| shapes:" << shapeCount();
    update();
    emit shapesChanged(shapeCount());
}
