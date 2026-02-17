/**
 * @file testwidget.cpp
 * @brief Test widget implementation
 */

#include "testwidget.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QLabel>
#include <QComboBox>
#include <QSpinBox>
#include <QDoubleSpinBox>
#include <QPushButton>
#include <QGroupBox>
#include <QProgressBar>
#include <QCheckBox>
#include <QTimer>

TestWidget::TestWidget(QWidget *parent)
    : QWidget(parent)
{
    setupUI();
    updateUIState(false);
}

void TestWidget::setWrapper(EthT1Wrapper *wrapper)
{
    m_wrapper = wrapper;
    if (m_wrapper) {
        connect(m_wrapper, &EthT1Wrapper::statsUpdated,
                this, &TestWidget::onStatsUpdated);
    }
}

void TestWidget::setupUI()
{
    auto *mainLayout = new QVBoxLayout(this);

    // Test settings group
    auto *settingsGroup = new QGroupBox(tr("Test Settings"), this);
    auto *settingsLayout = new QGridLayout(settingsGroup);

    // Test mode
    settingsLayout->addWidget(new QLabel(tr("Mode:"), this), 0, 0);
    m_modeCombo = new QComboBox(this);
    m_modeCombo->addItem(tr("TX Only"), EthT1Wrapper::TxOnly);
    m_modeCombo->addItem(tr("RX Only"), EthT1Wrapper::RxOnly);
    m_modeCombo->addItem(tr("Bidirectional"), EthT1Wrapper::Bidirectional);
    settingsLayout->addWidget(m_modeCombo, 0, 1);

    // Duration
    settingsLayout->addWidget(new QLabel(tr("Duration:"), this), 1, 0);
    auto *durationLayout = new QHBoxLayout();
    m_durationSpin = new QSpinBox(this);
    m_durationSpin->setRange(1, 3600);
    m_durationSpin->setValue(10);
    m_durationSpin->setSuffix(tr(" s"));
    durationLayout->addWidget(m_durationSpin);
    
    m_infiniteCheck = new QCheckBox(tr("Infinite"), this);
    connect(m_infiniteCheck, &QCheckBox::toggled, [this](bool checked) {
        m_durationSpin->setEnabled(!checked);
    });
    durationLayout->addWidget(m_infiniteCheck);
    durationLayout->addStretch();
    settingsLayout->addLayout(durationLayout, 1, 1);

    // Packet size
    settingsLayout->addWidget(new QLabel(tr("Packet Size:"), this), 2, 0);
    m_packetSizeSpin = new QSpinBox(this);
    m_packetSizeSpin->setRange(64, 9000);
    m_packetSizeSpin->setValue(1500);
    m_packetSizeSpin->setSuffix(tr(" bytes"));
    settingsLayout->addWidget(m_packetSizeSpin, 2, 1);

    // Rate limit
    settingsLayout->addWidget(new QLabel(tr("Rate Limit:"), this), 3, 0);
    m_rateSpin = new QDoubleSpinBox(this);
    m_rateSpin->setRange(0, 10000);
    m_rateSpin->setValue(0);
    m_rateSpin->setSuffix(tr(" Mbps (0 = unlimited)"));
    m_rateSpin->setDecimals(1);
    settingsLayout->addWidget(m_rateSpin, 3, 1);

    mainLayout->addWidget(settingsGroup);

    // Control buttons
    auto *buttonLayout = new QHBoxLayout();
    m_startBtn = new QPushButton(tr("&Start Test"), this);
    m_startBtn->setStyleSheet("QPushButton { background-color: green; color: white; font-weight: bold; }");
    connect(m_startBtn, &QPushButton::clicked, this, &TestWidget::onStartClicked);
    buttonLayout->addWidget(m_startBtn);

    m_stopBtn = new QPushButton(tr("&Stop Test"), this);
    m_stopBtn->setStyleSheet("QPushButton { background-color: red; color: white; font-weight: bold; }");
    connect(m_stopBtn, &QPushButton::clicked, this, &TestWidget::onStopClicked);
    buttonLayout->addWidget(m_stopBtn);

    buttonLayout->addStretch();
    mainLayout->addLayout(buttonLayout);

    // Progress
    auto *progressGroup = new QGroupBox(tr("Progress"), this);
    auto *progressLayout = new QVBoxLayout(progressGroup);
    m_statusLabel = new QLabel(tr("Ready"), this);
    progressLayout->addWidget(m_statusLabel);
    m_progressBar = new QProgressBar(this);
    m_progressBar->setRange(0, 100);
    m_progressBar->setValue(0);
    progressLayout->addWidget(m_progressBar);
    mainLayout->addWidget(progressGroup);

    // Real-time stats
    auto *statsGroup = new QGroupBox(tr("Real-time Statistics"), this);
    auto *statsLayout = new QGridLayout(statsGroup);

    statsLayout->addWidget(new QLabel(tr("TX Bytes:"), this), 0, 0);
    m_txBytesLabel = new QLabel("0", this);
    statsLayout->addWidget(m_txBytesLabel, 0, 1);

    statsLayout->addWidget(new QLabel(tr("RX Bytes:"), this), 1, 0);
    m_rxBytesLabel = new QLabel("0", this);
    statsLayout->addWidget(m_rxBytesLabel, 1, 1);

    statsLayout->addWidget(new QLabel(tr("Throughput:"), this), 2, 0);
    m_throughputLabel = new QLabel("0.00 Mbps", this);
    m_throughputLabel->setStyleSheet("QLabel { color: blue; font-weight: bold; font-size: 14px; }");
    statsLayout->addWidget(m_throughputLabel, 2, 1);

    statsLayout->addWidget(new QLabel(tr("Packets Lost:"), this), 3, 0);
    m_packetsLostLabel = new QLabel("0", this);
    statsLayout->addWidget(m_packetsLostLabel, 3, 1);

    mainLayout->addWidget(statsGroup);
    mainLayout->addStretch();
}

void TestWidget::updateUIState(bool running)
{
    m_startBtn->setEnabled(!running);
    m_stopBtn->setEnabled(running);
    m_modeCombo->setEnabled(!running);
    m_durationSpin->setEnabled(!running && !m_infiniteCheck->isChecked());
    m_infiniteCheck->setEnabled(!running);
    m_packetSizeSpin->setEnabled(!running);
    m_rateSpin->setEnabled(!running);
}

void TestWidget::onStartClicked()
{
    if (!m_wrapper) return;

    auto mode = static_cast<EthT1Wrapper::TestMode>(m_modeCombo->currentData().toInt());
    quint64 durationMs = m_infiniteCheck->isChecked() ? 0 : m_durationSpin->value() * 1000;
    size_t packetSize = static_cast<size_t>(m_packetSizeSpin->value());
    double rateMbps = m_rateSpin->value();

    if (m_wrapper->startTest(mode, durationMs, packetSize, rateMbps)) {
        updateUIState(true);
        m_statusLabel->setText(tr("Running..."));
        m_progressBar->setValue(0);
    }
}

void TestWidget::onStopClicked()
{
    if (!m_wrapper) return;
    m_wrapper->stopTest();
}

void TestWidget::onStatsUpdated(const EthT1Stats &stats)
{
    m_txBytesLabel->setText(QString::number(stats.bytesSent));
    m_rxBytesLabel->setText(QString::number(stats.bytesReceived));
    m_throughputLabel->setText(QString::number(stats.throughputMbps, 'f', 2) + " Mbps");
    m_packetsLostLabel->setText(QString::number(stats.packetsLost));

    // Update progress bar
    if (!m_infiniteCheck->isChecked() && m_durationSpin->value() > 0) {
        int progress = static_cast<int>((stats.testDurationMs * 100) / (m_durationSpin->value() * 1000));
        m_progressBar->setValue(qMin(progress, 100));
    }

    if (!m_wrapper->isTestRunning()) {
        onTestFinished();
    }
}

void TestWidget::onTestFinished()
{
    updateUIState(false);
    m_statusLabel->setText(tr("Finished"));
    m_progressBar->setValue(100);
}
