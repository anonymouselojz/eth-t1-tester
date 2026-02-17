/**
 * @file testwidget.h
 * @brief Test control widget
 */

#ifndef TESTWIDGET_H
#define TESTWIDGET_H

#include <QWidget>
#include "eth_t1_wrapper.h"

class EthT1Wrapper;
class QComboBox;
class QSpinBox;
class QDoubleSpinBox;
class QPushButton;
class QLabel;
class QProgressBar;
class QCheckBox;

class TestWidget : public QWidget
{
    Q_OBJECT

public:
    explicit TestWidget(QWidget *parent = nullptr);
    void setWrapper(EthT1Wrapper *wrapper);

private slots:
    void onStartClicked();
    void onStopClicked();
    void onStatsUpdated(const EthT1Stats &stats);
    void onTestFinished();

private:
    void setupUI();
    void updateUIState(bool running);

    EthT1Wrapper *m_wrapper = nullptr;

    QComboBox *m_modeCombo = nullptr;
    QSpinBox *m_durationSpin = nullptr;
    QCheckBox *m_infiniteCheck = nullptr;
    QSpinBox *m_packetSizeSpin = nullptr;
    QDoubleSpinBox *m_rateSpin = nullptr;
    
    QPushButton *m_startBtn = nullptr;
    QPushButton *m_stopBtn = nullptr;
    
    QLabel *m_statusLabel = nullptr;
    QProgressBar *m_progressBar = nullptr;
    
    QLabel *m_txBytesLabel = nullptr;
    QLabel *m_rxBytesLabel = nullptr;
    QLabel *m_throughputLabel = nullptr;
    QLabel *m_packetsLostLabel = nullptr;
};

#endif // TESTWIDGET_H
