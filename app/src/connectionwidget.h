/**
 * @file connectionwidget.h
 * @brief Connection settings widget
 */

#ifndef CONNECTIONWIDGET_H
#define CONNECTIONWIDGET_H

#include <QWidget>

class EthT1Wrapper;
class QComboBox;
class QPushButton;
class QLabel;
class QLineEdit;

class ConnectionWidget : public QWidget
{
    Q_OBJECT

public:
    explicit ConnectionWidget(QWidget *parent = nullptr);
    void setWrapper(EthT1Wrapper *wrapper);

private slots:
    void onConnectClicked();
    void onDisconnectClicked();
    void onStateChanged(int state);
    void onRefreshDevices();

private:
    void setupUI();
    void updateDeviceList();

    EthT1Wrapper *m_wrapper = nullptr;

    QComboBox *m_speedCombo = nullptr;
    QComboBox *m_deviceCombo = nullptr;
    QPushButton *m_connectBtn = nullptr;
    QPushButton *m_disconnectBtn = nullptr;
    QPushButton *m_refreshBtn = nullptr;
    QLabel *m_statusLabel = nullptr;
};

#endif // CONNECTIONWIDGET_H
