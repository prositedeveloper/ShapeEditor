#include "mainwindow.h"

#include "drawingcanvas.h"

#include <QCheckBox>
#include <QDebug>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

MainWindow::MainWindow(QWidget *parent)
    : QWidget(parent)
{
    setupUi();
    refreshStatus();
    qDebug() << "[INIT] редактор готов: рисуйте ЛКМ, инструмент и цвет - на панели";
}

MainWindow::~MainWindow()
{
    qDebug() << "[DESTROY] MainWindow";
}

QString MainWindow::toolName(Tool tool)
{
    switch (tool) {
    case Tool::Line:    return QStringLiteral("линия");
    case Tool::Rect:    return QStringLiteral("прямоугольник");
    case Tool::Ellipse: return QStringLiteral("эллипс");
    }
    return {};
}

void MainWindow::setupUi()
{
    setWindowTitle(QStringLiteral("Графический редактор - QPainter"));
    resize(680, 560);

    m_rootLayout = new QVBoxLayout(this);
    m_rootLayout->setContentsMargins(12, 12, 12, 12);
    m_rootLayout->setSpacing(8);

    m_canvas = new DrawingCanvas(this);
    m_rootLayout->addWidget(m_canvas, 1);

    m_toolRow = new QHBoxLayout();
    m_lineBtn = new QPushButton(QStringLiteral("Линия"), this);
    m_rectBtn = new QPushButton(QStringLiteral("Прямоугольник"), this);
    m_ellipseBtn = new QPushButton(QStringLiteral("Эллипс"), this);

    for (QPushButton *button : {m_lineBtn, m_rectBtn, m_ellipseBtn})
        button->setCheckable(true);

    m_lineBtn->setChecked(true);
    m_toolRow->addWidget(m_lineBtn);
    m_toolRow->addWidget(m_rectBtn);
    m_toolRow->addWidget(m_ellipseBtn);
    m_toolRow->addStretch();
    m_rootLayout->addLayout(m_toolRow);

    m_colorRow = new QHBoxLayout();
    auto makeColorButton = [this](const QColor &color) {
        auto *button = new QPushButton(this);
        button->setFixedSize(36, 24);
        button->setStyleSheet(
            QStringLiteral("background-color:%1; border:1px solid #888;")
                .arg(color.name()));
        button->setToolTip(color.name());
        connect(button, &QPushButton::clicked, this,
                [this, color] { setColor(color); });
        m_colorRow->addWidget(button);
    };

    makeColorButton(Qt::black);
    makeColorButton(QColor("#e74c3c"));
    makeColorButton(QColor("#2ecc71"));
    makeColorButton(QColor("#3498db"));
    m_colorRow->addStretch();
    m_rootLayout->addLayout(m_colorRow);

    auto *miscRow = new QHBoxLayout();
    m_aaCheck = new QCheckBox(QStringLiteral("Сглаживание (Antialiasing)"), this);
    m_aaCheck->setChecked(true);
    m_clearBtn = new QPushButton(QStringLiteral("Очистить"), this);
    miscRow->addWidget(m_aaCheck);
    miscRow->addStretch();
    miscRow->addWidget(m_clearBtn);
    m_rootLayout->addLayout(miscRow);

    m_status = new QLabel(this);
    m_status->setWordWrap(true);
    m_rootLayout->addWidget(m_status);

    connect(m_lineBtn, &QPushButton::clicked, this, &MainWindow::selectLine);
    connect(m_rectBtn, &QPushButton::clicked, this, &MainWindow::selectRect);
    connect(m_ellipseBtn, &QPushButton::clicked, this, &MainWindow::selectEllipse);
    connect(m_aaCheck, &QCheckBox::toggled, this,
            &MainWindow::toggleAntialiasing);
    connect(m_clearBtn, &QPushButton::clicked, this, &MainWindow::clearCanvas);

    connect(m_canvas, &DrawingCanvas::shapesChanged, this,
            [this](int) { refreshStatus(); });
}

void MainWindow::setTool(Tool tool)
{
    m_tool = tool;
    m_canvas->setTool(tool);
    m_lineBtn->setChecked(tool == Tool::Line);
    m_rectBtn->setChecked(tool == Tool::Rect);
    m_ellipseBtn->setChecked(tool == Tool::Ellipse);
    refreshStatus();
}

void MainWindow::setColor(const QColor &color)
{
    m_color = color;
    m_canvas->setColor(color);
    refreshStatus();
}

void MainWindow::selectLine() { setTool(Tool::Line); }
void MainWindow::selectRect() { setTool(Tool::Rect); }
void MainWindow::selectEllipse() { setTool(Tool::Ellipse); }

void MainWindow::toggleAntialiasing(bool on)
{
    m_canvas->setAntialiasing(on);
    refreshStatus();
}

void MainWindow::clearCanvas()
{
    m_canvas->clear();
    refreshStatus();
}

void MainWindow::refreshStatus()
{
    if (!m_status)
        return;

    m_status->setText(
        QStringLiteral("Инструмент: %1 | Цвет: %2 | Фигур: %3 | AA: %4")
            .arg(toolName(m_tool),
                 m_color.name(),
                 QString::number(m_canvas->shapeCount()),
                 m_aaCheck->isChecked()
                     ? QStringLiteral("вкл")
                     : QStringLiteral("выкл")));
}
