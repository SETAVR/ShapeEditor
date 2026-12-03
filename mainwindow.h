#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QWidget>
#include "shape.h"

class DrawingCanvas;
class QLabel;
class QCheckBox;
class QPushButton;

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
    void setTool(Tool tool);
    void setColor(const QColor &color);
    void refreshStatus();
    static QString toolName(Tool tool);
    DrawingCanvas *m_canvas;
    QLabel *m_status;
    QCheckBox *m_aaCheck;
    QPushButton *m_lineBtn;
    QPushButton *m_rectBtn;
    QPushButton *m_ellipseBtn;
};

#endif
