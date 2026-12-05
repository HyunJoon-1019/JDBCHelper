#pragma once

/**
 * @file JDBCOpenSearch_API.h
 * @brief OpenSearch Native Driver API for C++ users
 *
 * Provides OpenSearch-specific functionality using REST Client
 * - Cluster health monitoring
 * - Node statistics
 * - Task management
 * - Raw REST request execution
 * - Query options (size, from, sort)
 * - JSON validation
 * - Index management
 */

#include "../common/JDBCDefines.h"
#include "../common/JDBCStructs.h"
#include "../common/JDBCEnums.h"

#ifdef __cplusplus
extern "C" {
#endif

// ============================================================================
// OpenSearch cluster/Node Structures
// ============================================================================

/**
 * @brief OpenSearch cluster health information
 */
typedef struct {
    JDBCChar      clusterName[JDBC_MAX_STRING_LENGTH];
    JDBCChar      status[32];              // green, yellow, red
    JDBCInt32     numberOfNodes;
    JDBCInt32     numberOfDataNodes;
    JDBCInt32     activePrimaryShards;
    JDBCInt32     activeShards;
    JDBCInt32     relocatingShards;
    JDBCInt32     initializingShards;
    JDBCInt32     unassignedShards;
    JDBCBool      timedOut;
} JDBCOSClusterHealth;

/**
 * @brief OpenSearch task information
 */
typedef struct {
    JDBCChar      taskId[JDBC_MAX_STRING_LENGTH];     // node:taskId
    JDBCChar      type[64];                          // transport, direct
    JDBCChar      action[JDBC_MAX_STRING_LENGTH];      // indices:data/read/search etc.
    JDBCChar      description[JDBC_MAX_SQL_LENGTH];    // query description
    JDBCChar      node[JDBC_MAX_STRING_LENGTH];        // node name
    JDBCInt64     startTimeMillis;                    // start time
    JDBCInt64     runningTimeNanos;                   // running duration
    JDBCBool      cancellable;                        // can be cancelled
} JDBCOSTaskInfo;

/**
 * @brief OpenSearch server information
 */
typedef struct {
    JDBCChar      clusterName[JDBC_MAX_STRING_LENGTH];
    JDBCChar      clusterUuid[128];
    JDBCChar      version[64];
    JDBCChar      buildType[32];
    JDBCChar      luceneVersion[64];
    JDBCChar      tagline[JDBC_MAX_STRING_LENGTH];
} JDBCOSServerInfo;

/**
 * @brief OpenSearch JSON validation result
 */
typedef struct {
    JDBCBool      isValid;
    JDBCChar      errorMessage[JDBC_MAX_ERROR_MESSAGE_LENGTH];
    JDBCInt32     errorPosition;
} JDBCOSValidationResult;

// ============================================================================
// Cluster/Node Monitoring APIs
// ============================================================================

/**
 * @brief Get cluster health information
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_OS_GetClusterHealth(
    JDBCSessionHandle sessionId,
    JDBCOSClusterHealth* health,
    JDBCErrorInfo* errorInfo
) JDBC_NOTHROW;

/**
 * @brief Get server version information (GET /)
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_OS_GetServerInfo(
    JDBCSessionHandle sessionId,
    JDBCOSServerInfo* serverInfo,
    JDBCErrorInfo* errorInfo
) JDBC_NOTHROW;

// ============================================================================
// Task Management APIs
// ============================================================================

/**
 * @brief Get running tasks
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_OS_GetTasks(
    JDBCSessionHandle sessionId,
    JDBCOSTaskInfo* tasks,
    JDBCInt32 maxCount,
    JDBCInt32* outCount,
    JDBCErrorInfo* errorInfo
) JDBC_NOTHROW;

/**
 * @brief Cancel a task by ID
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_OS_CancelTask(
    JDBCSessionHandle sessionId,
    const JDBCChar* taskId,
    JDBCErrorInfo* errorInfo
) JDBC_NOTHROW;

// ============================================================================
// Raw REST Request Execution
// ============================================================================

/**
 * @brief Execute a raw OpenSearch REST request
 *
 * Sends an arbitrary HTTP request to the OpenSearch server.
 * Input format: "METHOD /endpoint\n{json body}"
 *
 * @param sessionId Session handle
 * @param method HTTP method (GET, POST, PUT, DELETE)
 * @param endpoint REST endpoint (e.g., "/users/_search")
 * @param requestBody JSON body (can be NULL for GET/DELETE)
 * @param resultJson Buffer to receive response JSON
 * @param resultMaxLength Maximum result buffer size
 * @param errorInfo Error information structure
 * @return JDBC_TRUE on success, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_OS_ExecuteRequest(
    JDBCSessionHandle sessionId,
    const JDBCChar* method,
    const JDBCChar* endpoint,
    const JDBCChar* requestBody,
    JDBCChar* resultJson,
    JDBCSize resultMaxLength,
    JDBCErrorInfo* errorInfo
) JDBC_NOTHROW;

// ============================================================================
// Query Options
// ============================================================================

/**
 * @brief Set query size (limit) for OpenSearch queries
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_OS_SetQuerySize(
    JDBCStatementHandle stmtHandle,
    JDBCInt32 size,
    JDBCErrorInfo* errorInfo
) JDBC_NOTHROW;

/**
 * @brief Set query from (offset) for OpenSearch queries
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_OS_SetQueryFrom(
    JDBCStatementHandle stmtHandle,
    JDBCInt32 from,
    JDBCErrorInfo* errorInfo
) JDBC_NOTHROW;

/**
 * @brief Set query sort for OpenSearch queries
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_OS_SetQuerySort(
    JDBCStatementHandle stmtHandle,
    const JDBCChar* sortJson,
    JDBCErrorInfo* errorInfo
) JDBC_NOTHROW;

/**
 * @brief Clear all query options
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_OS_ClearQueryOptions(
    JDBCStatementHandle stmtHandle,
    JDBCErrorInfo* errorInfo
) JDBC_NOTHROW;

// ============================================================================
// Index Management
// ============================================================================

/**
 * @brief Set default index (equivalent to USE database)
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_OS_SetDefaultIndex(
    JDBCSessionHandle sessionId,
    const JDBCChar* indexName,
    JDBCErrorInfo* errorInfo
) JDBC_NOTHROW;

// ============================================================================
// JSON Validation
// ============================================================================

/**
 * @brief Validate JSON document
 *
 * @param jsonDocument JSON string to validate
 * @param errorInfo Error information (contains validation error details)
 * @return JDBC_TRUE if valid, JDBC_FALSE if invalid
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_OS_ValidateJson(
    const JDBCChar* jsonDocument,
    JDBCErrorInfo* errorInfo
) JDBC_NOTHROW;

/**
 * @brief Validate JSON document with detailed result
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_OS_ValidateJsonEx(
    const JDBCChar* jsonDocument,
    JDBCOSValidationResult* result
) JDBC_NOTHROW;

#ifdef __cplusplus
}
#endif
