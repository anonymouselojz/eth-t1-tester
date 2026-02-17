/**
 * @file mainwindow.h
 * @brief Main application window
 */

#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTabWidget>
#include "eth_t1_wrapper.h"

class ConnectionWidget;
class TestWidget;
class StatsWidget;
class LogWidget;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onConnectionStateChanged(EthT1Wrapper::State state);
    void onStatsUpdated(const EthT1Stats &stats);
    void onError(const QString &error);

private:
    void setupUI();
    void setupMenu();
    void updateWindowTitle();

    QTabWidget *m_tabWidget = nullptr;
    ConnectionWidget *m_connectionWidget = nullptr;
    TestWidget *m_testWidget = nullptr;
    StatsWidget *m_statsWidget = nullptr;
    LogWidget *m_logWidget = nullptr;

    EthT1Wrapper *m_wrapper = nullptr;
};

#endif // MAINWINDOW_H
