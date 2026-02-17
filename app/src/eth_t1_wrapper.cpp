/**
 * @file eth_t1_wrapper.cpp
 * @brief C++ wrapper implementation
 */

#include "eth_t1_wrapper.h"
#include <QDebug>

EthT1Stats EthT1Stats::fromC(const eth_t1_stats_t* stats)
{
    EthT1Stats result;
    result.bytesSent = stats->bytes_sent;
    result.bytesReceived = stats->bytes_received;
    result.packetsSent = stats->packets_sent;
    result.packetsReceived = stats->packets_received;
    result.packetsLost = stats->packets_lost;
    result.errors = stats->errors;
    result.throughputMbps = stats->throughput_mbps;
    result.latencyMs = stats->latency_ms;
    result.testDurationMs = stats->test_duration_ms;
    return result;
}

EthT1Wrapper::EthT1Wrapper(Speed speed, QObject *parent)
    : QObject(parent)
    , m_speed(speed)
{
    m_handle = eth_t1_create(static_cast<eth_t1_speed_t>(speed));
    if (!m_handle) {
        qWarning() << "Failed to create ETH-T1 handle";
        return;
    }

    eth_t1_set_state_callback(m_handle, stateCallback, this);
    eth_t1_set_stats_callback(m_handle, statsCallback, this);
    eth_t1_set_recv_callback(m_handle, recvCallback, this);
}

EthT1Wrapper::~EthT1Wrapper()
{
    if (m_handle) {
        eth_t1_destroy(m_handle);
    }
}

bool EthT1Wrapper::initialize()
{
    return eth_t1_init() == ETH_T1_OK;
}

void EthT1Wrapper::cleanup()
{
    eth_t1_cleanup();
}

QString EthT1Wrapper::version()
{
    return QString::fromUtf8(eth_t1_version());
}

QString EthT1Wrapper::errorString(int error)
{
    return QString::fromUtf8(eth_t1_error_string(static_cast<eth_t1_error_t>(error)));
}

bool EthT1Wrapper::connectDevice(const QString &device)
{
    if (!m_handle) return false;

    eth_t1_error_t result = eth_t1_connect(m_handle, device.isEmpty() ? nullptr : device.toUtf8().constData());
    if (result != ETH_T1_OK) {
        emit errorOccurred(errorString(result));
        return false;
    }
    return true;
}

void EthT1Wrapper::disconnectDevice()
{
    if (!m_handle) return;
    eth_t1_disconnect(m_handle);
}

bool EthT1Wrapper::isConnected() const
{
    if (!m_handle) return false;
    return eth_t1_is_connected(m_handle) != 0;
}

EthT1Wrapper::State EthT1Wrapper::state() const
{
    if (!m_handle) return Error;
    return static_cast<State>(eth_t1_get_state(m_handle));
}

EthT1Wrapper::Speed EthT1Wrapper::speed() const
{
    return m_speed;
}

bool EthT1Wrapper::send(const QByteArray &data)
{
    if (!m_handle) return false;

    eth_t1_error_t result = eth_t1_send(m_handle, 
                                         reinterpret_cast<const uint8_t*>(data.constData()), 
                                         static_cast<size_t>(data.size()));
    if (result != ETH_T1_OK) {
        emit errorOccurred(errorString(result));
        return false;
    }
    return true;
}

bool EthT1Wrapper::startTest(TestMode mode, quint64 durationMs, size_t packetSize, double rateMbps)
{
    if (!m_handle) return false;

    eth_t1_error_t result = eth_t1_start_test(m_handle, 
                                               static_cast<eth_t1_test_mode_t>(mode),
                                               durationMs, packetSize, rateMbps);
    if (result != ETH_T1_OK) {
        emit errorOccurred(errorString(result));
        return false;
    }
    return true;
}

void EthT1Wrapper::stopTest()
{
    if (!m_handle) return;
    eth_t1_stop_test(m_handle);
}

bool EthT1Wrapper::isTestRunning() const
{
    if (!m_handle) return false;
    return eth_t1_is_test_running(m_handle) != 0;
}

EthT1Stats EthT1Wrapper::getStats() const
{
    if (!m_handle) return EthT1Stats();

    eth_t1_stats_t stats;
    eth_t1_get_stats(m_handle, &stats);
    return EthT1Stats::fromC(&stats);
}

void EthT1Wrapper::resetStats()
{
    if (!m_handle) return;
    eth_t1_reset_stats(m_handle);
}

void EthT1Wrapper::stateCallback(eth_t1_state_t state, void* userData)
{
    auto* wrapper = static_cast<EthT1Wrapper*>(userData);
    emit wrapper->stateChanged(static_cast<State>(state));
}

void EthT1Wrapper::statsCallback(const eth_t1_stats_t* stats, void* userData)
{
    auto* wrapper = static_cast<EthT1Wrapper*>(userData);
    emit wrapper->statsUpdated(EthT1Stats::fromC(stats));
}

void EthT1Wrapper::recvCallback(const uint8_t* data, size_t len, void* userData)
{
    auto* wrapper = static_cast<EthT1Wrapper*>(userData);
    emit wrapper->dataReceived(QByteArray(reinterpret_cast<const char*>(data), static_cast<int>(len)));
}
