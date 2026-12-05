#pragma once

/**
 * @file JDBCHelper_Callable_API.h
 * @brief Callable Statement API declarations
 *
 * Extracted from JDBCHelper_API.h for modularity.
 * Contains all CallableStatement, OutParameter, and related functions.
 */

#ifndef JDBC_JDBC_CALLABLE_API_H
#define JDBC_JDBC_CALLABLE_API_H

#include "../common/JDBCDefines.h"
#include "../common/JDBCStructs.h"
#include "../common/JDBCEnums.h"

#ifdef __cplusplus
extern "C" {
#endif

// ============================================================================
// Callable Statement APIs
// ============================================================================

/**
 * @brief Set integer parameter value for callable statement (automatic type conversion)
 * @param callableId Callable statement handle
 * @param paramIndex Parameter index (1-based)
 * @param value Integer value
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_SetCallableParameterInt(JDBCCallableHandle callableId, JDBCInt32 paramIndex, JDBCInt32 value, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Set long integer parameter value for callable statement (automatic type conversion)
 * @param callableId Callable statement handle
 * @param paramIndex Parameter index (1-based)
 * @param value Long integer value
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_SetCallableParameterLong(JDBCCallableHandle callableId, JDBCInt32 paramIndex, JDBCInt64 value, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Set double parameter value for callable statement (automatic type conversion)
 * @param callableId Callable statement handle
 * @param paramIndex Parameter index (1-based)
 * @param value Double value
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_SetCallableParameterDouble(JDBCCallableHandle callableId, JDBCInt32 paramIndex, JDBCDouble value, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Set string parameter value for callable statement (automatic type conversion)
 * @param callableId Callable statement handle
 * @param paramIndex Parameter index (1-based)
 * @param value String value
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_SetCallableParameterString(JDBCCallableHandle callableId, JDBCInt32 paramIndex, const JDBCChar* value, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Set parameter with automatic string conversion (Callable Handle)
 * @param callableId Callable statement handle
 * @param paramIndex Parameter index (1-based)
 * @param value Integer value to convert to string
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_SetCallableParameterAutoInt(JDBCCallableHandle callableId, JDBCInt32 paramIndex, JDBCInt32 value, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Set parameter with automatic string conversion (Callable Handle)
 * @param callableId Callable statement handle
 * @param paramIndex Parameter index (1-based)
 * @param value Long value to convert to string
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_SetCallableParameterAutoLong(JDBCCallableHandle callableId, JDBCInt32 paramIndex, JDBCInt64 value, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Set parameter with automatic string conversion (Callable Handle)
 * @param callableId Callable statement handle
 * @param paramIndex Parameter index (1-based)
 * @param value Double value to convert to string
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_SetCallableParameterAutoDouble(JDBCCallableHandle callableId, JDBCInt32 paramIndex, JDBCDouble value, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Set parameter with automatic string conversion (Callable Handle)
 * @param callableId Callable statement handle
 * @param paramIndex Parameter index (1-based)
 * @param value Boolean value to convert to string
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_SetCallableParameterAutoBool(JDBCCallableHandle callableId, JDBCInt32 paramIndex, JDBCBool value, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Set parameter with automatic numeric conversion (Callable Handle)
 * @param callableId Callable statement handle
 * @param paramIndex Parameter index (1-based)
 * @param variant Variant containing numeric value
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_SetCallableParameterAutoNumeric(JDBCCallableHandle callableId, JDBCInt32 paramIndex, const JDBCVariant* variant, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Set parameter with automatic text conversion (Callable Handle)
 * @param callableId Callable statement handle
 * @param paramIndex Parameter index (1-based)
 * @param variant Variant containing text value
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_SetCallableParameterAutoText(JDBCCallableHandle callableId, JDBCInt32 paramIndex, const JDBCVariant* variant, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Set parameter with BLOB/CLOB handling (Callable Handle)
 * @param callableId Callable statement handle
 * @param paramIndex Parameter index (1-based)
 * @param variant Variant containing BLOB/CLOB value
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_SetCallableParameterAutoBlob(JDBCCallableHandle callableId, JDBCInt32 paramIndex, const JDBCVariant* variant, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Set time parameter value for callable statement
 * @param callableId Callable statement handle
 * @param paramIndex Parameter index (1-based)
 * @param hour Hour (0-23)
 * @param minute Minute (0-59)
 * @param second Second (0-59)
 * @param nanosecond Nanosecond (0-999999999)
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_SetCallableParameterTime(JDBCCallableHandle callableId, JDBCInt32 paramIndex, JDBCInt32 hour, JDBCInt32 minute, JDBCInt32 second, JDBCInt32 nanosecond, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Set date parameter value for callable statement
 * @param callableId Callable statement handle
 * @param paramIndex Parameter index (1-based)
 * @param year Year (e.g., 2024)
 * @param month Month (1-12)
 * @param day Day (1-31)
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_SetCallableParameterDate(JDBCCallableHandle callableId, JDBCInt32 paramIndex, JDBCInt32 year, JDBCInt32 month, JDBCInt32 day, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Set timestamp parameter value for callable statement
 * @param callableId Callable statement handle
 * @param paramIndex Parameter index (1-based)
 * @param year Year (e.g., 2024)
 * @param month Month (1-12)
 * @param day Day (1-31)
 * @param hour Hour (0-23)
 * @param minute Minute (0-59)
 * @param second Second (0-59)
 * @param nanosecond Nanosecond (0-999999999)
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_SetCallableParameterTimestamp(JDBCCallableHandle callableId, JDBCInt32 paramIndex, JDBCInt32 year, JDBCInt32 month, JDBCInt32 day, JDBCInt32 hour, JDBCInt32 minute, JDBCInt32 second, JDBCInt32 nanosecond, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Clear all parameters for callable statement
 * @param callableId Callable statement handle
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_ClearCallableParameters(JDBCCallableHandle callableId, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Cancel callable statement execution
 * @param callableId Callable statement handle
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_CancelCallableExecution(JDBCCallableHandle callableId, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Set time parameter from string for callable statement
 * @param callableId Callable statement handle
 * @param paramIndex Parameter index (1-based)
 * @param timeStr Time string in format "HH:MM:SS" or "HH:MM:SS.nnnnnnnnn"
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_SetCallableParameterTimeFromString(JDBCCallableHandle callableId, JDBCInt32 paramIndex, const JDBCChar* timeStr, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Set date parameter from string for callable statement
 * @param callableId Callable statement handle
 * @param paramIndex Parameter index (1-based)
 * @param dateStr Date string in format "YYYY-MM-DD"
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_SetCallableParameterDateFromString(JDBCCallableHandle callableId, JDBCInt32 paramIndex, const JDBCChar* dateStr, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Set timestamp parameter from string for callable statement
 * @param callableId Callable statement handle
 * @param paramIndex Parameter index (1-based)
 * @param timestampStr Timestamp string in format "YYYY-MM-DD HH:MM:SS" or "YYYY-MM-DD HH:MM:SS.nnnnnnnnn"
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_SetCallableParameterTimestampFromString(JDBCCallableHandle callableId, JDBCInt32 paramIndex, const JDBCChar* timestampStr, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Add current parameter set to CallableStatement batch
 * @param callableId CallableStatement handle
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 * @note After calling this, you can set new parameters and call again to add another batch
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_AddBatchCallable(JDBCCallableHandle callableId, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Execute all batched parameter sets for CallableStatement
 * @param callableId CallableStatement handle
 * @param updateCounts Array to store update counts for each batch
 * @param arraySize Size of updateCounts array
 * @param errorInfo Error information structure
 * @return Number of batches executed, -1 on failure
 * @note The updateCounts array will contain the number of rows affected by each batch
 */
JDBC_EXPORT JDBCInt32 JDBC_CALL JDBC_ExecuteBatchCallable(JDBCCallableHandle callableId, JDBCInt32* updateCounts, JDBCInt32 arraySize, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Clear all batched parameter sets for CallableStatement
 * @param callableId CallableStatement handle
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_ClearBatchCallable(JDBCCallableHandle callableId, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Clear all parameter bindings on a CallableStatement
 * @param callableId CallableStatement handle
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 * @note This resets all parameters to unset state. Useful between batch entries
 *       or before re-executing a statement with different parameters.
 * @note JDBC_AddBatchCallable automatically clears parameters after addBatch().
 *       This function is provided for explicit control when needed.
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_ClearParametersCallable(JDBCCallableHandle callableId, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Create a callable statement (stored procedure)
 * @param sessionId Session handle
 * @param sql Call statement with parameter placeholders (e.g., "{call proc_name(?, ?, ?)}")
 * @param errorInfo Error information structure
 * @return Callable statement handle on success, 0 on failure
 */
JDBC_EXPORT JDBCCallableHandle JDBC_CALL JDBC_CreateCallableStatement(JDBCSessionHandle sessionId, const JDBCChar* sql, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Set input parameter for callable statement
 * @param callableId Callable statement handle
 * @param paramIndex Parameter index (1-based)
 * @param value Parameter value
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_SetCallableParameter(JDBCCallableHandle callableId, JDBCInt32 paramIndex, const JDBCVariant* value, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Register output parameter for callable statement
 * @param callableId Callable statement handle
 * @param paramIndex Parameter index (1-based)
 * @param sqlType SQL data type for output parameter
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_RegisterOutParameter(JDBCCallableHandle callableId, JDBCInt32 paramIndex, JDBCSqlType sqlType, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Execute callable statement
 * @param callableId Callable statement handle
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_ExecuteCallable(JDBCCallableHandle callableId, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Get output parameter value from callable statement
 * @param callableId Callable statement handle
 * @param paramIndex Parameter index (1-based)
 * @param value Value structure to fill
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_GetOutParameter(JDBCCallableHandle callableId, JDBCInt32 paramIndex, JDBCVariant* value, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Close callable statement
 * @param callableId Callable statement handle
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_CloseCallableStatement(JDBCCallableHandle callableId, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Get ResultSet from CallableStatement after execution
 * @param callableId Callable statement handle
 * @param errorInfo Error information structure
 * @return Result set handle on success, 0 on failure or no ResultSet available
 */
JDBC_EXPORT JDBCResultSetHandle JDBC_CALL JDBC_GetCallableResultSet(JDBCCallableHandle callableId, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Get update count from CallableStatement after execution
 * @param callableId Callable statement handle
 * @param errorInfo Error information structure
 * @return Update count on success, -1 on failure or no update count available
 */
JDBC_EXPORT JDBCInt32 JDBC_CALL JDBC_GetCallableUpdateCount(JDBCCallableHandle callableId, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Check if CallableStatement has current ResultSet
 * @param callableId Callable statement handle
 * @return JDBC_TRUE if current result is a ResultSet, JDBC_FALSE otherwise
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_HasCurrentCallableResultSet(JDBCCallableHandle callableId) JDBC_NOTHROW;

/**
 * @brief Move to next result set for CallableStatement
 * @param callableId Callable statement handle
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if more results available, JDBC_FALSE otherwise
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_GetMoreCallableResults(JDBCCallableHandle callableId, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Move to next result set with close option for CallableStatement
 * @param callableId Callable statement handle
 * @param closeOption Close option (JDBC_CLOSE_CURRENT_RESULT, JDBC_KEEP_CURRENT_RESULT, JDBC_CLOSE_ALL_RESULTS)
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if more results available, JDBC_FALSE otherwise
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_GetMoreCallableResultsWithClose(JDBCCallableHandle callableId, JDBCInt32 closeOption, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Create callable statement using adapter
 * @param adapterHandle Adapter handle
 * @param sessionHandle Session handle
 * @param sql SQL callable statement
 * @param errorInfo Error information output
 * @return Callable handle on success, 0 on failure
 */
JDBC_EXPORT JDBCCallableHandle JDBC_CALL JDBC_CreateAdapterCallableStatement(
    JDBCAdapterHandle adapterHandle,
    JDBCSessionHandle sessionHandle,
    const JDBCChar* sql,
    JDBCErrorInfo* errorInfo
) JDBC_NOTHROW;

/**
 * @brief Execute callable statement using adapter
 * @param adapterHandle Adapter handle
 * @param callableHandle Callable handle
 * @param errorInfo Error information output
 * @return JDBC_TRUE on success, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_ExecuteAdapterCallable(
    JDBCAdapterHandle adapterHandle,
    JDBCCallableHandle callableHandle,
    JDBCErrorInfo* errorInfo
) JDBC_NOTHROW;

/**
 * @brief Get last error information for a callable statement
 * @param callableId Callable statement handle
 * @param errorInfo Error information structure to be filled with last error
 * @return JDBC_TRUE if error information was retrieved, JDBC_FALSE if no error exists
 *
 * This function retrieves the last SQLException that occurred for the given
 * callable statement handle. The errorInfo structure will be populated with:
 * - errorCode: Native error code from the database driver
 * - sqlState: Standard SQL state code (e.g., "08003", "42000")
 * - errorMessage: Detailed error message from the database
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_GetCallableStatementLastError(JDBCCallableHandle callableId, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Set fetch size for CallableStatement (number of rows fetched per round trip)
 * @param callableId CallableStatement handle
 * @param fetchSize Number of rows to fetch per database round trip (must be > 0)
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_SetFetchSizeCallable(JDBCCallableHandle callableId, JDBCInt32 fetchSize, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Get current fetch size for CallableStatement
 * @param callableId CallableStatement handle
 * @param errorInfo Error information structure
 * @return Current fetch size, -1 on failure
 */
JDBC_EXPORT JDBCInt32 JDBC_CALL JDBC_GetFetchSizeCallable(JDBCCallableHandle callableId, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Set query timeout for CallableStatement (maximum time in seconds a query can run)
 * @param callableId CallableStatement handle
 * @param seconds Query timeout in seconds (0 = no timeout)
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_SetQueryTimeoutCallable(JDBCCallableHandle callableId, JDBCInt32 seconds, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Get current query timeout for CallableStatement
 * @param callableId CallableStatement handle
 * @param errorInfo Error information structure
 * @return Current query timeout in seconds, -1 on failure
 */
JDBC_EXPORT JDBCInt32 JDBC_CALL JDBC_GetQueryTimeoutCallable(JDBCCallableHandle callableId, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

// ============================================================================
// Missing Callable Parameter APIs (parity with PreparedStatement)
// ============================================================================

/**
 * @brief Set NULL parameter value for callable statement
 * @param callableId Callable statement handle
 * @param paramIndex Parameter index (1-based)
 * @param dataType Data type for the NULL parameter (e.g., JDBC_DATA_TYPE_VARCHAR)
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_SetCallableParameterNull(JDBCCallableHandle callableId, JDBCInt32 paramIndex, JDBCDataType dataType, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Set boolean parameter value for callable statement
 * @param callableId Callable statement handle
 * @param paramIndex Parameter index (1-based)
 * @param value Boolean value (JDBC_TRUE or JDBC_FALSE)
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_SetCallableParameterBool(JDBCCallableHandle callableId, JDBCInt32 paramIndex, JDBCBool value, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Set binary/blob parameter value for callable statement
 * @param callableId Callable statement handle
 * @param paramIndex Parameter index (1-based)
 * @param data Binary data pointer
 * @param length Length of binary data in bytes
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_SetCallableParameterBinary(JDBCCallableHandle callableId, JDBCInt32 paramIndex, const JDBCByte* data, JDBCSize length, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Bind a numeric value with automatic type detection for callable statement
 * @param callableId Callable statement handle
 * @param paramIndex Parameter index (1-based)
 * @param value Numeric value as double (will be downcast as needed)
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_SetCallableParameterNumericSafe(JDBCCallableHandle callableId, JDBCInt32 paramIndex, JDBCDouble value, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

// ============================================================================
// Extended Type Callable Parameter APIs (BigQuery, PostgreSQL, etc.)
// ============================================================================

/**
 * @brief Set JSON parameter value for callable statement
 * @param callableId Callable statement handle
 * @param paramIndex Parameter index (1-based)
 * @param jsonStr JSON string value
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_SetCallableParameterJSON(JDBCCallableHandle callableId, JDBCInt32 paramIndex, const JDBCChar* jsonStr, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Set GEOGRAPHY parameter value for callable statement (WKT format)
 * @param callableId Callable statement handle
 * @param paramIndex Parameter index (1-based)
 * @param wktStr Well-Known Text string (e.g., "POINT(30 10)")
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_SetCallableParameterGeography(JDBCCallableHandle callableId, JDBCInt32 paramIndex, const JDBCChar* wktStr, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Set INTERVAL parameter value for callable statement (string format)
 * @param callableId Callable statement handle
 * @param paramIndex Parameter index (1-based)
 * @param intervalStr Interval string (e.g., "1-6" for YEAR-MONTH)
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_SetCallableParameterInterval(JDBCCallableHandle callableId, JDBCInt32 paramIndex, const JDBCChar* intervalStr, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;


#ifdef __cplusplus
}
#endif

#endif // JDBC_JDBC_CALLABLE_API_H

