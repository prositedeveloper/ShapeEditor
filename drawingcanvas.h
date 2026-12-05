#ifndef DRAWINGCANVAS_H
#define DRAWINGCANVAS_H

#include <QList>
#include <QWidget>

#include "shape.h"

class QMouseEvent;
class QPaintEvent;
class QPainter;

class DrawingCanvas : public QWidget
{
    Q_OBJECT

public:
    explicit DrawingCanvas(QWidget *parent = nullptr);

    void setTool(Tool tool);
    Tool tool() const { return m_tool; }

    void setColor(const QColor &color);
    QColor color() const { return m_color; }

    void setAntialiasing(bool on);
    bool antialiasing() const { return m_antialiasing; }

    void clear();
    int shapeCount() const { return m_shapes.size(); }

signals:
    void shapesChanged(int count);

protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;

private:
    void drawShape(QPainter &painter, const Shape &shape) const;

    QList<Shape> m_shapes;
    Shape m_current;
    bool m_drawing = false;
    Tool m_tool = Tool::Line;
    QColor m_color = Qt::black;
    bool m_antialiasing = true;
};

#endif // DRAWINGCANVAS_H
