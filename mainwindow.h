#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QColor>
#include <QWidget>

#include "shape.h"

class DrawingCanvas;
class QLabel;
class QCheckBox;
class QPushButton;
class QHBoxLayout;
class QVBoxLayout;

class MainWindow : public QWidget
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    void selectLine();
    void selectRect();
    void selectEllipse();
    void toggleAntialiasing(bool on);
    void clearCanvas();

private:
    void setupUi();
    void setTool(Tool tool);
    void setColor(const QColor &color);
    void refreshStatus();
    static QString toolName(Tool tool);

    DrawingCanvas *m_canvas = nullptr;
    QLabel *m_status = nullptr;
    QCheckBox *m_aaCheck = nullptr;
    QPushButton *m_lineBtn = nullptr;
    QPushButton *m_rectBtn = nullptr;
    QPushButton *m_ellipseBtn = nullptr;
    QPushButton *m_clearBtn = nullptr;
    QVBoxLayout *m_rootLayout = nullptr;
    QHBoxLayout *m_toolRow = nullptr;
    QHBoxLayout *m_colorRow = nullptr;

    Tool m_tool = Tool::Line;
    QColor m_color = Qt::black;
};

#endif // MAINWINDOW_H
