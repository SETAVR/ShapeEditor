#include "mainwindow.h"
#include "drawingcanvas.h"

#include <QCheckBox>
#include <QDebug>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

MainWindow::MainWindow(QWidget *parent) : QWidget(parent)
{
    setWindowTitle(QStringLiteral("Графический редактор — QPainter"));
    resize(680, 560);
    auto *root = new QVBoxLayout(this);
    root->setContentsMargins(12, 12, 12, 12);
    root->setSpacing(8);

    m_canvas = new DrawingCanvas(this);
    m_canvas->setObjectName("canvas");
    root->addWidget(m_canvas, 1);

    auto *tools = new QHBoxLayout;
    m_lineBtn = new QPushButton(QStringLiteral("Линия"), this);
    m_rectBtn = new QPushButton(QStringLiteral("Прямоугольник"), this);
    m_ellipseBtn = new QPushButton(QStringLiteral("Эллипс"), this);
    m_lineBtn->setObjectName("lineButton");
    m_rectBtn->setObjectName("rectButton");
    m_ellipseBtn->setObjectName("ellipseButton");
    for (auto *button : {m_lineBtn, m_rectBtn, m_ellipseBtn}) {
        button->setCheckable(true);
        tools->addWidget(button);
    }
    m_lineBtn->setChecked(true);
    tools->addStretch();
    root->addLayout(tools);

    auto *colors = new QHBoxLayout;
    for (const QColor &color : {QColor(Qt::black), QColor("#e74c3c"),
                               QColor("#2ecc71"), QColor("#3498db")}) {
        auto *button = new QPushButton(this);
        button->setFixedSize(36, 24);
        button->setObjectName("color_" + color.name().mid(1));
        button->setToolTip(color.name());
        button->setStyleSheet(QStringLiteral("background-color:%1; border:1px solid #888;")
                              .arg(color.name()));
        connect(button, &QPushButton::clicked, this, [this, color] { setColor(color); });
        colors->addWidget(button);
    }
    colors->addStretch();
    root->addLayout(colors);

    auto *misc = new QHBoxLayout;
    m_aaCheck = new QCheckBox(QStringLiteral("Сглаживание (Antialiasing)"), this);
    m_aaCheck->setObjectName("aaCheck");
    m_aaCheck->setChecked(true);
    auto *clearButton = new QPushButton(QStringLiteral("Очистить"), this);
    clearButton->setObjectName("clearButton");
    misc->addWidget(m_aaCheck);
    misc->addStretch();
    misc->addWidget(clearButton);
    root->addLayout(misc);

    m_status = new QLabel(this);
    m_status->setObjectName("statusLabel");
    m_status->setWordWrap(true);
    root->addWidget(m_status);

    connect(m_lineBtn, &QPushButton::clicked, this, &MainWindow::selectLine);
    connect(m_rectBtn, &QPushButton::clicked, this, &MainWindow::selectRect);
    connect(m_ellipseBtn, &QPushButton::clicked, this, &MainWindow::selectEllipse);
    connect(m_aaCheck, &QCheckBox::toggled, this, &MainWindow::toggleAntialiasing);
    connect(clearButton, &QPushButton::clicked, this, &MainWindow::clearCanvas);
    connect(m_canvas, &DrawingCanvas::shapesChanged, this, [this](int) { refreshStatus(); });
    refreshStatus();
    qDebug() << "[INIT] ShapeEditor ready";
}

MainWindow::~MainWindow()
{
    qDebug() << "[DESTROY] MainWindow";
}

QString MainWindow::toolName(Tool tool)
{
    switch (tool) {
    case Tool::Line: return QStringLiteral("линия");
    case Tool::Rect: return QStringLiteral("прямоугольник");
    case Tool::Ellipse: return QStringLiteral("эллипс");
    }
    return {};
}

void MainWindow::setTool(Tool tool)
{
    m_canvas->setTool(tool);
    m_lineBtn->setChecked(tool == Tool::Line);
    m_rectBtn->setChecked(tool == Tool::Rect);
    m_ellipseBtn->setChecked(tool == Tool::Ellipse);
    refreshStatus();
}

void MainWindow::setColor(const QColor &color)
{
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
}

void MainWindow::refreshStatus()
{
    m_status->setText(QStringLiteral("Инструмент: %1 | Цвет: %2 | Фигур: %3 | AA: %4")
        .arg(toolName(m_canvas->tool()), m_canvas->color().name(),
             QString::number(m_canvas->shapeCount()),
             m_canvas->antialiasing() ? QStringLiteral("вкл") : QStringLiteral("выкл")));
}
