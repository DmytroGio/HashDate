#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QLabel>
#include <QPushButton>

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

protected:
    void showEvent(QShowEvent *event) override;

private slots:
    void copyDateToClipboard();

private:
    void setDarkTitleBar();
    QLabel *dateLabel;
    QPushButton *copyButton;
};

#endif // MAINWINDOW_H
