/**
 * @file connectionwidget.cpp
 * @brief Connection widget implementation
 */

#include "connectionwidget.h"
#include "eth_t1_wrapper.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QLabel>
#include <QComboBox>
#include <QPushButton>
#include <QGroupBox>

ConnectionWidget::ConnectionWidget(QWidget *parent)
    : QWidget(parent)
{
    setupUI();
    updateDeviceList();
}

void ConnectionWidget::setWrapper(EthT1Wrapper *wrapper)
{
    m_wrapper = wrapper;
    if (m_wrapper) {
        connect(m_wrapper, &EthT1Wrapper::stateChanged,
                this, &ConnectionWidget::onStateChanged);
    }
}

void ConnectionWidget::setupUI()
{
    auto *mainLayout = new QVBoxLayout(this);

    // Connection settings group
    auto *settingsGroup = new QGroupBox(tr("Connection Settings"), this);
    auto *settingsLayout = new QGridLayout(settingsGroup);

    // Speed selection
    settingsLayout->addWidget(new QLabel(tr("Speed:"), this), 0, 0);
    m_speedCombo = new QComboBox(this);
    m_speedCombo->addItem(tr("100BASE-T1 (100 Mbps)"), EthT1Wrapper::Speed100);
    m_speedCombo->addItem(tr("1000BASE-T1 (1 Gbps)"), EthT1Wrapper::Speed1000);
    settingsLayout->addWidget(m_speedCombo, 0, 1);

    // Device selection
    settingsLayout->addWidget(new QLabel(tr("Device:"), this), 1, 0);
    auto *deviceLayout = new QHBoxLayout();
    m_deviceCombo = new QComboBox(this);
    m_deviceCombo->setEditable(true);
    m_deviceCombo->addItem(tr("Default"), QString());
    deviceLayout->addWidget(m_deviceCombo);
    
    m_refreshBtn = new QPushButton(tr("Refresh"), this);
    connect(m_refreshBtn, &QPushButton::clicked, this, &ConnectionWidget::onRefreshDevices);
    deviceLayout->addWidget(m_refreshBtn);
    settingsLayout->addLayout(deviceLayout, 1, 1);

    mainLayout->addWidget(settingsGroup);

    // Control buttons
    auto *buttonLayout = new QHBoxLayout();
    m_connectBtn = new QPushButton(tr("&Connect"), this);
    m_connectBtn->setDefault(true);
    connect(m_connectBtn, &QPushButton::clicked, this, &ConnectionWidget::onConnectClicked);
    buttonLayout->addWidget(m_connectBtn);

    m_disconnectBtn = new QPushButton(tr("&Disconnect"), this);
    m_disconnectBtn->setEnabled(false);
    connect(m_disconnectBtn, &QPushButton::clicked, this, &ConnectionWidget::onDisconnectClicked);
    buttonLayout->addWidget(m_disconnectBtn);

    buttonLayout->addStretch();
    mainLayout->addLayout(buttonLayout);

    // Status
    auto *statusGroup = new QGroupBox(tr("Status"), this);
    auto *statusLayout = new QVBoxLayout(statusGroup);
    m_statusLabel = new QLabel(tr("Disconnected"), this);
    m_statusLabel->setStyleSheet("QLabel { color: red; font-weight: bold; }");
    statusLayout->addWidget(m_statusLabel);
    mainLayout->addWidget(statusGroup);

    mainLayout->addStretch();
}

void ConnectionWidget::updateDeviceList()
{
    // TODO: Enumerate available devices
    // For now, just add some placeholders
    QString current = m_deviceCombo->currentText();
    m_deviceCombo->clear();
    m_deviceCombo->addItem(tr("Default (Auto-detect)"), QString());
    m_deviceCombo->addItem("PCAN-USB Pro", "pcan0");
    m_deviceCombo->addItem("SocketCAN can0", "can0");
    m_deviceCombo->addItem("SLCAN /dev/ttyUSB0", "/dev/ttyUSB0");
    m_deviceCombo->setEditText(current);
}

void ConnectionWidget::onConnectClicked()
{
    if (!m_wrapper) return;

    QString device = m_deviceCombo->currentData().toString();
    if (m_wrapper->connectDevice(device)) {
        m_connectBtn->setEnabled(false);
        m_disconnectBtn->setEnabled(true);
        m_speedCombo->setEnabled(false);
        m_deviceCombo->setEnabled(false);
        m_refreshBtn->setEnabled(false);
    }
}

void ConnectionWidget::onDisconnectClicked()
{
    if (!m_wrapper) return;

    m_wrapper->disconnectDevice();
    m_connectBtn->setEnabled(true);
    m_disconnectBtn->setEnabled(false);
    m_speedCombo->setEnabled(true);
    m_deviceCombo->setEnabled(true);
    m_refreshBtn->setEnabled(true);
}

void ConnectionWidget::onStateChanged(int state)
{
    switch (state) {
        case EthT1Wrapper::Disconnected:
            m_statusLabel->setText(tr("Disconnected"));
            m_statusLabel->setStyleSheet("QLabel { color: red; font-weight: bold; }");
            m_connectBtn->setEnabled(true);
            m_disconnectBtn->setEnabled(false);
            break;
        case EthT1Wrapper::Connecting:
            m_statusLabel->setText(tr("Connecting..."));
            m_statusLabel->setStyleSheet("QLabel { color: orange; font-weight: bold; }");
            break;
        case EthT1Wrapper::Connected:
            m_statusLabel->setText(tr("Connected"));
            m_statusLabel->setStyleSheet("QLabel { color: green; font-weight: bold; }");
            break;
        case EthT1Wrapper::Error:
            m_statusLabel->setText(tr("Error"));
            m_statusLabel->setStyleSheet("QLabel { color: red; font-weight: bold; }");
            m_connectBtn->setEnabled(true);
            m_disconnectBtn->setEnabled(false);
            break;
    }
}

void ConnectionWidget::onRefreshDevices()
{
    updateDeviceList();
}
