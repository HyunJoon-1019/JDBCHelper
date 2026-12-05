#pragma once

/**
 * @file JDBCHelper_Prepared_API.h
 * @brief Prepared Statement API declarations
 *
 * Extracted from JDBCHelper_API.h for modularity.
 */

#ifndef JDBC_JDBC_PREPARED_API_H
#define JDBC_JDBC_PREPARED_API_H

#include "../common/JDBCDefines.h"
#include "../common/JDBCStructs.h"
#include "../common/JDBCEnums.h"

#ifdef __cplusplus
extern "C" {
#endif

// ============================================================================
// Prepared Statement APIs
// ============================================================================

/**
 * @brief Create a prepared statement
 * @param sessionId Session handle
 * @param sql SQL statement with parameter placeholders (?)
 * @param errorInfo Error information structure
 * @return Prepared statement handle on success, 0 on failure
 */
JDBC_EXPORT JDBCStatementHandle JDBC_CALL JDBC_CreatePreparedStatement(JDBCSessionHandle sessionId, const JDBCChar* sql, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Execute prepared statement query
 * @param statementId Statement handle
 * @param errorInfo Error information structure
 * @return JDBC_TRUE on success, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_ExecutePreparedQuery(JDBCStatementHandle statementId, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Execute prepared statement update
 * @param statementId Statement handle
 * @param errorInfo Error information structure
 * @return Number of affected rows, -1 on failure
 */
JDBC_EXPORT JDBCInt32 JDBC_CALL JDBC_ExecutePreparedUpdate(JDBCStatementHandle statementId, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Close prepared statement
 * @param statementId Statement handle
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_ClosePreparedStatement(JDBCStatementHandle statementId, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Cancel prepared statement execution
 * @param statementId Statement handle
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_CancelPreparedExecution(JDBCStatementHandle statementId, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Add current parameter set to PreparedStatement batch
 * @param statementId PreparedStatement handle
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 * @note After calling this, you can set new parameters and call again to add another batch
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_AddBatchPrepared(JDBCStatementHandle statementId, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Execute all batched parameter sets for PreparedStatement
 * @param statementId PreparedStatement handle
 * @param updateCounts Array to store update counts for each batch
 * @param arraySize Size of updateCounts array
 * @param errorInfo Error information structure
 * @return Number of batches executed, -1 on failure
 * @note The updateCounts array will contain the number of rows affected by each batch
 */
JDBC_EXPORT JDBCInt32 JDBC_CALL JDBC_ExecuteBatchPrepared(JDBCStatementHandle statementId, JDBCInt32* updateCounts, JDBCInt32 arraySize, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Clear all batched parameter sets for PreparedStatement
 * @param statementId PreparedStatement handle
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_ClearBatchPrepared(JDBCStatementHandle statementId, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Clear all parameter bindings on a PreparedStatement
 * @param statementId PreparedStatement handle
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 * @note This resets all parameters to unset state. Useful between batch entries
 *       or before re-executing a statement with different parameters.
 * @note JDBC_AddBatchPrepared automatically clears parameters after addBatch().
 *       This function is provided for explicit control when needed.
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_ClearParametersPrepared(JDBCStatementHandle statementId, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Check if PreparedStatement has current ResultSet
 * @param statementId PreparedStatement handle
 * @return JDBC_TRUE if current result is a ResultSet, JDBC_FALSE otherwise
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_HasCurrentPreparedResultSet(JDBCStatementHandle statementId) JDBC_NOTHROW;

/**
 * @brief Get ResultSet from PreparedStatement after execute()
 * @param statementId PreparedStatement handle
 * @param errorInfo Error information structure
 * @return ResultSet handle on success, 0 if no ResultSet available or on error
 */
JDBC_EXPORT JDBCResultSetHandle JDBC_CALL JDBC_GetPreparedResultSet(JDBCStatementHandle statementId, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Get update count from PreparedStatement after execution
 * @param statementId PreparedStatement handle
 * @param errorInfo Error information structure
 * @return Update count on success, -1 on failure or no update count available
 */
JDBC_EXPORT JDBCInt32 JDBC_CALL JDBC_GetPreparedUpdateCount(JDBCStatementHandle statementId, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Create prepared statement using adapter
 * @param adapterHandle Adapter handle
 * @param sessionHandle Session handle
 * @param sql SQL statement
 * @param errorInfo Error information output
 * @return Statement handle on success, 0 on failure
 */
JDBC_EXPORT JDBCStatementHandle JDBC_CALL JDBC_CreateAdapterPreparedStatement(
    JDBCAdapterHandle adapterHandle,
    JDBCSessionHandle sessionHandle,
    const JDBCChar* sql,
    JDBCErrorInfo* errorInfo
) JDBC_NOTHROW;

/**
 * @brief Execute prepared query using adapter
 * @param adapterHandle Adapter handle
 * @param statementHandle Statement handle
 * @param errorInfo Error information output
 * @return ResultSet handle on success, 0 on failure
 */
JDBC_EXPORT JDBCResultSetHandle JDBC_CALL JDBC_ExecuteAdapterPreparedQuery(
    JDBCAdapterHandle adapterHandle,
    JDBCStatementHandle statementHandle,
    JDBCErrorInfo* errorInfo
) JDBC_NOTHROW;

/**
 * @brief Execute prepared update using adapter
 * @param adapterHandle Adapter handle
 * @param statementHandle Statement handle
 * @param errorInfo Error information output
 * @return Number of affected rows, -1 on failure
 */
JDBC_EXPORT JDBCInt32 JDBC_CALL JDBC_ExecuteAdapterPreparedUpdate(
    JDBCAdapterHandle adapterHandle,
    JDBCStatementHandle statementHandle,
    JDBCErrorInfo* errorInfo
) JDBC_NOTHROW;

/**
 * @brief Get last error information for a prepared statement
 * @param statementId Prepared statement handle
 * @param errorInfo Error information structure to be filled with last error
 * @return JDBC_TRUE if error information was retrieved, JDBC_FALSE if no error exists
 *
 * This function retrieves the last SQLException that occurred for the given
 * prepared statement handle. The errorInfo structure will be populated with:
 * - errorCode: Native error code from the database driver
 * - sqlState: Standard SQL state code (e.g., "08003", "42000")
 * - errorMessage: Detailed error message from the database
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_GetPreparedStatementLastError(JDBCStatementHandle statementId, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Set fetch size for PreparedStatement (number of rows fetched per round trip)
 * @param statementId PreparedStatement handle
 * @param fetchSize Number of rows to fetch per database round trip (must be > 0)
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_SetFetchSizePrepared(JDBCStatementHandle statementId, JDBCInt32 fetchSize, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Get current fetch size for PreparedStatement
 * @param statementId PreparedStatement handle
 * @param errorInfo Error information structure
 * @return Current fetch size, -1 on failure
 */
JDBC_EXPORT JDBCInt32 JDBC_CALL JDBC_GetFetchSizePrepared(JDBCStatementHandle statementId, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Set query timeout for PreparedStatement (maximum time in seconds a query can run)
 * @param statementId PreparedStatement handle
 * @param seconds Query timeout in seconds (0 = no timeout)
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_SetQueryTimeoutPrepared(JDBCStatementHandle statementId, JDBCInt32 seconds, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Get current query timeout for PreparedStatement
 * @param statementId PreparedStatement handle
 * @param errorInfo Error information structure
 * @return Current query timeout in seconds, -1 on failure
 */
JDBC_EXPORT JDBCInt32 JDBC_CALL JDBC_GetQueryTimeoutPrepared(JDBCStatementHandle statementId, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;


#ifdef __cplusplus
}
#endif

#endif // JDBC_JDBC_PREPARED_API_H
