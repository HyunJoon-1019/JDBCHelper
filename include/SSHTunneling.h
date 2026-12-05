/**
 * @file SSHTunneling.h
 * @brief Public API for SSHTunneling library
 * 
 * SSH Tunneling library that creates SSH port-forwarding tunnels
 * for database connections. Uses JSch (Java) via JVM shared with
 * JDBCHelper.
 * 
 * Initialization order:
 *   1. JDBC_InitializeLibrary()          — JDBCHelper (JVM creation)
 *   2. SSHTunneling_Initialize()     — SSHTunneling (attach to JVM)
 * 
 * Cleanup order (reverse):
 *   1. JDBC_CloseSSHTunnel() for each tunnel
 *   2. SSHTunneling_Cleanup()
 *   3. JDBC_CleanupLibrary()             — JDBCHelper
 */

#pragma once

#ifndef SSHTUNNELING_H
#define SSHTUNNELING_H

/* Include JDBCHelper common definitions for types */
#include "common/JDBCDefines.h"
#include "common/JDBCEnums.h"
#include "common/JDBCStructs.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ============================================================================
 * SSH Error Codes
 * ============================================================================ */
#define JDBC_ERROR_SSH_NOT_INITIALIZED    2000  /* SSHTunneling not initialized */
#define JDBC_ERROR_SSH_AUTH_FAILED        2001  /* SSH authentication failed */
#define JDBC_ERROR_SSH_CONNECTION_REFUSED 2002  /* SSH server connection refused */
#define JDBC_ERROR_SSH_TIMEOUT            2003  /* SSH connection timeout */
#define JDBC_ERROR_SSH_HOST_KEY_MISMATCH  2004  /* Host key mismatch (MITM risk) */
#define JDBC_ERROR_SSH_PORT_IN_USE        2005  /* Local port already in use */
#define JDBC_ERROR_SSH_TUNNEL_CLOSED      2006  /* Tunnel already closed */
#define JDBC_ERROR_SSH_FORWARDING_FAILED  2007  /* Port forwarding setup failed */
#define JDBC_ERROR_SSH_PRIVATE_KEY_INVALID 2008 /* Private key file error */
#define JDBC_ERROR_SSH_JVM_NOT_FOUND      2009  /* JVM not found (JDBCHelper not initialized) */

/* ============================================================================
 * SSH Authentication Type
 * ============================================================================ */
typedef enum {
    JDBC_SSH_AUTH_PASSWORD    = 0,  /* Password authentication */
    JDBC_SSH_AUTH_PRIVATEKEY  = 1,  /* Private key authentication */
    JDBC_SSH_AUTH_BOTH        = 2   /* Private key + Passphrase */
} SSHAuthType;

/* ============================================================================
 * SSH Tunnel Configuration
 * ============================================================================ */
typedef struct {
    /* SSH server connection info */
    JDBCChar          sshHost[JDBC_MAX_STRING_LENGTH];          /* SSH server hostname/IP */
    JDBCInt32         sshPort;                                 /* SSH server port (default: 22) */
    JDBCChar          sshUsername[JDBC_MAX_STRING_LENGTH];       /* SSH username */
    SSHAuthType   sshAuthType;                             /* Authentication method */
    JDBCChar          sshPassword[JDBC_MAX_STRING_LENGTH];      /* Password (PASSWORD or BOTH) */
    JDBCChar          sshPrivateKeyPath[JDBC_MAX_PATH_LENGTH];  /* Private key file path */
    JDBCChar          sshPassphrase[JDBC_MAX_STRING_LENGTH];    /* Key passphrase (BOTH) */

    /* Port forwarding target (from SSH server's perspective) */
    JDBCChar          remoteHost[JDBC_MAX_STRING_LENGTH];       /* Target DB host (internal network) */
    JDBCInt32         remotePort;                              /* Target DB port */

    /* Local port (0 = OS auto-assign, recommended) */
    JDBCInt32         localPort;

    /* Connection settings */
    JDBCInt32         connectTimeout;                          /* SSH connect timeout (ms), default: 30000 */

    /* Security */
    JDBCChar          knownHostsPath[JDBC_MAX_PATH_LENGTH];     /* known_hosts file (empty = skip verification) */
} SSHTunnelInfo;

/* ============================================================================
 * Library Initialization / Cleanup
 * ============================================================================ */

/**
 * @brief Initialize SSHTunneling library
 * 
 * Attaches to the JVM created by JDBCHelper and dynamically loads
 * the JSch JAR for SSH operations.
 * 
 * Prerequisites:
 *   - JDBC_InitializeLibrary() must have been called first
 *   - JDBC_IsLibraryInitialized() must return JDBC_TRUE
 * 
 * @param errorInfo [OUT] Error information on failure
 * @return JDBC_TRUE on success, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL SSHTunneling_Initialize(
    JDBCErrorInfo* errorInfo
) JDBC_NOTHROW;

/**
 * @brief Cleanup SSHTunneling library
 * 
 * Closes all active tunnels and detaches from JVM.
 * Must be called before JDBC_CleanupLibrary().
 */
JDBC_EXPORT void JDBC_CALL SSHTunneling_Cleanup() JDBC_NOTHROW;

/**
 * @brief Check if SSHTunneling is initialized
 * @return JDBC_TRUE if initialized, JDBC_FALSE otherwise
 */
JDBC_EXPORT JDBCBool JDBC_CALL SSHTunneling_IsInitialized() JDBC_NOTHROW;

/* ============================================================================
 * Tunnel Creation / Destruction
 * ============================================================================ */

/**
 * @brief Create an SSH tunnel with port forwarding
 * 
 * Establishes an SSH connection to sshHost:sshPort and sets up local
 * port forwarding: localhost:localPort -> remoteHost:remotePort
 * 
 * @param tunnelInfo SSH connection and forwarding configuration
 * @param localPort [OUT] Assigned local port number
 * @param errorInfo [OUT] Error information on failure
 * @return Tunnel ID (>= 0) on success, negative value on failure
 */
JDBC_EXPORT JDBCInt32 JDBC_CALL JDBC_CreateSSHTunnel(
    const SSHTunnelInfo* tunnelInfo,
    JDBCInt32* localPort,
    JDBCErrorInfo* errorInfo
) JDBC_NOTHROW;

/**
 * @brief Close an SSH tunnel
 * 
 * @param tunnelId Tunnel ID returned by JDBC_CreateSSHTunnel
 * @param errorInfo [OUT] Error information on failure
 * @return JDBC_TRUE on success, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_CloseSSHTunnel(
    JDBCInt32 tunnelId,
    JDBCErrorInfo* errorInfo
) JDBC_NOTHROW;

/* ============================================================================
 * Tunnel Status (on-demand)
 * ============================================================================ */

/**
 * @brief Check if an SSH tunnel is alive
 * 
 * Use this on-demand when a query fails to determine if the failure
 * is due to SSH tunnel disconnection or a DB-level error.
 * 
 * @param tunnelId Tunnel ID to check
 * @return JDBC_TRUE if alive, JDBC_FALSE if disconnected or invalid
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_IsSSHTunnelAlive(
    JDBCInt32 tunnelId
) JDBC_NOTHROW;

/**
 * @brief Get the local port of a tunnel
 * 
 * @param tunnelId Tunnel ID
 * @return Local port number, or -1 if tunnel not found
 */
JDBC_EXPORT JDBCInt32 JDBC_CALL JDBC_GetSSHTunnelLocalPort(
    JDBCInt32 tunnelId
) JDBC_NOTHROW;

/**
 * @brief Get the number of active tunnels
 * @return Number of active tunnels
 */
JDBC_EXPORT JDBCInt32 JDBC_CALL JDBC_GetActiveSSHTunnelCount() JDBC_NOTHROW;

/* ============================================================================
 * Tunnel Reconnection
 * ============================================================================ */

/**
 * @brief Reconnect an SSH tunnel
 * 
 * Reconnects using the original tunnel configuration. The local port
 * may change after reconnection.
 * 
 * IMPORTANT: After reconnection, all DB sessions using this tunnel are
 * invalid and must be recreated with the new local port.
 * 
 * @param tunnelId Tunnel ID to reconnect
 * @param newLocalPort [OUT] New local port after reconnection
 * @param errorInfo [OUT] Error information on failure
 * @return JDBC_TRUE on success, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_ReconnectSSHTunnel(
    JDBCInt32 tunnelId,
    JDBCInt32* newLocalPort,
    JDBCErrorInfo* errorInfo
) JDBC_NOTHROW;

/* ============================================================================
 * Connection Test
 * ============================================================================ */

/**
 * @brief Test SSH connection without creating a tunnel
 * 
 * Verifies SSH server connectivity and authentication without
 * establishing port forwarding. Use for "Test Connection" UI.
 * 
 * @param tunnelInfo SSH connection configuration to test
 * @param errorInfo [OUT] Error information on failure
 * @return JDBC_TRUE if SSH connection succeeds, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_TestSSHTunnel(
    const SSHTunnelInfo* tunnelInfo,
    JDBCErrorInfo* errorInfo
) JDBC_NOTHROW;

#ifdef __cplusplus
}
#endif

#endif /* SSHTUNNELING_H */
