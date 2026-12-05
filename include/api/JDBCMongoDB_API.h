#pragma once

/**
 * @file JDBCMongoDB_API.h
 * @brief MongoDB Native Driver API for C++ users
 *
 * Provides MongoDB-specific functionality using MongoDB Native Driver
 * - Session monitoring (active sessions, lock information)
 * - Server status and performance metrics
 * - Running operations management
 * - Replica set status
 */

#include "../common/JDBCDefines.h"
#include "../common/JDBCStructs.h"
#include "../common/JDBCEnums.h"

#ifdef __cplusplus
extern "C" {
#endif

// ============================================================================
// MongoDB Session Monitor Structures
// ============================================================================

/**
 * @brief MongoDB connection status information
 */
typedef struct {
    JDBCInt32     currentConnections;      // Current connection count
    JDBCInt32     availableConnections;    // Available connection count
    JDBCInt64     totalCreated;            // Total connections created
    JDBCInt32     activeConnections;       // Active connection count
    JDBCInt32     threadedConnections;     // Threaded connection count
    JDBCInt32     awaitingTopologyChanges; // Awaiting topology changes count
} JDBCMongoConnectionStatus;

/**
 * @brief MongoDB operation information
 */
typedef struct {
    JDBCInt64     opId;                    // Operation ID
    JDBCChar      client[JDBC_MAX_STRING_LENGTH];  // Client address
    JDBCChar      description[JDBC_MAX_STRING_LENGTH]; // Operation description
    JDBCChar      opType[64];              // Operation type (query, insert, update, delete, command, etc.)
    JDBCChar      ns[JDBC_MAX_STRING_LENGTH];      // Namespace (database.collection)
    JDBCInt32     secsRunning;             // Running time (seconds)
    JDBCInt64     microsecsRunning;        // Running time (microseconds)
    JDBCBool      active;                  // Active status
    JDBCBool      waitingForLock;          // Waiting for lock flag
    JDBCBool      waitingForFlowControl;   // Waiting for flow control flag
    JDBCChar      command[JDBC_MAX_SQL_LENGTH];    // Running command (JSON)
    JDBCChar      planSummary[JDBC_MAX_STRING_LENGTH]; // Execution plan summary
} JDBCMongoOperationInfo;

/**
 * @brief MongoDB lock information
 */
typedef struct {
    JDBCChar      lockType[64];            // Lock type (Global, Database, Collection, etc.)
    JDBCChar      mode[32];                // Lock mode (r, w, R, W, etc.)
    JDBCInt64     acquireCount;            // Acquire count
    JDBCInt64     acquireWaitCount;        // Wait count
    JDBCInt64     timeAcquiringMicros;     // Time spent acquiring (microseconds)
} JDBCMongoLockInfo;

/**
 * @brief MongoDB session information
 */
typedef struct {
    JDBCChar      sessionId[128];          // Session ID (UUID)
    JDBCChar      userId[JDBC_MAX_STRING_LENGTH];  // User ID (auth user, or client IP when enriched)
    JDBCChar      database[JDBC_MAX_STRING_LENGTH]; // Authentication database
    JDBCInt64     lastUseTime;             // Last use time (epoch millis)
    JDBCBool      isActive;                // Active status
    // Extended fields (populated when enrichClientInfo = JDBC_TRUE)
    JDBCChar      client[JDBC_MAX_STRING_LENGTH];   // Client address (IP:port)
    JDBCChar      appName[JDBC_MAX_STRING_LENGTH];  // Application name (e.g. "mongosh", driver name)
    JDBCChar      osType[64];              // Client OS type (e.g. "Windows", "Linux", "Darwin")
    JDBCInt64     connectionId;            // Connection ID
    JDBCBool      isSystemSession;         // JDBC_TRUE if internal/system session (no client connection)
    JDBCBool      isMonitoring;            // JDBC_TRUE if monitoring connection (Server Monitor / RTT Monitor)
    JDBCChar      parentSessionInfo[JDBC_MAX_STRING_LENGTH]; // Parent main session connectionId (empty if unknown or not monitoring)
} JDBCMongoSessionInfo;

/**
 * @brief MongoDB wait event summary
 */
typedef struct {
    JDBCInt32     waitingForLockCount;     // Waiting for lock count
    JDBCInt32     waitingForFlowControlCount; // Waiting for flow control count
    JDBCInt32     totalActiveOps;          // Total active operations count
    JDBCDouble    avgSecsRunning;          // Average running time
    JDBCInt32     maxSecsRunning;          // Maximum running time
} JDBCMongoWaitEventSummary;

/**
 * @brief MongoDB server status summary
 */
typedef struct {
    JDBCMongoConnectionStatus connections;
    JDBCMongoWaitEventSummary waitEvents;
    JDBCInt32     activeOperationsCount;
    JDBCInt32     longRunningOpsCount;     // Long running operations count (>10 seconds)

    // OpCounters
    JDBCInt64     insertCount;
    JDBCInt64     queryCount;
    JDBCInt64     updateCount;
    JDBCInt64     deleteCount;
    JDBCInt64     getMoreCount;
    JDBCInt64     commandCount;

    // Memory
    JDBCInt32     residentMemoryMB;        // Resident Memory (MB)
    JDBCInt32     virtualMemoryMB;         // Virtual Memory (MB)

    // Uptime
    JDBCInt64     uptimeSeconds;           // Server uptime
} JDBCMongoServerStatus;

/**
 * @brief MongoDB replica set member information
 */
typedef struct {
    JDBCChar      name[JDBC_MAX_STRING_LENGTH];    // Member hostname
    JDBCChar      stateStr[64];            // State string (PRIMARY, SECONDARY, etc.)
    JDBCInt32     state;                   // State code
    JDBCInt64     optimeDate;              // optime date
    JDBCBool      health;                  // Health status
    JDBCInt32     pingMs;                  // Ping time (ms)
} JDBCMongoReplSetMember;

/**
 * @brief MongoDB lock conflict information
 */
typedef struct {
    JDBCInt32     blockerCount;            // Lock holding operations count
    JDBCInt32     waiterCount;             // Lock waiting operations count
} JDBCMongoLockConflictSummary;

/**
 * @brief MongoDB process information
 */
typedef struct {
    JDBCChar      host[JDBC_MAX_STRING_LENGTH];     // Host name
    JDBCChar      version[64];                     // MongoDB version
    JDBCChar      storageEngine[64];               // Storage engine (wiredTiger, etc.)
    JDBCInt64     pid;                             // Process ID
    JDBCInt64     uptimeSeconds;                   // Uptime (seconds)
    JDBCInt64     uptimeMillis;                    // Uptime (milliseconds)
} JDBCMongoProcessInfo;

/**
 * @brief MongoDB performance information
 */
typedef struct {
    // Memory
    JDBCInt32     residentMemoryMB;       // Resident memory (MB)
    JDBCInt32     virtualMemoryMB;        // Virtual memory (MB)

    // WiredTiger Cache
    JDBCInt64     cacheSizeBytes;         // Configured cache size
    JDBCInt64     cacheUsedBytes;         // Current cache usage
    JDBCInt64     cacheDirtyBytes;        // Dirty cache size
    JDBCInt64     cacheReadinto;          // Pages read into cache
    JDBCInt64     cacheWrittenFrom;       // Pages written from cache

    // Operations
    JDBCInt64     insertCount;
    JDBCInt64     queryCount;
    JDBCInt64     updateCount;
    JDBCInt64     deleteCount;
    JDBCInt64     getMoreCount;
    JDBCInt64     commandCount;

    // Page Faults
    JDBCInt64     pageFaults;             // Page fault count
} JDBCMongoPerformanceInfo;

/**
 * @brief MongoDB recent query information (from system.profile)
 * @note Requires MongoDB profiling to be enabled (db.setProfilingLevel(2) for all queries)
 */
typedef struct {
    JDBCChar      opType[64];              // Operation type (query, insert, update, command, etc.)
    JDBCChar      ns[JDBC_MAX_STRING_LENGTH];      // Namespace (database.collection)
    JDBCChar      command[JDBC_MAX_SQL_LENGTH];     // Command/Query (JSON)
    JDBCChar      planSummary[JDBC_MAX_STRING_LENGTH]; // Execution plan summary
    JDBCChar      client[JDBC_MAX_STRING_LENGTH];  // Client address
    JDBCInt32     execTimeMs;              // Execution time (milliseconds)
    JDBCInt64     timestamp;               // Execution timestamp (epoch millis)
    JDBCInt32     docsReturned;            // Number of documents returned
    JDBCInt32     docsExamined;            // Number of documents examined
    JDBCInt32     keysExamined;            // Number of index keys examined
} JDBCMongoRecentQuery;

// ============================================================================
// MongoDB Session Monitor APIs
// ============================================================================

/**
 * @brief Get connection status summary
 *
 * @param sessionId Session handle
 * @param status Pointer to structure to receive connection status
 * @param errorInfo Error information structure
 * @return JDBC_TRUE on success, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_Mongo_GetConnectionStatus(
    JDBCSessionHandle sessionId,
    JDBCMongoConnectionStatus* status,
    JDBCErrorInfo* errorInfo
) JDBC_NOTHROW;

/**
 * @brief Get server status summary
 *
 * @param sessionId Session handle
 * @param status Pointer to structure to receive server status
 * @param errorInfo Error information structure
 * @return JDBC_TRUE on success, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_Mongo_GetServerStatus(
    JDBCSessionHandle sessionId,
    JDBCMongoServerStatus* status,
    JDBCErrorInfo* errorInfo
) JDBC_NOTHROW;

/**
 * @brief Get current running operations list
 *
 * @param sessionId Session handle
 * @param targetConnectionId Target connection ID to filter (0 for all connections)
 * @param activeOnly If true, only returns active operations
 * @param operations Operation info array (caller allocated)
 * @param maxCount Maximum array size
 * @param outCount Actual returned operation count
 * @param errorInfo Error information structure
 * @return JDBC_TRUE on success, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_Mongo_GetCurrentOperations(
    JDBCSessionHandle sessionId,
    JDBCInt64 targetConnectionId,
    JDBCBool activeOnly,
    JDBCMongoOperationInfo* operations,
    JDBCInt32 maxCount,
    JDBCInt32* outCount,
    JDBCErrorInfo* errorInfo
) JDBC_NOTHROW;

/**
 * @brief Get long running operations
 *
 * @param sessionId Session handle
 * @param targetConnectionId Target connection ID to filter (0 for all connections)
 * @param thresholdSeconds Threshold in seconds, returns operations running longer than this
 * @param operations Operation info array (caller allocated)
 * @param maxCount Maximum array size
 * @param outCount Actual returned operation count
 * @param errorInfo Error information structure
 * @return JDBC_TRUE on success, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_Mongo_GetLongRunningOperations(
    JDBCSessionHandle sessionId,
    JDBCInt64 targetConnectionId,
    JDBCInt32 thresholdSeconds,
    JDBCMongoOperationInfo* operations,
    JDBCInt32 maxCount,
    JDBCInt32* outCount,
    JDBCErrorInfo* errorInfo
) JDBC_NOTHROW;

/**
 * @brief Get operations waiting for lock
 *
 * @param sessionId Session handle
 * @param targetConnectionId Target connection ID to filter (0 for all connections)
 * @param operations Operation info array (caller allocated)
 * @param maxCount Maximum array size
 * @param outCount Actual returned operation count
 * @param errorInfo Error information structure
 * @return JDBC_TRUE on success, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_Mongo_GetWaitingForLockOperations(
    JDBCSessionHandle sessionId,
    JDBCInt64 targetConnectionId,
    JDBCMongoOperationInfo* operations,
    JDBCInt32 maxCount,
    JDBCInt32* outCount,
    JDBCErrorInfo* errorInfo
) JDBC_NOTHROW;

/**
 * @brief Get lock conflict information
 *
 * @param sessionId Session handle
 * @param targetConnectionId Target connection ID to filter (0 for all connections)
 * @param summary Pointer to lock conflict summary structure
 * @param blockers Lock holding operations array (caller allocated, can be NULL)
 * @param blockersMaxCount Maximum blockers array size
 * @param blockersCount Actual returned blockers count
 * @param waiters Lock waiting operations array (caller allocated, can be NULL)
 * @param waitersMaxCount Maximum waiters array size
 * @param waitersCount Actual returned waiters count
 * @param errorInfo Error information structure
 * @return JDBC_TRUE on success, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_Mongo_GetLockConflicts(
    JDBCSessionHandle sessionId,
    JDBCInt64 targetConnectionId,
    JDBCMongoLockConflictSummary* summary,
    JDBCMongoOperationInfo* blockers,
    JDBCInt32 blockersMaxCount,
    JDBCInt32* blockersCount,
    JDBCMongoOperationInfo* waiters,
    JDBCInt32 waitersMaxCount,
    JDBCInt32* waitersCount,
    JDBCErrorInfo* errorInfo
) JDBC_NOTHROW;

/**
 * @brief Get wait event summary
 *
 * @param sessionId Session handle
 * @param targetConnectionId Target connection ID to filter (0 for all connections)
 * @param summary Pointer to wait event summary structure
 * @param errorInfo Error information structure
 * @return JDBC_TRUE on success, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_Mongo_GetWaitEventSummary(
    JDBCSessionHandle sessionId,
    JDBCInt64 targetConnectionId,
    JDBCMongoWaitEventSummary* summary,
    JDBCErrorInfo* errorInfo
) JDBC_NOTHROW;

/**
 * @brief Get session count
 *
 * Use this to determine the array size before calling JDBC_Mongo_GetSessions.
 *
 * @param sessionId Session handle
 * @param count Pointer to receive session count
 * @param errorInfo Error information structure
 * @return JDBC_TRUE on success, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_Mongo_GetSessionCount(
    JDBCSessionHandle sessionId,
    JDBCInt32* count,
    JDBCErrorInfo* errorInfo
) JDBC_NOTHROW;

/**
 * @brief Get sessions list
 *
 * Each session's isActive field indicates whether the session is active.
 *
 * @param sessionId Session handle
 * @param enrichClientInfo If JDBC_TRUE, fills empty userId with client IP from $currentOp
 *                         If JDBC_FALSE, returns as-is (userId may be empty when auth is disabled)
 * @param sessions Session info array (caller allocated)
 * @param maxCount Maximum array size
 * @param outCount Actual returned session count
 * @param errorInfo Error information structure
 * @return JDBC_TRUE on success, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_Mongo_GetSessions(
    JDBCSessionHandle sessionId,
    JDBCBool enrichClientInfo,
    JDBCMongoSessionInfo* sessions,
    JDBCInt32 maxCount,
    JDBCInt32* outCount,
    JDBCErrorInfo* errorInfo
) JDBC_NOTHROW;

/**
 * @brief Get sessions by user
 *
 * @param sessionId Session handle
 * @param username Username
 * @param authDatabase Authentication database
 * @param sessions Session info array (caller allocated)
 * @param maxCount Maximum array size
 * @param outCount Actual returned session count
 * @param errorInfo Error information structure
 * @return JDBC_TRUE on success, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_Mongo_GetSessionsByUser(
    JDBCSessionHandle sessionId,
    const JDBCChar* username,
    const JDBCChar* authDatabase,
    JDBCMongoSessionInfo* sessions,
    JDBCInt32 maxCount,
    JDBCInt32* outCount,
    JDBCErrorInfo* errorInfo
) JDBC_NOTHROW;

/**
 * @brief Get replica set status
 *
 * @param sessionId Session handle
 * @param members Member info array (caller allocated)
 * @param maxCount Maximum array size
 * @param outCount Actual returned member count
 * @param errorInfo Error information structure
 * @return JDBC_TRUE on success, JDBC_FALSE on failure (also fails if not a replica set)
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_Mongo_GetReplicaSetStatus(
    JDBCSessionHandle sessionId,
    JDBCMongoReplSetMember* members,
    JDBCInt32 maxCount,
    JDBCInt32* outCount,
    JDBCErrorInfo* errorInfo
) JDBC_NOTHROW;

/**
 * @brief Get MongoDB process information
 *
 * @param sessionId Session handle
 * @param processInfo Pointer to structure to receive process info
 * @param errorInfo Error information structure
 * @return JDBC_TRUE on success, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_Mongo_GetProcessInfo(
    JDBCSessionHandle sessionId,
    JDBCMongoProcessInfo* processInfo,
    JDBCErrorInfo* errorInfo
) JDBC_NOTHROW;

/**
 * @brief Get MongoDB performance information
 *
 * @param sessionId Session handle
 * @param perfInfo Pointer to structure to receive performance info
 * @param errorInfo Error information structure
 * @return JDBC_TRUE on success, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_Mongo_GetPerformanceInfo(
    JDBCSessionHandle sessionId,
    JDBCMongoPerformanceInfo* perfInfo,
    JDBCErrorInfo* errorInfo
) JDBC_NOTHROW;

/**
 * @brief Get recent executed queries from system.profile
 *
 * Requires MongoDB profiling to be enabled on the target database:
 *   db.setProfilingLevel(2)        // Profile all operations
 *   db.setProfilingLevel(1, {slowms: 100})  // Profile slow operations only
 * Returns empty result (outCount=0) if profiling is not enabled.
 *
 * @param sessionId Session handle
 * @param targetConnectionId Target connection ID to filter (0 for all connections)
 * @param databaseName Target database name (NULL for default database)
 * @param queries Query info array (caller allocated)
 * @param maxCount Maximum array size
 * @param outCount Actual returned query count
 * @param errorInfo Error information structure
 * @return JDBC_TRUE on success, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_Mongo_GetRecentQueries(
    JDBCSessionHandle sessionId,
    JDBCInt64 targetConnectionId,
    const JDBCChar* databaseName,
    JDBCMongoRecentQuery* queries,
    JDBCInt32 maxCount,
    JDBCInt32* outCount,
    JDBCErrorInfo* errorInfo
) JDBC_NOTHROW;

// ============================================================================
// Session/Operation Kill APIs
// ============================================================================

/**
 * @brief Kill specific operation
 *
 * @param sessionId Session handle
 * @param opId Operation ID to kill
 * @param errorInfo Error information structure
 * @return JDBC_TRUE on success, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_Mongo_KillOperation(
    JDBCSessionHandle sessionId,
    JDBCInt64 opId,
    JDBCErrorInfo* errorInfo
) JDBC_NOTHROW;

/**
 * @brief Kill specific session by connection ID
 *
 * Finds the session UUID from $currentOp using the connection ID,
 * then executes killSessions command with the UUID.
 *
 * @param sessionId Session handle
 * @param targetConnectionId Target connection ID to kill
 * @param errorInfo Error information structure
 * @return JDBC_TRUE on success, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_Mongo_KillSession(
    JDBCSessionHandle sessionId,
    JDBCInt64 targetConnectionId,
    JDBCErrorInfo* errorInfo
) JDBC_NOTHROW;

/**
 * @brief Kill all sessions for a specific user
 *
 * @param sessionId Session handle
 * @param username Username to kill sessions for
 * @param authDatabase Authentication database
 * @param errorInfo Error information structure
 * @return JDBC_TRUE on success, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_Mongo_KillSessionsByUser(
    JDBCSessionHandle sessionId,
    const JDBCChar* username,
    const JDBCChar* authDatabase,
    JDBCErrorInfo* errorInfo
) JDBC_NOTHROW;

// ============================================================================
// Raw Command Execution (for advanced monitoring)
// ============================================================================

/**
 * @brief Execute MongoDB admin command (JSON format)
 *
 * Equivalent to db.runCommand()
 * Result is returned as JSON string
 *
 * @param sessionId Session handle
 * @param commandJson Command to execute (JSON string)
 * @param targetDatabase Target database (NULL defaults to admin)
 * @param resultJson Buffer to receive result
 * @param resultMaxLength Maximum result buffer size
 * @param errorInfo Error information structure
 * @return JDBC_TRUE on success, JDBC_FALSE on failure
 *
 * @example
 * // Get server status
 * JDBC_Mongo_RunCommand(session, "{\"serverStatus\": 1}", "admin", result, resultLen, &error);
 *
 * // Get current operations
 * JDBC_Mongo_RunCommand(session, "{\"currentOp\": 1, \"$all\": true}", "admin", result, resultLen, &error);
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_Mongo_RunCommand(
    JDBCSessionHandle sessionId,
    const JDBCChar* commandJson,
    const JDBCChar* targetDatabase,
    JDBCChar* resultJson,
    JDBCSize resultMaxLength,
    JDBCErrorInfo* errorInfo
) JDBC_NOTHROW;

/**
 * @brief Execute MongoDB aggregation pipeline (JSON format)
 *
 * Execute aggregation on admin database for $currentOp etc.
 *
 * @param sessionId Session handle
 * @param pipelineJson Aggregation pipeline (JSON array string)
 * @param targetDatabase Target database (NULL defaults to admin)
 * @param resultJson Buffer to receive result
 * @param resultMaxLength Maximum result buffer size
 * @param errorInfo Error information structure
 * @return JDBC_TRUE on success, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_Mongo_RunAggregation(
    JDBCSessionHandle sessionId,
    const JDBCChar* pipelineJson,
    const JDBCChar* targetDatabase,
    JDBCChar* resultJson,
    JDBCSize resultMaxLength,
    JDBCErrorInfo* errorInfo
) JDBC_NOTHROW;


// ============================================================================
// MongoDB BSON Document Validation APIs
// ============================================================================

/**
 * @brief Validation result structure for MongoDB BSON documents
 */
typedef struct {
    JDBCBool      isValid;                                    // JDBC_TRUE if valid, JDBC_FALSE if invalid
    JDBCChar      errorMessage[JDBC_MAX_ERROR_MESSAGE_LENGTH];  // Detailed error message
    JDBCChar      errorField[JDBC_MAX_STRING_LENGTH];           // Field name where error occurred (if applicable)
    JDBCChar      errorType[JDBC_MAX_STRING_LENGTH];            // BSON type that caused error (if applicable)
    JDBCInt32     errorPosition;                              // Position in JSON string where error occurred
} JDBCMongoValidationResult;

/**
 * @brief Validate MongoDB BSON document (Extended JSON format)
 *
 * Validates a JSON document against MongoDB Extended JSON v2 specification.
 * Checks all BSON types including:
 * - ObjectId ($oid): 24 hex characters
 * - Binary ($binary): valid Base64 and subType
 * - Date ($date): ISO-8601 format or $numberLong
 * - Timestamp ($timestamp): t and i fields as uint32
 * - Regular Expression ($regularExpression): pattern and options
 * - Decimal128 ($numberDecimal): valid decimal string
 * - Int32 ($numberInt): valid 32-bit integer string
 * - Int64 ($numberLong): valid 64-bit integer string
 * - Double ($numberDouble): valid double string
 * - MinKey/MaxKey ($minKey/$maxKey): value must be 1
 * - Undefined ($undefined): value must be true
 * - DBPointer ($dbPointer): $ref and $id fields
 * - Symbol ($symbol): string value
 * - JavaScript ($code): code string
 * - JavaScript with Scope ($code, $scope): code and scope document
 *
 * @param jsonDocument JSON document string to validate
 * @param errorInfo Error information structure (contains validation error details)
 * @return JDBC_TRUE if valid, JDBC_FALSE if invalid
 *
 * @note Custom fields like "database" are treated as normal string fields and will pass validation.
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_ValidateMongoDocument(
    const JDBCChar* jsonDocument,
    JDBCErrorInfo* errorInfo
) JDBC_NOTHROW;

/**
 * @brief Validate MongoDB BSON document with detailed result
 *
 * Same as JDBC_ValidateMongoDocument but returns detailed validation result
 * including the field name and type where the error occurred.
 *
 * @param jsonDocument JSON document string to validate
 * @param result Pointer to JDBCMongoValidationResult structure to receive detailed result
 * @return JDBC_TRUE if valid, JDBC_FALSE if invalid
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_ValidateMongoDocumentEx(
    const JDBCChar* jsonDocument,
    JDBCMongoValidationResult* result
) JDBC_NOTHROW;

/**
 * @brief Validate MongoDB BSON document with strict Extended JSON type checking
 *
 * Performs additional validation for common mistakes that bson library doesn't catch:
 * - Case sensitivity: $minkey should be $minKey, $maxkey should be $maxKey
 * - Invalid type names that look like Extended JSON but are misspelled
 * - Value format validation for all Extended JSON types
 *
 * @param jsonDocument JSON document string to validate
 * @param errorInfo Error information structure (contains validation error details)
 * @return JDBC_TRUE if valid, JDBC_FALSE if invalid
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_ValidateMongoDocumentStrict(
    const JDBCChar* jsonDocument,
    JDBCErrorInfo* errorInfo
) JDBC_NOTHROW;

/**
 * @brief Validate MongoDB BSON document with strict checking and detailed result
 *
 * Combines strict validation with detailed result information.
 *
 * @param jsonDocument JSON document string to validate
 * @param result Pointer to JDBCMongoValidationResult structure to receive detailed result
 * @return JDBC_TRUE if valid, JDBC_FALSE if invalid
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_ValidateMongoDocumentStrictEx(
    const JDBCChar* jsonDocument,
    JDBCMongoValidationResult* result
) JDBC_NOTHROW;

/**
 * @brief Get list of supported MongoDB Extended JSON types
 *
 * Returns a comma-separated list of all supported Extended JSON type names.
 * Useful for documentation and debugging purposes.
 *
 * @return Comma-separated string of type names (e.g., "$oid,$binary,$date,...")
 *         The returned string is statically allocated and should not be freed.
 */
JDBC_EXPORT const JDBCChar* JDBC_CALL JDBC_GetSupportedMongoExtendedJsonTypes() JDBC_NOTHROW;

/**
 * @brief Single validation error structure for multi-error validation
 */
typedef struct {
    JDBCChar      errorMessage[JDBC_MAX_ERROR_MESSAGE_LENGTH];  // Detailed error message
    JDBCChar      errorType[JDBC_MAX_STRING_LENGTH];            // BSON type that caused error
    JDBCInt32     errorPosition;                              // Position in JSON string (-1 if unknown)
} JDBCMongoValidationError;

/**
 * @brief Validate MongoDB BSON document and return ALL errors found (dynamically allocated)
 *
 * Unlike JDBC_ValidateMongoDocumentStrictEx which returns only the first error,
 * this function collects all validation errors and dynamically allocates an array.
 * The caller must free the returned array using JDBC_FreeMongoValidationErrors().
 *
 * @param jsonDocument JSON document string to validate
 * @param outErrors Pointer to receive dynamically allocated error array (set to NULL if no errors)
 * @param outErrorCount Pointer to receive the number of errors found
 * @param errorInfo General error information (for API-level errors like null params)
 * @return JDBC_TRUE if validation succeeded (outErrorCount will be 0), JDBC_FALSE if errors found or API error
 *
 * @example
 * @code
 *   JDBCMongoValidationError* errors = NULL;
 *   JDBCInt32 errorCount = 0;
 *   JDBCErrorInfo errorInfo;
 *
 *   JDBCBool isValid = JDBC_ValidateMongoDocumentAllErrors(
 *       jsonDocument, &errors, &errorCount, &errorInfo);
 *
 *   if (isValid) {
 *       printf("Document is valid!\n");
 *   } else {
 *       printf("Found %d errors:\n", errorCount);
 *       for (int i = 0; i < errorCount; i++) {
 *           printf("  [%d] %s (type: %s, position: %d)\n",
 *                  i+1, errors[i].errorMessage,
 *                  errors[i].errorType, errors[i].errorPosition);
 *       }
 *       // MUST free the error array
 *       JDBC_FreeMongoValidationErrors(errors);
 *   }
 * @endcode
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_ValidateMongoDocumentAllErrors(
    const JDBCChar* jsonDocument,
    JDBCMongoValidationError** outErrors,
    JDBCInt32* outErrorCount,
    JDBCErrorInfo* errorInfo
) JDBC_NOTHROW;

/**
 * @brief Free the error array allocated by JDBC_ValidateMongoDocumentAllErrors
 *
 * @param errors Error array to free (can be NULL, will be safely ignored)
 */
JDBC_EXPORT void JDBC_CALL JDBC_FreeMongoValidationErrors(
    JDBCMongoValidationError* errors
) JDBC_NOTHROW;

/**
 * @brief Set limit for MongoDB query at Statement level
 *
 * Sets a default limit value that will be applied to find/aggregate queries
 * if the user's query does not already specify a limit.
 *
 * @param stmtHandle MongoDB statement handle
 * @param limit Maximum number of documents to return (0 to disable)
 * @param errorInfo Error information structure
 * @return JDBC_TRUE on success, JDBC_FALSE on failure
 *
 * @note Only applies to find and aggregate operations
 * @note User's query limit takes precedence over this setting
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_SetMongoQueryLimit(
    JDBCStatementHandle stmtHandle,
    JDBCInt32 limit,
    JDBCErrorInfo* errorInfo
) JDBC_NOTHROW;

/**
 * @brief Set skip for MongoDB query at Statement level
 *
 * Sets a default skip value that will be applied to find/aggregate queries
 * if the user's query does not already specify a skip.
 *
 * @param stmtHandle MongoDB statement handle
 * @param skip Number of documents to skip (0 to disable)
 * @param errorInfo Error information structure
 * @return JDBC_TRUE on success, JDBC_FALSE on failure
 *
 * @note Only applies to find and aggregate operations
 * @note User's query skip takes precedence over this setting
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_SetMongoQuerySkip(
    JDBCStatementHandle stmtHandle,
    JDBCInt32 skip,
    JDBCErrorInfo* errorInfo
) JDBC_NOTHROW;

/**
 * @brief Set sort for MongoDB query at Statement level
 *
 * Sets a default sort specification that will be applied to find/aggregate queries
 * if the user's query does not already specify a sort.
 *
 * @param stmtHandle MongoDB statement handle
 * @param sortJson JSON string specifying sort order (e.g., "{\"createdAt\": -1}")
 *                 Pass NULL or empty string to disable
 * @param errorInfo Error information structure
 * @return JDBC_TRUE on success, JDBC_FALSE on failure
 *
 * @note Only applies to find and aggregate operations
 * @note User's query sort takes precedence over this setting
 *
 * @example
 * @code
 *   // Sort by createdAt descending
 *   JDBC_SetMongoQuerySort(stmtHandle, "{\"createdAt\": -1}", &errorInfo);
 *
 *   // Sort by multiple fields
 *   JDBC_SetMongoQuerySort(stmtHandle, "{\"status\": 1, \"createdAt\": -1}", &errorInfo);
 * @endcode
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_SetMongoQuerySort(
    JDBCStatementHandle stmtHandle,
    const JDBCChar* sortJson,
    JDBCErrorInfo* errorInfo
) JDBC_NOTHROW;

/**
 * @brief Clear all MongoDB query options set at Statement level
 *
 * Resets limit, skip, and sort settings for the specified statement.
 *
 * @param stmtHandle MongoDB statement handle
 */
JDBC_EXPORT void JDBC_CALL JDBC_ClearMongoQueryOptions(
    JDBCStatementHandle stmtHandle
) JDBC_NOTHROW;

// ============================================================================
// MongoDB USE Database
// ============================================================================

/**
 * @brief Change the default database for a MongoDB session.
 *
 * Equivalent to MongoDB Shell "use <database>" command.
 * This is a client-side operation only — no server communication occurs.
 * After calling this, all subsequent queries without explicit database
 * specification will use the new default database.
 *
 * @param sessionId    Session handle
 * @param databaseName New default database name
 * @param errorInfo    Error information (optional)
 * @return JDBC_TRUE on success, JDBC_FALSE on failure
 *
 * @code
 * JDBC_Mongo_UseDatabase(session, "admin", &errorInfo);
 * // Now all queries will target "admin" database by default
 * @endcode
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_Mongo_UseDatabase(
    JDBCSessionHandle sessionId,
    const JDBCChar* databaseName,
    JDBCErrorInfo* errorInfo
) JDBC_NOTHROW;

#ifdef __cplusplus
}
#endif
