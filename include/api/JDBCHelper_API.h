/**
 * @file JDBCHelper_API.h
 * @brief Main API for JDBCHelper library
 */

#pragma once
#include "../common/JDBCDefines.h"
#include "../common/JDBCStructs.h"
#include "../common/JDBCEnums.h"
#include "JDBCHelper_Callable_API.h"
#include "JDBCHelper_Prepared_API.h"
#include "JDBCHelper_ResultSet_API.h"
#include "JDBCHelper_Parameter_API.h"
#include "JDBCHelper_Statement_API.h"
#include "JDBCHelper_Warning_API.h"
#include "JDBCHelper_Lob_API.h"
#include "JDBCHelper_Utility_API.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Initialize JDBCHelper library
 * @return JDBC_TRUE on success, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_InitializeLibrary() JDBC_NOTHROW;

/**
 * @brief Cleanup JDBCHelper library
 */
JDBC_EXPORT void JDBC_CALL JDBC_CleanupLibrary() JDBC_NOTHROW;

/**
 * @brief Get library version
 * @return Version string
 */
JDBC_EXPORT const JDBCChar* JDBC_CALL JDBC_GetLibraryVersion() JDBC_NOTHROW;

/**
 * @brief Check if library is initialized
 * @return JDBC_TRUE if initialized, JDBC_FALSE otherwise
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_IsLibraryInitialized() JDBC_NOTHROW;

/**
 * @brief Get JVM pointer for external library use (e.g., SSHTunneling)
 * 
 * Returns the JavaVM pointer managed by JDBCHelper.
 * External libraries can use this to attach to the same JVM instance.
 * Only valid after JDBC_InitializeLibrary() has been called.
 * 
 * @return void* JavaVM pointer (cast to JavaVM* in JNI code), nullptr if not initialized
 */
JDBC_EXPORT void* JDBC_CALL JDBC_GetJavaVM() JDBC_NOTHROW;

/**
 * @brief Add JDBC driver JAR path
 * @param jarPath Path to JDBC driver JAR file
 * @return JDBC_TRUE on success, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_AddJDBCDriverPath(const JDBCChar* jarPath) JDBC_NOTHROW;

/**
 * @brief Clear all JDBC driver paths
 */
JDBC_EXPORT void JDBC_CALL JDBC_ClearJDBCDriverPaths() JDBC_NOTHROW;

/**
 * @brief Create new database session
 * @param connInfo Connection information structure
 * @param errorInfo Error information structure
 * @return Session handle on success, 0 on failure
 */
JDBC_EXPORT JDBCSessionHandle JDBC_CALL JDBC_CreateSession(const JDBCConnectionInfo* connInfo, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Close database session
 * @param sessionId Session handle to close
 * @param errorInfo Error information structure
 * @return JDBC_TRUE on success, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_CloseSession(JDBCSessionHandle sessionId, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Get database metadata information
 * @param sessionId Session handle
 * @param metadata Pointer to JDBCDatabaseMetadata structure to fill
 * @param errorInfo Error information structure
 * @return JDBC_TRUE on success, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_GetDatabaseInfo(JDBCSessionHandle sessionId, JDBCDatabaseMetadata* metadata, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Test database connection
 * @param connInfo Connection information structure
 * @param errorInfo Error information structure
 * @return JDBC_TRUE on success, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_TestConnection(const JDBCConnectionInfo* connInfo, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Test database connection using adapter-based approach
 * @param adapterHandle Adapter handle for specific database type
 * @param connInfo Connection information structure
 * @param errorInfo Error information structure
 * @return JDBC_TRUE on success, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_TestAdapterConnection(JDBCAdapterHandle adapterHandle, const JDBCConnectionInfo* connInfo, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Test database connection by creating temporary adapter
 * @param databaseType Database type for adapter creation
 * @param connInfo Connection information structure
 * @param errorInfo Error information structure
 * @return JDBC_TRUE on success, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_TestConnectionWithAdapter(JDBCDatabaseType databaseType, const JDBCConnectionInfo* connInfo, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Check if session is valid
 * @param sessionId Session handle to check
 * @return JDBC_TRUE if valid, JDBC_FALSE otherwise
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_IsValidSession(JDBCSessionHandle sessionId) JDBC_NOTHROW;

/**
 * @brief Check if session is connected
 * @param sessionId Session handle to check
 * @return JDBC_TRUE if connected, JDBC_FALSE otherwise
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_IsSessionConnected(JDBCSessionHandle sessionId) JDBC_NOTHROW;

/**
 * @brief Check if a session's database connection is truly alive by communicating with the server.
 *
 * For JDBC: calls Connection.isValid(timeoutSeconds)
 * For MongoDB: runs {ping: 1} command
 * Unlike JDBC_IsSessionConnected which only checks local state, this API actually
 * verifies the connection by communicating with the database server.
 *
 * @param sessionId Session handle to check
 * @param timeoutSeconds Timeout in seconds for the check (0 = default 3 seconds)
 * @return JDBC_TRUE if the database connection is alive, JDBC_FALSE otherwise
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_IsSessionAlive(JDBCSessionHandle sessionId, JDBCInt32 timeoutSeconds) JDBC_NOTHROW;

/**
 * @brief Get active session count
 * @return Number of active sessions
 */
JDBC_EXPORT JDBCInt32 JDBC_CALL JDBC_GetActiveSessionCount() JDBC_NOTHROW;

/**
 * @brief Check if JVM is initialized
 * @return JDBC_TRUE if initialized, JDBC_FALSE otherwise
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_IsJVMInitialized() JDBC_NOTHROW;

/**
 * @brief Check JVM health status
 * @return JDBC_TRUE if healthy, JDBC_FALSE otherwise
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_IsJVMHealthy() JDBC_NOTHROW;

// ============================================================================
// SQL Execution APIs

// ============================================================================
// PreparedStatement APIs

// ============================================================================
// Prepared Statement String-based Time/Date/Timestamp Functions (Convenience Functions)

// ============================================================================
// Session-based Parameter Binding Functions (for Direct Function Calls)

// ============================================================================
// Callable Statement Parameter Binding Functions

// ============================================================================
// Auto String Conversion Parameter Binding Functions

// ============================================================================
// Smart Auto Conversion Parameter Binding Functions (Variant-based)

// ============================================================================
// Callable Statement Time/Date/Timestamp Parameter Functions

// ============================================================================
// Callable Statement Management Functions

// ============================================================================
// Callable Statement String-based Time/Date/Timestamp Functions (Convenience Functions)

// ============================================================================
// ResultSet APIs

// ============================================================================
// Transaction Control APIs

// ============================================================================
// Batch Processing APIs

// ============================================================================
// PreparedStatement Batch Processing APIs

// ============================================================================
// CallableStatement Batch Processing APIs

// ============================================================================
// Parameter Clear APIs

// ============================================================================
// CallableStatement APIs

// ============================================================================
// CallableStatement ResultSet APIs

// ============================================================================
// PreparedStatement ResultSet and UpdateCount APIs

// ============================================================================
// Multi ResultSet APIs
// ============================================================================
/**
 * @brief Move to next result set for Statement
 * @param statementId Statement handle
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if more results available, JDBC_FALSE otherwise
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_GetMoreResults(JDBCStatementHandle statementId, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Move to next result set with close option for Statement
 * @param statementId Statement handle
 * @param closeOption Close option (JDBC_CLOSE_CURRENT_RESULT, JDBC_KEEP_CURRENT_RESULT, JDBC_CLOSE_ALL_RESULTS)
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if more results available, JDBC_FALSE otherwise
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_GetMoreResultsWithClose(JDBCStatementHandle statementId, JDBCInt32 closeOption, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Check if Statement has current ResultSet
 * @param statementId Statement handle
 * @return JDBC_TRUE if current result is a ResultSet, JDBC_FALSE otherwise
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_HasCurrentResultSet(JDBCStatementHandle statementId) JDBC_NOTHROW;

/**
 * @brief Get ResultSet from Statement after execute()
 * @param statementId Statement handle
 * @param errorInfo Error information structure
 * @return ResultSet handle on success, 0 if no ResultSet available or on error
 */
JDBC_EXPORT JDBCResultSetHandle JDBC_CALL JDBC_GetResultSet(JDBCStatementHandle statementId, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Get current update count from Statement
 * @param statementId Statement handle
 * @param errorInfo Error information structure
 * @return Update count on success, -1 on failure or no update count available
 */
JDBC_EXPORT JDBCInt32 JDBC_CALL JDBC_GetCurrentUpdateCount(JDBCStatementHandle statementId, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

// ============================================================================
// NonQuery Execution APIs

// ============================================================================
// Database-Specific Feature APIs

// ============================================================================
// Memory Management API
// ============================================================================

// ============================================================================
// Logging API

// ============================================================================
// String Utility Functions

// ============================================================================
// Database Adapter API - Complete workflow implementation
// ============================================================================

/**
 * @brief Create database adapter for specified database type
 * @param databaseType Database type (see JDBCDatabaseType enum)
 * @param errorInfo Error information output
 * @return Adapter handle on success, 0 on failure
 */
JDBC_EXPORT JDBCAdapterHandle JDBC_CALL JDBC_CreateAdapter(JDBCDatabaseType databaseType, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Destroy database adapter
 * @param adapterHandle Adapter handle
 * @param errorInfo Error information output
 * @return JDBC_TRUE on success, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_DestroyAdapter(JDBCAdapterHandle adapterHandle, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Create database session using adapter
 * @param adapterHandle Adapter handle
 * @param connectionInfo Connection information structure
 * @param errorInfo Error information output
 * @return Session handle on success, 0 on failure
 */
JDBC_EXPORT JDBCSessionHandle JDBC_CALL JDBC_CreateAdapterSession(
    JDBCAdapterHandle adapterHandle,
    const JDBCConnectionInfo* connectionInfo,
    JDBCErrorInfo* errorInfo
) JDBC_NOTHROW;

/**
 * @brief Execute query with adapter-based pagination
 * @param adapterHandle Adapter handle
 * @param sessionHandle Session handle
 * @param sql SQL query
 * @param options Query execution options (nullable)
 * @param errorInfo Error information output
 * @return ResultSet handle on success, 0 on failure
 */
JDBC_EXPORT JDBCResultSetHandle JDBC_CALL JDBC_ExecuteAdapterQuery(
    JDBCAdapterHandle adapterHandle,
    JDBCSessionHandle sessionHandle,
    const JDBCChar* sql,
    const JDBCQueryOptions* options,
    JDBCErrorInfo* errorInfo
) JDBC_NOTHROW;

/**
 * @brief Create pagination cursor for result set
 * @param adapterHandle Adapter handle
 * @param resultSetHandle ResultSet handle
 * @param pageSize Number of rows per page
 * @param errorInfo Error information output
 * @return Pagination cursor handle on success, 0 on failure
 */
JDBC_EXPORT JDBCPaginationCursorHandle JDBC_CALL JDBC_CreatePaginationCursor(
    JDBCAdapterHandle adapterHandle,
    JDBCResultSetHandle resultSetHandle,
    JDBCInt32 pageSize,
    JDBCErrorInfo* errorInfo
) JDBC_NOTHROW;

/**
 * @brief Fetch next page using pagination cursor
 * @param cursorHandle Pagination cursor handle
 * @param errorInfo Error information output
 * @return Number of rows fetched, 0 if no more data or error
 */
JDBC_EXPORT JDBCInt32 JDBC_CALL JDBC_FetchNextPage(
    JDBCPaginationCursorHandle cursorHandle,
    JDBCErrorInfo* errorInfo
) JDBC_NOTHROW;

/**
 * @brief Create streaming handler for large result sets
 * @param resultSetHandle ResultSet handle
 * @param errorInfo Error information output
 * @return Streaming handler handle on success, 0 on failure
 */
JDBC_EXPORT JDBCStreamingHandlerHandle JDBC_CALL JDBC_CreateStreamingHandler(
    JDBCResultSetHandle resultSetHandle,
    JDBCErrorInfo* errorInfo
) JDBC_NOTHROW;

/**
 * @brief Enable streaming with specified fetch size
 * @param handlerHandle Streaming handler handle
 * @param fetchSize Fetch size for streaming
 * @param errorInfo Error information output
 * @return JDBC_TRUE on success, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_EnableStreaming(
    JDBCStreamingHandlerHandle handlerHandle,
    JDBCInt32 fetchSize,
    JDBCErrorInfo* errorInfo
) JDBC_NOTHROW;

/**
 * @brief Process next chunk in streaming mode
 * @param handlerHandle Streaming handler handle
 * @param chunkSize Number of rows to process
 * @param errorInfo Error information output
 * @return Number of rows processed, 0 if no more data or error
 */
JDBC_EXPORT JDBCInt32 JDBC_CALL JDBC_ProcessStreamingChunk(
    JDBCStreamingHandlerHandle handlerHandle,
    JDBCInt32 chunkSize,
    JDBCErrorInfo* errorInfo
) JDBC_NOTHROW;

/**
 * @brief Get adapter fetch size recommendations
 * @param adapterHandle Adapter handle
 * @param errorInfo Error information output
 * @return Allocated string with recommendations, NULL on failure
 * @note The returned string is dynamically allocated. Caller must free() the result.
 */
JDBC_EXPORT JDBCChar* JDBC_CALL JDBC_GetFetchSizeRecommendations(
    JDBCAdapterHandle adapterHandle,
    JDBCErrorInfo* errorInfo
) JDBC_NOTHROW;

/**
 * @brief Check if adapter supports OFFSET in pagination
 * @param adapterHandle Adapter handle
 * @param errorInfo Error information output
 * @return JDBC_TRUE if supported, JDBC_FALSE otherwise
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_CheckOffsetSupport(
    JDBCAdapterHandle adapterHandle,
    JDBCErrorInfo* errorInfo
) JDBC_NOTHROW;

/**
 * @brief Get pagination performance notes for adapter
 * @param adapterHandle Adapter handle
 * @param buffer Output buffer for notes
 * @param bufferSize Size of buffer
 * @param errorInfo Error information output
 * @return JDBC_TRUE on success, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_GetPaginationPerformanceNotes(
    JDBCAdapterHandle adapterHandle,
    JDBCChar* buffer,
    JDBCInt32 bufferSize,
    JDBCErrorInfo* errorInfo
) JDBC_NOTHROW;

/**
 * @brief Destroy streaming handler
 * @param handlerHandle Streaming handler handle
 * @param errorInfo Error information output
 * @return JDBC_TRUE on success, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_DestroyStreamingHandler(
    JDBCStreamingHandlerHandle handlerHandle,
    JDBCErrorInfo* errorInfo
) JDBC_NOTHROW;

/**
 * @brief Configure statement for pagination
 * @param adapterHandle Adapter handle
 * @param sessionHandle Session handle
 * @param sql SQL statement
 * @param maxRows Maximum rows to fetch
 * @param fetchSize Fetch size
 * @param errorInfo Error information output
 * @return JDBC_TRUE on success, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_ConfigureStatementForPagination(
    JDBCAdapterHandle adapterHandle,
    JDBCSessionHandle sessionHandle,
    const JDBCChar* sql,
    JDBCInt32 maxRows,
    JDBCInt32 fetchSize,
    JDBCErrorInfo* errorInfo
) JDBC_NOTHROW;

/**
 * @brief Destroy pagination cursor (return type corrected)
 * @param cursorHandle Pagination cursor handle
 * @param errorInfo Error information output
 */
JDBC_EXPORT void JDBC_CALL JDBC_DestroyPaginationCursor(
    JDBCPaginationCursorHandle cursorHandle,
    JDBCErrorInfo* errorInfo
) JDBC_NOTHROW;

// ============================================================================
// Adapter-based Statement Management APIs

// ============================================================================
// Adapter-based Metadata APIs
// ============================================================================

/**
 * @brief Get database metadata using adapter
 * @param adapterHandle Adapter handle
 * @param sessionHandle Session handle
 * @param metadataType Type of metadata to retrieve
 * @param params Optional parameters for metadata query
 * @param errorInfo Error information output
 * @return ResultSet handle containing metadata on success, 0 on failure
 */
JDBC_EXPORT JDBCResultSetHandle JDBC_CALL JDBC_GetAdapterDatabaseMetadata(
    JDBCAdapterHandle adapterHandle,
    JDBCSessionHandle sessionHandle,
    JDBCMetadataType metadataType,
    const JDBCChar* params,
    JDBCErrorInfo* errorInfo
) JDBC_NOTHROW;

/**
 * @brief Get table metadata using adapter
 * @param adapterHandle Adapter handle
 * @param sessionHandle Session handle
 * @param catalogName Catalog name (can be NULL)
 * @param schemaName Schema name (can be NULL)
 * @param tableName Table name pattern
 * @param tableTypes Array of table types (can be NULL)
 * @param errorInfo Error information output
 * @return ResultSet handle containing table metadata on success, 0 on failure
 */
JDBC_EXPORT JDBCResultSetHandle JDBC_CALL JDBC_GetAdapterTableMetadata(
    JDBCAdapterHandle adapterHandle,
    JDBCSessionHandle sessionHandle,
    const JDBCChar* catalogName,
    const JDBCChar* schemaName,
    const JDBCChar* tableName,
    const JDBCChar* tableTypes,
    JDBCErrorInfo* errorInfo
) JDBC_NOTHROW;

/**
 * @brief Get column metadata using adapter
 * @param adapterHandle Adapter handle
 * @param sessionHandle Session handle
 * @param catalogName Catalog name (can be NULL)
 * @param schemaName Schema name (can be NULL)
 * @param tableName Table name
 * @param columnName Column name pattern (can be NULL for all columns)
 * @param errorInfo Error information output
 * @return ResultSet handle containing column metadata on success, 0 on failure
 */
JDBC_EXPORT JDBCResultSetHandle JDBC_CALL JDBC_GetAdapterColumnMetadata(
    JDBCAdapterHandle adapterHandle,
    JDBCSessionHandle sessionHandle,
    const JDBCChar* catalogName,
    const JDBCChar* schemaName,
    const JDBCChar* tableName,
    const JDBCChar* columnName,
    JDBCErrorInfo* errorInfo
) JDBC_NOTHROW;

// ============================================================================
// Statement Error Information APIs
// ============================================================================

/**
 * @brief Get last error information for a statement or prepared statement
 * @param statementId Statement or prepared statement handle
 * @param errorInfo Error information structure to be filled with last error
 * @return JDBC_TRUE if error information was retrieved, JDBC_FALSE if no error exists
 *
 * This function retrieves the last SQLException that occurred for the given
 * statement handle. The errorInfo structure will be populated with:
 * - errorCode: Native error code from the database driver
 * - sqlState: Standard SQL state code (e.g., "08003", "42000")
 * - errorMessage: Detailed error message from the database
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_GetStatementLastError(JDBCStatementHandle statementId, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

// ============================================================================
// Utility Parsing Functions for Date/Time/Timestamp

// ============================================================================
// Session Resource Monitoring API
// For tracking unclosed Statement/ResultSet handles per session
// ============================================================================

/**
 * @brief Get count of unclosed Statement handles for a session
 * @param sessionId Session handle
 * @return Number of open PreparedStatement/CallableStatement handles
 *
 * This function returns the count of statements that were created via
 * JDBC_CreatePreparedStatement or JDBC_CreateCallableStatement and have not
 * been closed yet. Useful for detecting resource leaks before operations
 * that require exclusive access (e.g., schema refresh in Vertica).
 */
JDBC_EXPORT JDBCInt32 JDBC_CALL JDBC_GetOpenStatementCount(JDBCSessionHandle sessionId) JDBC_NOTHROW;

/**
 * @brief Get count of unclosed ResultSet handles for a session
 * @param sessionId Session handle
 * @return Number of open ResultSet handles
 *
 * This function returns the count of result sets that were created via
 * JDBC_ExecuteQuery, JDBC_GetPreparedResultSet, or JDBC_GetCallableResultSet
 * and have not been closed yet.
 */
JDBC_EXPORT JDBCInt32 JDBC_CALL JDBC_GetOpenResultSetCount(JDBCSessionHandle sessionId) JDBC_NOTHROW;

/**
 * @brief Get array of unclosed Statement handles for a session
 * @param sessionId Session handle
 * @param outHandles Pointer to array that will receive statement handles
 * @param arraySize Size of the outHandles array
 * @param actualCount Pointer to receive actual number of handles returned
 * @return JDBC_TRUE on success, JDBC_FALSE on failure
 *
 * Usage:
 * @code
 *   JDBCInt32 count = JDBC_GetOpenStatementCount(sessionId);
 *   JDBCStatementHandle* handles = malloc(count * sizeof(JDBCStatementHandle));
 *   JDBCInt32 actualCount;
 *   JDBC_GetOpenStatementHandles(sessionId, handles, count, &actualCount);
 *   // Use handles to close specific statements
 *   for (int i = 0; i < actualCount; i++) {
 *       JDBC_ClosePreparedStatement(handles[i], NULL);
 *   }
 *   free(handles);
 * @endcode
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_GetOpenStatementHandles(JDBCSessionHandle sessionId,
                                                      JDBCStatementHandle* outHandles,
                                                      JDBCInt32 arraySize,
                                                      JDBCInt32* actualCount) JDBC_NOTHROW;

/**
 * @brief Get array of unclosed ResultSet handles for a session
 * @param sessionId Session handle
 * @param outHandles Pointer to array that will receive ResultSet handles
 * @param arraySize Size of the outHandles array
 * @param actualCount Pointer to receive actual number of handles returned
 * @return JDBC_TRUE on success, JDBC_FALSE on failure
 *
 * Usage:
 * @code
 *   JDBCInt32 count = JDBC_GetOpenResultSetCount(sessionId);
 *   JDBCResultSetHandle* handles = malloc(count * sizeof(JDBCResultSetHandle));
 *   JDBCInt32 actualCount;
 *   JDBC_GetOpenResultSetHandles(sessionId, handles, count, &actualCount);
 *   // Use handles to close specific result sets
 *   for (int i = 0; i < actualCount; i++) {
 *       JDBC_CloseResultSet(handles[i]);
 *   }
 *   free(handles);
 * @endcode
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_GetOpenResultSetHandles(JDBCSessionHandle sessionId,
                                                      JDBCResultSetHandle* outHandles,
                                                      JDBCInt32 arraySize,
                                                      JDBCInt32* actualCount) JDBC_NOTHROW;

/**
 * @brief Check if session has any unclosed resources
 * @param sessionId Session handle
 * @return JDBC_TRUE if there are unclosed statements or result sets, JDBC_FALSE otherwise
 *
 * This is a convenience function equivalent to:
 * (JDBC_GetOpenStatementCount(sessionId) > 0 || JDBC_GetOpenResultSetCount(sessionId) > 0)
 *
 * Useful for quick checks before operations that require clean state:
 * @code
 *   if (JDBC_HasUnclosedResources(sessionId)) {
 *       // Show warning to user: "Please close all query windows before refreshing schema"
 *       return JDBC_FALSE;
 *   }
 *   // Proceed with schema refresh
 * @endcode
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_HasUnclosedResources(JDBCSessionHandle sessionId) JDBC_NOTHROW;

/**
 * @brief Get detailed resource status string for a session
 * @param sessionId Session handle
 * @return Formatted string describing resource status (e.g., "Session 123: 2 open statements, 1 open resultsets")
 *
 * The returned string is valid until the next call to this function or until
 * the library is cleaned up. Do not free the returned pointer.
 *
 * This function is mainly for debugging and logging purposes.
 */
JDBC_EXPORT const JDBCChar* JDBC_CALL JDBC_GetSessionResourceStatus(JDBCSessionHandle sessionId) JDBC_NOTHROW;

#ifdef __cplusplus
}
#endif
