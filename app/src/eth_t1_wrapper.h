/**
 * @file eth_t1_wrapper.h
 * @brief C++ wrapper for ETH-T1 C API
 */

#ifndef ETH_T1_WRAPPER_H
#define ETH_T1_WRAPPER_H

#include <QObject>
#include <QByteArray>
#include <QString>
#include "eth_t1_api.h"

struct EthT1Stats {
    quint64 bytesSent = 0;
    quint64 bytesReceived = 0;
    quint64 packetsSent = 0;
    quint64 packetsReceived = 0;
    quint64 packetsLost = 0;
    quint64 errors = 0;
    double throughputMbps = 0.0;
    double latencyMs = 0.0;
    quint64 testDurationMs = 0;
    
    static EthT1Stats fromC(const eth_t1_stats_t* stats);
};

class EthT1Wrapper : public QObject
{
    Q_OBJECT

public:
    enum Speed {
        Speed100 = ETH_T1_SPEED_100,
        Speed1000 = ETH_T1_SPEED_1000
    };
    Q_ENUM(Speed)

    enum State {
        Disconnected = ETH_T1_STATE_DISCONNECTED,
        Connecting = ETH_T1_STATE_CONNECTING,
        Connected = ETH_T1_STATE_CONNECTED,
        Error = ETH_T1_STATE_ERROR
    };
    Q_ENUM(State)

    enum TestMode {
        TxOnly = ETH_T1_TEST_TX_ONLY,
        RxOnly = ETH_T1_TEST_RX_ONLY,
        Bidirectional = ETH_T1_TEST_BIDIR
    };
    Q_ENUM(TestMode)

    explicit EthT1Wrapper(Speed speed, QObject *parent = nullptr);
    ~EthT1Wrapper();

    static bool initialize();
    static void cleanup();
    static QString version();
    static QString errorString(int error);

    bool connectDevice(const QString &device = QString());
    void disconnectDevice();
    bool isConnected() const;
    State state() const;
    Speed speed() const;

    bool send(const QByteArray &data);
    
    bool startTest(TestMode mode, quint64 durationMs = 0, 
                   size_t packetSize = 1500, double rateMbps = 0);
    void stopTest();
    bool isTestRunning() const;

    EthT1Stats getStats() const;
    void resetStats();

signals:
    void stateChanged(State state);
    void statsUpdated(const EthT1Stats &stats);
    void dataReceived(const QByteArray &data);
    void errorOccurred(const QString &error);

private:
    static void stateCallback(eth_t1_state_t state, void* userData);
    static void statsCallback(const eth_t1_stats_t* stats, void* userData);
    static void recvCallback(const uint8_t* data, size_t len, void* userData);

    eth_t1_handle_t m_handle = nullptr;
    Speed m_speed;
};

#endif // ETH_T1_WRAPPER_H
