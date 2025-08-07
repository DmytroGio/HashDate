#include "mainwindow.h"
#include <QVBoxLayout>
#include <QDate>
#include <QClipboard>
#include <QApplication>
#include <QIcon>
#include <QShowEvent>

#ifdef _WIN32
#include <windows.h>
#include <dwmapi.h>
#endif

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    // Set the application window icon using Qt resources
    setWindowIcon(QIcon(":/HashDate-icon.ico"));

    // Create and set the central widget
    QWidget *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    // Modern dark theme with uniform #1d1d1d background
    setStyleSheet(
        "QMainWindow {"
        "    background-color: #1d1d1d;"
        "}"
        "QWidget {"
        "    background-color: #1d1d1d;"
        "    color: #ffffff;"
        "}"
        "QLabel {"
        "    background-color: #252525;"
        "    color: #ffffff;"
        "    font-size: 26px;"
        "    font-weight: bold;"
        "    padding: 15px;"
        "    border-radius: 10px;"
        "    border: 1px solid #0078d4;"
        "}"
        "QPushButton {"
        "    background-color: #333333;"
        "    color: #ffffff;"
        "    border: 1px solid #444444;"
        "    border-radius: 10px;"
        "    padding: 10px 20px;"
        "    font-size: 14px;"
        "    font-weight: bold;"
        "}"
        "QPushButton:hover {"
        "    background-color: #404040;"
        "    border-color: #555555;"
        "}"
        "QPushButton:pressed {"
        "    background-color: #2a2a2a;"
        "}"
        );

    // Get the current date in "yyyy-MM-dd" format
    QString currentDate = QDate::currentDate().toString("yyyy-MM-dd");

    // Create and configure the date label
    dateLabel = new QLabel(currentDate, this);
    dateLabel->setAlignment(Qt::AlignCenter);

    // Create the copy button
    copyButton = new QPushButton("Copy", this);
    connect(copyButton, &QPushButton::clicked, this, &MainWindow::copyDateToClipboard);

    // Set layout
    QVBoxLayout *layout = new QVBoxLayout;
    layout->setSpacing(15);
    layout->setContentsMargins(20, 20, 20, 20);
    layout->addWidget(dateLabel);
    layout->addWidget(copyButton);

    centralWidget->setLayout(layout);

    // Set window title and size
    setWindowTitle("HashDate");
    resize(280, 140);
}

MainWindow::~MainWindow() {}

void MainWindow::showEvent(QShowEvent *event)
{
    QMainWindow::showEvent(event);
    setDarkTitleBar();
}

void MainWindow::setDarkTitleBar()
{
#ifdef _WIN32
    HWND hwnd = reinterpret_cast<HWND>(winId());
    if (hwnd) {
        // Включаем тёмную тему для заголовочной полосы
        BOOL darkMode = TRUE;

        // Для Windows 11 и Windows 10 версии 1903+
        HRESULT hr1 = DwmSetWindowAttribute(hwnd, 20, &darkMode, sizeof(darkMode)); // DWMWA_USE_IMMERSIVE_DARK_MODE

        // Для Windows 10 версии 1809 и старше
        if (FAILED(hr1)) {
            DwmSetWindowAttribute(hwnd, 19, &darkMode, sizeof(darkMode)); // DWMWA_USE_IMMERSIVE_DARK_MODE_BEFORE_20H1
        }

        // Дополнительно: задаем цвет заголовочной полосы как #1d1d1d
        COLORREF titleBarColor = RGB(0x1d, 0x1d, 0x1d); // #1d1d1d
        DwmSetWindowAttribute(hwnd, 35, &titleBarColor, sizeof(titleBarColor)); // DWMWA_CAPTION_COLOR

        // Цвет текста заголовка (белый)
        COLORREF titleTextColor = RGB(255, 255, 255);
        DwmSetWindowAttribute(hwnd, 36, &titleTextColor, sizeof(titleTextColor)); // DWMWA_TEXT_COLOR

        // Обновляем окно
        InvalidateRect(hwnd, NULL, TRUE);
        UpdateWindow(hwnd);
    }
#endif
}

void MainWindow::copyDateToClipboard()
{
    // Prepend '## ' and copy to clipboard
    QString dateText = "## " + dateLabel->text();
    QClipboard *clipboard = QApplication::clipboard();
    clipboard->setText(dateText);
}
