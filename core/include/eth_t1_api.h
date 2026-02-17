/**
 * @file eth_t1_api.h
 * @brief ETH-T1 Tester Core API
 * 
 * Cross-platform C API for 100BASE-T1 and 1000BASE-T1 communication.
 * Supports Windows (DLL), Linux (SO), and macOS (Dylib).
 */

#ifndef ETH_T1_API_H
#define ETH_T1_API_H

#ifdef __cplusplus
extern "C" {
#endif

/* Platform-specific export macros */
#ifdef _WIN32
    #ifdef ETH_T1_EXPORTS
        #define ETH_T1_API __declspec(dllexport)
    #else
        #define ETH_T1_API __declspec(dllimport)
    #endif
#else
    #define ETH_T1_API __attribute__((visibility("default")))
#endif

#include <stdint.h>
#include <stddef.h>

/* Version info */
#define ETH_T1_VERSION_MAJOR 1
#define ETH_T1_VERSION_MINOR 0
#define ETH_T1_VERSION_PATCH 0

/* Error codes */
typedef enum {
    ETH_T1_OK = 0,
    ETH_T1_ERROR_INVALID_PARAM = -1,
    ETH_T1_ERROR_NOT_INITIALIZED = -2,
    ETH_T1_ERROR_ALREADY_CONNECTED = -3,
    ETH_T1_ERROR_CONNECTION_FAILED = -4,
    ETH_T1_ERROR_NOT_CONNECTED = -5,
    ETH_T1_ERROR_SEND_FAILED = -6,
    ETH_T1_ERROR_RECV_FAILED = -7,
    ETH_T1_ERROR_TIMEOUT = -8,
    ETH_T1_ERROR_HW_NOT_FOUND = -9,
    ETH_T1_ERROR_INTERNAL = -99
} eth_t1_error_t;

/* Speed modes */
typedef enum {
    ETH_T1_SPEED_100 = 100,      /* 100BASE-T1 */
    ETH_T1_SPEED_1000 = 1000     /* 1000BASE-T1 */
} eth_t1_speed_t;

/* Connection state */
typedef enum {
    ETH_T1_STATE_DISCONNECTED = 0,
    ETH_T1_STATE_CONNECTING = 1,
    ETH_T1_STATE_CONNECTED = 2,
    ETH_T1_STATE_ERROR = 3
} eth_t1_state_t;

/* Test modes */
typedef enum {
    ETH_T1_TEST_TX_ONLY = 0,     /* Transmit only */
    ETH_T1_TEST_RX_ONLY = 1,     /* Receive only */
    ETH_T1_TEST_BIDIR = 2        /* Bidirectional */
} eth_t1_test_mode_t;

/* Handle type */
typedef struct eth_t1_handle* eth_t1_handle_t;

/* Statistics structure */
typedef struct {
    uint64_t bytes_sent;         /* Total bytes sent */
    uint64_t bytes_received;     /* Total bytes received */
    uint64_t packets_sent;       /* Total packets sent */
    uint64_t packets_received;   /* Total packets received */
    uint64_t packets_lost;       /* Packets lost (based on sequence) */
    uint64_t errors;             /* Error count */
    double throughput_mbps;      /* Current throughput in Mbps */
    double latency_ms;           /* Average latency in ms */
    uint64_t test_duration_ms;   /* Test duration */
} eth_t1_stats_t;

/* Callback for received data */
typedef void (*eth_t1_recv_callback_t)(const uint8_t* data, size_t len, void* user_data);

/* Callback for statistics updates */
typedef void (*eth_t1_stats_callback_t)(const eth_t1_stats_t* stats, void* user_data);

/* Callback for state changes */
typedef void (*eth_t1_state_callback_t)(eth_t1_state_t state, void* user_data);

/* ============================================================================
 * Core API Functions
 * ============================================================================ */

/**
 * @brief Get library version string
 * @return Version string (e.g., "1.0.0")
 */
ETH_T1_API const char* eth_t1_version(void);

/**
 * @brief Get error string for error code
 * @param error Error code
 * @return Human-readable error string
 */
ETH_T1_API const char* eth_t1_error_string(eth_t1_error_t error);

/**
 * @brief Initialize the library
 * @return ETH_T1_OK on success
 */
ETH_T1_API eth_t1_error_t eth_t1_init(void);

/**
 * @brief Cleanup the library
 */
ETH_T1_API void eth_t1_cleanup(void);

/**
 * @brief Create a new handle
 * @param speed Speed mode (100 or 1000)
 * @return Handle or NULL on error
 */
ETH_T1_API eth_t1_handle_t eth_t1_create(eth_t1_speed_t speed);

/**
 * @brief Destroy a handle
 * @param handle Handle to destroy
 */
ETH_T1_API void eth_t1_destroy(eth_t1_handle_t handle);

/**
 * @brief Set receive callback
 * @param handle Handle
 * @param callback Callback function
 * @param user_data User data passed to callback
 * @return ETH_T1_OK on success
 */
ETH_T1_API eth_t1_error_t eth_t1_set_recv_callback(eth_t1_handle_t handle, 
                                                    eth_t1_recv_callback_t callback,
                                                    void* user_data);

/**
 * @brief Set statistics callback
 * @param handle Handle
 * @param callback Callback function
 * @param user_data User data passed to callback
 * @return ETH_T1_OK on success
 */
ETH_T1_API eth_t1_error_t eth_t1_set_stats_callback(eth_t1_handle_t handle,
                                                     eth_t1_stats_callback_t callback,
                                                     void* user_data);

/**
 * @brief Set state change callback
 * @param handle Handle
 * @param callback Callback function
 * @param user_data User data passed to callback
 * @return ETH_T1_OK on success
 */
ETH_T1_API eth_t1_error_t eth_t1_set_state_callback(eth_t1_handle_t handle,
                                                     eth_t1_state_callback_t callback,
                                                     void* user_data);

/* ============================================================================
 * Connection API
 * ============================================================================ */

/**
 * @brief Connect to hardware
 * @param handle Handle
 * @param device Device identifier (platform-specific, can be NULL for default)
 * @return ETH_T1_OK on success
 */
ETH_T1_API eth_t1_error_t eth_t1_connect(eth_t1_handle_t handle, const char* device);

/**
 * @brief Disconnect from hardware
 * @param handle Handle
 * @return ETH_T1_OK on success
 */
ETH_T1_API eth_t1_error_t eth_t1_disconnect(eth_t1_handle_t handle);

/**
 * @brief Get current connection state
 * @param handle Handle
 * @return Current state
 */
ETH_T1_API eth_t1_state_t eth_t1_get_state(eth_t1_handle_t handle);

/**
 * @brief Check if connected
 * @param handle Handle
 * @return 1 if connected, 0 otherwise
 */
ETH_T1_API int eth_t1_is_connected(eth_t1_handle_t handle);

/* ============================================================================
 * Data Transfer API
 * ============================================================================ */

/**
 * @brief Send raw data
 * @param handle Handle
 * @param data Data buffer
 * @param len Data length
 * @return ETH_T1_OK on success
 */
ETH_T1_API eth_t1_error_t eth_t1_send(eth_t1_handle_t handle, 
                                       const uint8_t* data, 
                                       size_t len);

/**
 * @brief Receive raw data (blocking)
 * @param handle Handle
 * @param buffer Receive buffer
 * @param buffer_len Buffer size
 * @param received_len Actual received length (output)
 * @param timeout_ms Timeout in milliseconds (-1 for infinite)
 * @return ETH_T1_OK on success
 */
ETH_T1_API eth_t1_error_t eth_t1_recv(eth_t1_handle_t handle,
                                       uint8_t* buffer,
                                       size_t buffer_len,
                                       size_t* received_len,
                                       int timeout_ms);

/* ============================================================================
 * Test Control API
 * ============================================================================ */

/**
 * @brief Start throughput test
 * @param handle Handle
 * @param mode Test mode
 * @param duration_ms Test duration in milliseconds (0 for infinite)
 * @param packet_size Packet size in bytes
 * @param rate_mbps Target rate in Mbps (0 for max)
 * @return ETH_T1_OK on success
 */
ETH_T1_API eth_t1_error_t eth_t1_start_test(eth_t1_handle_t handle,
                                             eth_t1_test_mode_t mode,
                                             uint64_t duration_ms,
                                             size_t packet_size,
                                             double rate_mbps);

/**
 * @brief Stop throughput test
 * @param handle Handle
 * @return ETH_T1_OK on success
 */
ETH_T1_API eth_t1_error_t eth_t1_stop_test(eth_t1_handle_t handle);

/**
 * @brief Check if test is running
 * @param handle Handle
 * @return 1 if running, 0 otherwise
 */
ETH_T1_API int eth_t1_is_test_running(eth_t1_handle_t handle);

/**
 * @brief Get current statistics
 * @param handle Handle
 * @param stats Statistics structure to fill
 * @return ETH_T1_OK on success
 */
ETH_T1_API eth_t1_error_t eth_t1_get_stats(eth_t1_handle_t handle, eth_t1_stats_t* stats);

/**
 * @brief Reset statistics
 * @param handle Handle
 * @return ETH_T1_OK on success
 */
ETH_T1_API eth_t1_error_t eth_t1_reset_stats(eth_t1_handle_t handle);

#ifdef __cplusplus
}
#endif

#endif /* ETH_T1_API_H */
