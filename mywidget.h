#ifndef MYWIDGET_H
#define MYWIDGET_H

#include <QWidget>

/** QWidget con signal clicked emitida
 * cuando se hace click en el */
class MyWidget : public QWidget
{
    Q_OBJECT
public:
    explicit MyWidget(QWidget *parent = nullptr);

signals:
    void clicked();

protected:
    void mousePressEvent(QMouseEvent *event) override;

};

#endif // MYWIDGET_H
