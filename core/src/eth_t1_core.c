/**
 * @file eth_t1_core.c
 * @brief Core implementation
 */

#include "eth_t1_api.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <time.h>
#include <math.h>

#ifdef _WIN32
    #include <windows.h>
#else
    #include <pthread.h>
    #include <unistd.h>
    #include <sys/time.h>
#endif

/* Internal handle structure */
typedef struct {
    eth_t1_speed_t speed;
    eth_t1_state_t state;
    int connected;
    int test_running;
    
    /* Callbacks */
    eth_t1_recv_callback_t recv_cb;
    void* recv_user_data;
    eth_t1_stats_callback_t stats_cb;
    void* stats_user_data;
    eth_t1_state_callback_t state_cb;
    void* state_user_data;
    
    /* Statistics */
    eth_t1_stats_t stats;
    
    /* Test control */
    uint64_t test_start_time;
    uint64_t test_duration_ms;
    eth_t1_test_mode_t test_mode;
    
    /* Threading */
#ifdef _WIN32
    HANDLE test_thread;
    CRITICAL_SECTION lock;
#else
    pthread_t test_thread;
    pthread_mutex_t lock;
#endif
    int stop_requested;
    
    /* Platform-specific device handle */
    void* device_handle;
} eth_t1_handle_impl;

/* Static library state */
static int g_initialized = 0;

/* Platform-specific time functions */
static uint64_t get_time_ms(void) {
#ifdef _WIN32
    return GetTickCount64();
#else
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return (uint64_t)tv.tv_sec * 1000 + tv.tv_usec / 1000;
#endif
}

/* Thread functions */
#ifdef _WIN32
static DWORD WINAPI test_thread_func(LPVOID param) {
#else
static void* test_thread_func(void* param) {
#endif
    eth_t1_handle_impl* handle = (eth_t1_handle_impl*)param;
    uint8_t* packet = NULL;
    size_t packet_size = 1500; /* Default MTU */
    
    /* Allocate test packet */
    packet = (uint8_t*)malloc(packet_size);
    if (!packet) {
        handle->test_running = 0;
        return 0;
    }
    
    /* Fill with pattern */
    for (size_t i = 0; i < packet_size; i++) {
        packet[i] = (uint8_t)(i & 0xFF);
    }
    
    uint64_t last_stats_time = get_time_ms();
    uint64_t last_sent_time = get_time_ms();
    
    while (!handle->stop_requested) {
        uint64_t now = get_time_ms();
        
        /* Check test duration */
        if (handle->test_duration_ms > 0 && 
            (now - handle->test_start_time) >= handle->test_duration_ms) {
            break;
        }
        
        /* TX mode: send packets */
        if (handle->test_mode == ETH_T1_TEST_TX_ONLY || 
            handle->test_mode == ETH_T1_TEST_BIDIR) {
            /* TODO: Replace with actual hardware send */
            /* Placeholder: simulate send */
            handle->stats.packets_sent++;
            handle->stats.bytes_sent += packet_size;
        }
        
        /* RX mode: receive packets */
        if (handle->test_mode == ETH_T1_TEST_RX_ONLY || 
            handle->test_mode == ETH_T1_TEST_BIDIR) {
            /* TODO: Replace with actual hardware receive */
            /* Placeholder: simulate receive */
            handle->stats.packets_received++;
            handle->stats.bytes_received += packet_size;
        }
        
        /* Update throughput calculation */
        uint64_t elapsed_ms = now - handle->test_start_time;
        if (elapsed_ms > 0) {
            handle->stats.throughput_mbps = 
                (double)(handle->stats.bytes_sent + handle->stats.bytes_received) * 8.0 / 
                (elapsed_ms / 1000.0) / 1000000.0;
        }
        handle->stats.test_duration_ms = elapsed_ms;
        
        /* Stats callback every 100ms */
        if (now - last_stats_time >= 100) {
            if (handle->stats_cb) {
                handle->stats_cb(&handle->stats, handle->stats_user_data);
            }
            last_stats_time = now;
        }
        
        /* Small delay to prevent busy loop */
#ifdef _WIN32
        Sleep(1);
#else
        usleep(1000);
#endif
    }
    
    free(packet);
    handle->test_running = 0;
    
#ifdef _WIN32
    return 0;
#else
    return NULL;
#endif
}

/* ============================================================================
 * Public API Implementation
 * ============================================================================ */

const char* eth_t1_version(void) {
    static char version[32];
    snprintf(version, sizeof(version), "%d.%d.%d",
             ETH_T1_VERSION_MAJOR, ETH_T1_VERSION_MINOR, ETH_T1_VERSION_PATCH);
    return version;
}

const char* eth_t1_error_string(eth_t1_error_t error) {
    switch (error) {
        case ETH_T1_OK: return "Success";
        case ETH_T1_ERROR_INVALID_PARAM: return "Invalid parameter";
        case ETH_T1_ERROR_NOT_INITIALIZED: return "Library not initialized";
        case ETH_T1_ERROR_ALREADY_CONNECTED: return "Already connected";
        case ETH_T1_ERROR_CONNECTION_FAILED: return "Connection failed";
        case ETH_T1_ERROR_NOT_CONNECTED: return "Not connected";
        case ETH_T1_ERROR_SEND_FAILED: return "Send failed";
        case ETH_T1_ERROR_RECV_FAILED: return "Receive failed";
        case ETH_T1_ERROR_TIMEOUT: return "Timeout";
        case ETH_T1_ERROR_HW_NOT_FOUND: return "Hardware not found";
        case ETH_T1_ERROR_INTERNAL: return "Internal error";
        default: return "Unknown error";
    }
}

eth_t1_error_t eth_t1_init(void) {
    if (g_initialized) {
        return ETH_T1_OK;
    }
    
    /* TODO: Platform-specific initialization */
    
    g_initialized = 1;
    return ETH_T1_OK;
}

void eth_t1_cleanup(void) {
    if (!g_initialized) {
        return;
    }
    
    /* TODO: Platform-specific cleanup */
    
    g_initialized = 0;
}

eth_t1_handle_t eth_t1_create(eth_t1_speed_t speed) {
    if (!g_initialized) {
        return NULL;
    }
    
    if (speed != ETH_T1_SPEED_100 && speed != ETH_T1_SPEED_1000) {
        return NULL;
    }
    
    eth_t1_handle_impl* handle = (eth_t1_handle_impl*)calloc(1, sizeof(eth_t1_handle_impl));
    if (!handle) {
        return NULL;
    }
    
    handle->speed = speed;
    handle->state = ETH_T1_STATE_DISCONNECTED;
    handle->connected = 0;
    handle->test_running = 0;
    handle->stop_requested = 0;
    
#ifdef _WIN32
    InitializeCriticalSection(&handle->lock);
#else
    pthread_mutex_init(&handle->lock, NULL);
#endif
    
    return (eth_t1_handle_t)handle;
}

void eth_t1_destroy(eth_t1_handle_t handle) {
    if (!handle) {
        return;
    }
    
    eth_t1_handle_impl* impl = (eth_t1_handle_impl*)handle;
    
    /* Stop any running test */
    if (impl->test_running) {
        eth_t1_stop_test(handle);
    }
    
    /* Disconnect if connected */
    if (impl->connected) {
        eth_t1_disconnect(handle);
    }
    
#ifdef _WIN32
    DeleteCriticalSection(&impl->lock);
#else
    pthread_mutex_destroy(&impl->lock);
#endif
    
    free(impl);
}

eth_t1_error_t eth_t1_set_recv_callback(eth_t1_handle_t handle,
                                         eth_t1_recv_callback_t callback,
                                         void* user_data) {
    if (!handle) {
        return ETH_T1_ERROR_INVALID_PARAM;
    }
    
    eth_t1_handle_impl* impl = (eth_t1_handle_impl*)handle;
    impl->recv_cb = callback;
    impl->recv_user_data = user_data;
    
    return ETH_T1_OK;
}

eth_t1_error_t eth_t1_set_stats_callback(eth_t1_handle_t handle,
                                          eth_t1_stats_callback_t callback,
                                          void* user_data) {
    if (!handle) {
        return ETH_T1_ERROR_INVALID_PARAM;
    }
    
    eth_t1_handle_impl* impl = (eth_t1_handle_impl*)handle;
    impl->stats_cb = callback;
    impl->stats_user_data = user_data;
    
    return ETH_T1_OK;
}

eth_t1_error_t eth_t1_set_state_callback(eth_t1_handle_t handle,
                                          eth_t1_state_callback_t callback,
                                          void* user_data) {
    if (!handle) {
        return ETH_T1_ERROR_INVALID_PARAM;
    }
    
    eth_t1_handle_impl* impl = (eth_t1_handle_impl*)handle;
    impl->state_cb = callback;
    impl->state_user_data = user_data;
    
    return ETH_T1_OK;
}

static void set_state(eth_t1_handle_impl* handle, eth_t1_state_t state) {
    handle->state = state;
    if (handle->state_cb) {
        handle->state_cb(state, handle->state_user_data);
    }
}

eth_t1_error_t eth_t1_connect(eth_t1_handle_t handle, const char* device) {
    if (!handle) {
        return ETH_T1_ERROR_INVALID_PARAM;
    }
    
    eth_t1_handle_impl* impl = (eth_t1_handle_impl*)handle;
    
    if (impl->connected) {
        return ETH_T1_ERROR_ALREADY_CONNECTED;
    }
    
    set_state(impl, ETH_T1_STATE_CONNECTING);
    
    /* TODO: Platform-specific hardware connection */
    /* Placeholder: simulate successful connection */
    (void)device; /* Unused for now */
    
    impl->connected = 1;
    set_state(impl, ETH_T1_STATE_CONNECTED);
    
    return ETH_T1_OK;
}

eth_t1_error_t eth_t1_disconnect(eth_t1_handle_t handle) {
    if (!handle) {
        return ETH_T1_ERROR_INVALID_PARAM;
    }
    
    eth_t1_handle_impl* impl = (eth_t1_handle_impl*)handle;
    
    if (!impl->connected) {
        return ETH_T1_ERROR_NOT_CONNECTED;
    }
    
    /* Stop test if running */
    if (impl->test_running) {
        eth_t1_stop_test(handle);
    }
    
    /* TODO: Platform-specific disconnection */
    
    impl->connected = 0;
    set_state(impl, ETH_T1_STATE_DISCONNECTED);
    
    return ETH_T1_OK;
}

eth_t1_state_t eth_t1_get_state(eth_t1_handle_t handle) {
    if (!handle) {
        return ETH_T1_STATE_ERROR;
    }
    
    return ((eth_t1_handle_impl*)handle)->state;
}

int eth_t1_is_connected(eth_t1_handle_t handle) {
    if (!handle) {
        return 0;
    }
    
    return ((eth_t1_handle_impl*)handle)->connected;
}

eth_t1_error_t eth_t1_send(eth_t1_handle_t handle, const uint8_t* data, size_t len) {
    if (!handle || !data || len == 0) {
        return ETH_T1_ERROR_INVALID_PARAM;
    }
    
    eth_t1_handle_impl* impl = (eth_t1_handle_impl*)handle;
    
    if (!impl->connected) {
        return ETH_T1_ERROR_NOT_CONNECTED;
    }
    
    /* TODO: Platform-specific send */
    /* Placeholder: just update stats */
    impl->stats.packets_sent++;
    impl->stats.bytes_sent += len;
    
    return ETH_T1_OK;
}

eth_t1_error_t eth_t1_recv(eth_t1_handle_t handle,
                            uint8_t* buffer,
                            size_t buffer_len,
                            size_t* received_len,
                            int timeout_ms) {
    if (!handle || !buffer || buffer_len == 0 || !received_len) {
        return ETH_T1_ERROR_INVALID_PARAM;
    }
    
    eth_t1_handle_impl* impl = (eth_t1_handle_impl*)handle;
    
    if (!impl->connected) {
        return ETH_T1_ERROR_NOT_CONNECTED;
    }
    
    /* TODO: Platform-specific receive */
    /* Placeholder: return no data */
    *received_len = 0;
    
    return ETH_T1_OK;
}

eth_t1_error_t eth_t1_start_test(eth_t1_handle_t handle,
                                  eth_t1_test_mode_t mode,
                                  uint64_t duration_ms,
                                  size_t packet_size,
                                  double rate_mbps) {
    if (!handle) {
        return ETH_T1_ERROR_INVALID_PARAM;
    }
    
    eth_t1_handle_impl* impl = (eth_t1_handle_impl*)handle;
    
    if (!impl->connected) {
        return ETH_T1_ERROR_NOT_CONNECTED;
    }
    
    if (impl->test_running) {
        return ETH_T1_ERROR_ALREADY_CONNECTED; /* Already running */
    }
    
    /* Reset stats */
    memset(&impl->stats, 0, sizeof(eth_t1_stats_t));
    
    impl->test_mode = mode;
    impl->test_duration_ms = duration_ms;
    impl->test_start_time = get_time_ms();
    impl->stop_requested = 0;
    impl->test_running = 1;
    
    (void)packet_size; /* TODO: Use this */
    (void)rate_mbps;   /* TODO: Use this for rate limiting */
    
    /* Start test thread */
#ifdef _WIN32
    impl->test_thread = CreateThread(NULL, 0, test_thread_func, impl, 0, NULL);
    if (!impl->test_thread) {
        impl->test_running = 0;
        return ETH_T1_ERROR_INTERNAL;
    }
#else
    if (pthread_create(&impl->test_thread, NULL, test_thread_func, impl) != 0) {
        impl->test_running = 0;
        return ETH_T1_ERROR_INTERNAL;
    }
#endif
    
    return ETH_T1_OK;
}

eth_t1_error_t eth_t1_stop_test(eth_t1_handle_t handle) {
    if (!handle) {
        return ETH_T1_ERROR_INVALID_PARAM;
    }
    
    eth_t1_handle_impl* impl = (eth_t1_handle_impl*)handle;
    
    if (!impl->test_running) {
        return ETH_T1_OK;
    }
    
    impl->stop_requested = 1;
    
    /* Wait for thread to finish */
#ifdef _WIN32
    WaitForSingleObject(impl->test_thread, INFINITE);
    CloseHandle(impl->test_thread);
#else
    pthread_join(impl->test_thread, NULL);
#endif
    
    impl->test_running = 0;
    
    /* Final stats callback */
    if (impl->stats_cb) {
        impl->stats_cb(&impl->stats, impl->stats_user_data);
    }
    
    return ETH_T1_OK;
}

int eth_t1_is_test_running(eth_t1_handle_t handle) {
    if (!handle) {
        return 0;
    }
    
    return ((eth_t1_handle_impl*)handle)->test_running;
}

eth_t1_error_t eth_t1_get_stats(eth_t1_handle_t handle, eth_t1_stats_t* stats) {
    if (!handle || !stats) {
        return ETH_T1_ERROR_INVALID_PARAM;
    }
    
    eth_t1_handle_impl* impl = (eth_t1_handle_impl*)handle;
    
#ifdef _WIN32
    EnterCriticalSection(&impl->lock);
#else
    pthread_mutex_lock(&impl->lock);
#endif
    
    memcpy(stats, &impl->stats, sizeof(eth_t1_stats_t));
    
#ifdef _WIN32
    LeaveCriticalSection(&impl->lock);
#else
    pthread_mutex_unlock(&impl->lock);
#endif
    
    return ETH_T1_OK;
}

eth_t1_error_t eth_t1_reset_stats(eth_t1_handle_t handle) {
    if (!handle) {
        return ETH_T1_ERROR_INVALID_PARAM;
    }
    
    eth_t1_handle_impl* impl = (eth_t1_handle_impl*)handle;
    
#ifdef _WIN32
    EnterCriticalSection(&impl->lock);
#else
    pthread_mutex_lock(&impl->lock);
#endif
    
    memset(&impl->stats, 0, sizeof(eth_t1_stats_t));
    
#ifdef _WIN32
    LeaveCriticalSection(&impl->lock);
#else
    pthread_mutex_unlock(&impl->lock);
#endif
    
    return ETH_T1_OK;
}
