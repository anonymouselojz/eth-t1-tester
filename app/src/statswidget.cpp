/**
 * @file statswidget.cpp
 * @brief Statistics widget implementation
 */

#include "statswidget.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QLabel>
#include <QPushButton>
#include <QGroupBox>
#include <QFileDialog>
#include <QMessageBox>
#include <QDateTime>

#include <QtCharts/QChart>
#include <QtCharts/QLineSeries>
#include <QtCharts/QValueAxis>
#include <QtCharts/QChartView>

QT_USE_NAMESPACE

StatsWidget::StatsWidget(QWidget *parent)
    : QWidget(parent)
{
    setupUI();
}

void StatsWidget::setWrapper(EthT1Wrapper *wrapper)
{
    m_wrapper = wrapper;
    if (m_wrapper) {
        connect(m_wrapper, &EthT1Wrapper::statsUpdated,
                this, &StatsWidget::onStatsUpdated);
    }
}

void StatsWidget::setupUI()
{
    auto *mainLayout = new QVBoxLayout(this);

    // Summary group
    auto *summaryGroup = new QGroupBox(tr("Test Summary"), this);
    auto *summaryLayout = new QGridLayout(summaryGroup);

    summaryLayout->addWidget(new QLabel(tr("Total TX:"), this), 0, 0);
    m_totalTxLabel = new QLabel("0 bytes", this);
    summaryLayout->addWidget(m_totalTxLabel, 0, 1);

    summaryLayout->addWidget(new QLabel(tr("Total RX:"), this), 0, 2);
    m_totalRxLabel = new QLabel("0 bytes", this);
    summaryLayout->addWidget(m_totalRxLabel, 0, 3);

    summaryLayout->addWidget(new QLabel(tr("Avg Throughput:"), this), 1, 0);
    m_avgThroughputLabel = new QLabel("0.00 Mbps", this);
    summaryLayout->addWidget(m_avgThroughputLabel, 1, 1);

    summaryLayout->addWidget(new QLabel(tr("Peak Throughput:"), this), 1, 2);
    m_peakThroughputLabel = new QLabel("0.00 Mbps", this);
    summaryLayout->addWidget(m_peakThroughputLabel, 1, 3);

    summaryLayout->addWidget(new QLabel(tr("Packets Lost:"), this), 2, 0);
    m_totalPacketsLostLabel = new QLabel("0", this);
    summaryLayout->addWidget(m_totalPacketsLostLabel, 2, 1);

    summaryLayout->addWidget(new QLabel(tr("Test Duration:"), this), 2, 2);
    m_testDurationLabel = new QLabel("0 s", this);
    summaryLayout->addWidget(m_testDurationLabel, 2, 3);

    mainLayout->addWidget(summaryGroup);

    // Chart
    auto *chartGroup = new QGroupBox(tr("Throughput History"), this);
    auto *chartLayout = new QVBoxLayout(chartGroup);

    m_chart = new QChart();
    m_chart->setTitle(tr("Throughput over Time"));
    m_chart->setAnimationOptions(QChart::NoAnimation);

    m_throughputSeries = new QLineSeries();
    m_throughputSeries->setName(tr("Throughput (Mbps)"));
    m_chart->addSeries(m_throughputSeries);

    m_axisX = new QValueAxis();
    m_axisX->setTitleText(tr("Time (s)"));
    m_axisX->setRange(0, 60);
    m_chart->addAxis(m_axisX, Qt::AlignBottom);
    m_throughputSeries->attachAxis(m_axisX);

    m_axisY = new QValueAxis();
    m_axisY->setTitleText(tr("Throughput (Mbps)"));
    m_axisY->setRange(0, 100);
    m_chart->addAxis(m_axisY, Qt::AlignLeft);
    m_throughputSeries->attachAxis(m_axisY);

    auto *chartView = new QChartView(m_chart);
    chartView->setRenderHint(QPainter::Antialiasing);
    chartLayout->addWidget(chartView);

    mainLayout->addWidget(chartGroup, 1);

    // Buttons
    auto *buttonLayout = new QHBoxLayout();
    auto *resetBtn = new QPushButton(tr("&Reset Statistics"), this);
    connect(resetBtn, &QPushButton::clicked, this, &StatsWidget::onResetClicked);
    buttonLayout->addWidget(resetBtn);

    auto *exportBtn = new QPushButton(tr("&Export Results"), this);
    connect(exportBtn, &QPushButton::clicked, this, &StatsWidget::onExportClicked);
    buttonLayout->addWidget(exportBtn);

    buttonLayout->addStretch();
    mainLayout->addLayout(buttonLayout);
}

void StatsWidget::onStatsUpdated(const EthT1Stats &stats)
{
    // Format bytes
    auto formatBytes = [](quint64 bytes) -> QString {
        if (bytes < 1024) return QString("%1 bytes").arg(bytes);
        if (bytes < 1024 * 1024) return QString("%1 KB").arg(bytes / 1024.0, 0, 'f', 2);
        if (bytes < 1024 * 1024 * 1024) return QString("%1 MB").arg(bytes / (1024.0 * 1024.0), 0, 'f', 2);
        return QString("%1 GB").arg(bytes / (1024.0 * 1024.0 * 1024.0), 0, 'f', 2);
    };

    m_totalTxLabel->setText(formatBytes(stats.bytesSent));
    m_totalRxLabel->setText(formatBytes(stats.bytesReceived));
    m_totalPacketsLostLabel->setText(QString::number(stats.packetsLost));
    m_testDurationLabel->setText(QString("%1 s").arg(stats.testDurationMs / 1000.0, 0, 'f', 1));

    // Calculate average throughput
    if (stats.testDurationMs > 0) {
        quint64 totalBytes = stats.bytesSent + stats.bytesReceived;
        double avgMbps = (totalBytes * 8.0) / (stats.testDurationMs / 1000.0) / 1000000.0;
        m_avgThroughputLabel->setText(QString("%1 Mbps").arg(avgMbps, 0, 'f', 2));
    }

    // Update peak throughput
    if (stats.throughputMbps > m_peakThroughput) {
        m_peakThroughput = stats.throughputMbps;
        m_peakThroughputLabel->setText(QString("%1 Mbps").arg(m_peakThroughput, 0, 'f', 2));
    }

    // Update chart
    updateChart(stats.throughputMbps);
}

void StatsWidget::updateChart(double throughput)
{
    qreal timeSec = m_dataPoints * 0.1; // 100ms intervals
    m_throughputSeries->append(timeSec, throughput);
    m_dataPoints++;

    // Auto-scale axes
    if (timeSec > m_axisX->max()) {
        m_axisX->setMax(timeSec + 10);
    }
    if (throughput > m_axisY->max()) {
        m_axisY->setMax(throughput * 1.2);
    }

    // Keep only last 600 points (60 seconds)
    if (m_throughputSeries->count() > 600) {
        m_throughputSeries->remove(0);
    }
}

void StatsWidget::onResetClicked()
{
    if (m_wrapper) {
        m_wrapper->resetStats();
    }
    m_peakThroughput = 0.0;
    m_dataPoints = 0;
    m_throughputSeries->clear();
    m_axisX->setRange(0, 60);
    m_axisY->setRange(0, 100);

    m_totalTxLabel->setText("0 bytes");
    m_totalRxLabel->setText("0 bytes");
    m_avgThroughputLabel->setText("0.00 Mbps");
    m_peakThroughputLabel->setText("0.00 Mbps");
    m_totalPacketsLostLabel->setText("0");
    m_testDurationLabel->setText("0 s");
}

void StatsWidget::onExportClicked()
{
    if (!m_wrapper) return;

    QString fileName = QFileDialog::getSaveFileName(this, tr("Export Results"),
        QString("eth-t1-results-%1.csv").arg(QDateTime::currentDateTime().toString("yyyyMMdd-hhmmss")),
        tr("CSV Files (*.csv);;All Files (*)"));

    if (fileName.isEmpty()) return;

    // TODO: Implement CSV export
    QMessageBox::information(this, tr("Export"), tr("Export functionality coming soon!"));
}
