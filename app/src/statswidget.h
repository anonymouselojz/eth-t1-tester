/**
 * @file statswidget.h
 * @brief Statistics display widget with charts
 */

#ifndef STATSWIDGET_H
#define STATSWIDGET_H

#include <QWidget>
#include "eth_t1_wrapper.h"

QT_BEGIN_NAMESPACE
class QChart;
class QLineSeries;
class QValueAxis;
QT_END_NAMESPACE

class EthT1Wrapper;
class QLabel;
class QTableWidget;

class StatsWidget : public QWidget
{
    Q_OBJECT

public:
    explicit StatsWidget(QWidget *parent = nullptr);
    void setWrapper(EthT1Wrapper *wrapper);

private slots:
    void onStatsUpdated(const EthT1Stats &stats);
    void onResetClicked();
    void onExportClicked();

private:
    void setupUI();
    void updateChart(double throughput);

    EthT1Wrapper *m_wrapper = nullptr;

    // Summary labels
    QLabel *m_totalTxLabel = nullptr;
    QLabel *m_totalRxLabel = nullptr;
    QLabel *m_avgThroughputLabel = nullptr;
    QLabel *m_peakThroughputLabel = nullptr;
    QLabel *m_totalPacketsLostLabel = nullptr;
    QLabel *m_testDurationLabel = nullptr;

    // Chart
    QChart *m_chart = nullptr;
    QLineSeries *m_throughputSeries = nullptr;
    QValueAxis *m_axisX = nullptr;
    QValueAxis *m_axisY = nullptr;
    
    double m_peakThroughput = 0.0;
    int m_dataPoints = 0;
};

#endif // STATSWIDGET_H
