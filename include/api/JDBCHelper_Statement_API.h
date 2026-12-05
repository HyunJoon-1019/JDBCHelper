#pragma once

/**
 * @file JDBCHelper_Statement_API.h
 * @brief Statement API declarations
 */

#ifndef JDBC_JDBC_STATEMENT_API_H
#define JDBC_JDBC_STATEMENT_API_H

#include "../common/JDBCDefines.h"
#include "../common/JDBCStructs.h"
#include "../common/JDBCEnums.h"

#ifdef __cplusplus
extern "C" {
#endif

// ============================================================================
// Statement APIs
// ============================================================================

/**
 * @brief Execute a SQL query and return result set
 * @param sessionId Session handle
 * @param sql SQL query string
 * @param errorInfo Error information structure
 * @return Result set handle on success, 0 on failure
 */
JDBC_EXPORT JDBCResultSetHandle JDBC_CALL JDBC_ExecuteQuery(JDBCSessionHandle sessionId, const JDBCChar* sql, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Execute a SQL update statement (INSERT, UPDATE, DELETE)
 * @param sessionId Session handle
 * @param sql SQL statement string
 * @param errorInfo Error information structure
 * @return Number of affected rows, -1 on failure
 */
JDBC_EXPORT JDBCInt32 JDBC_CALL JDBC_ExecuteUpdate(JDBCSessionHandle sessionId, const JDBCChar* sql, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Execute any SQL statement
 * @param sessionId Session handle
 * @param sql SQL statement string
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_Execute(JDBCSessionHandle sessionId, const JDBCChar* sql, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Execute SQL DDL statement (CREATE, ALTER, DROP)
 * @param sessionId Session handle
 * @param sql DDL statement string
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_ExecuteDDL(JDBCSessionHandle sessionId, const JDBCChar* sql, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Execute Oracle-specific PL/SQL block
 * @param sessionId Session handle (must be Oracle connection)
 * @param plsqlBlock PL/SQL block string
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_ExecutePLSQL(JDBCSessionHandle sessionId, const JDBCChar* plsqlBlock, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Execute SQL Server-specific T-SQL batch
 * @param sessionId Session handle (must be SQL Server connection)
 * @param tsqlBatch T-SQL batch string
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_ExecuteTSQL(JDBCSessionHandle sessionId, const JDBCChar* tsqlBatch, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Execute bulk insert operation
 * @param sessionId Session handle
 * @param tableName Target table name
 * @param columnCount Number of columns
 * @param columnNames Array of column names
 * @param rowCount Number of rows to insert
 * @param data 2D array of values [row][column]
 * @param errorInfo Error information structure
 * @return Number of rows inserted, -1 on failure
 */
JDBC_EXPORT JDBCInt32 JDBC_CALL JDBC_ExecuteBulkInsert(JDBCSessionHandle sessionId, const JDBCChar* tableName, JDBCInt32 columnCount, const JDBCChar** columnNames, JDBCInt32 rowCount, const JDBCVariant** data, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Execute SQL with multiple result sets
 * @param sessionId Session handle
 * @param sql SQL statement that may return multiple result sets
 * @param resultSets Array to store result set handles
 * @param maxResults Maximum number of result sets to handle
 * @param errorInfo Error information structure
 * @return Number of result sets returned, -1 on failure
 */
JDBC_EXPORT JDBCInt32 JDBC_CALL JDBC_ExecuteMultipleResults(JDBCSessionHandle sessionId, const JDBCChar* sql, JDBCResultSetHandle* resultSets, JDBCInt32 maxResults, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Execute database-specific function
 * @param sessionId Session handle
 * @param functionName Name of database-specific function
 * @param parameters Function parameters
 * @param paramCount Number of parameters
 * @param result Function result
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_ExecuteDatabaseFunction(JDBCSessionHandle sessionId, const JDBCChar* functionName, const JDBCVariant* parameters, JDBCInt32 paramCount, JDBCVariant* result, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Begin transaction
 * @param sessionId Session handle
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_BeginTransaction(JDBCSessionHandle sessionId, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Commit transaction
 * @param sessionId Session handle
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_Commit(JDBCSessionHandle sessionId, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Rollback transaction
 * @param sessionId Session handle
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_Rollback(JDBCSessionHandle sessionId, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Set auto-commit mode
 * @param sessionId Session handle
 * @param autoCommit JDBC_TRUE for auto-commit, JDBC_FALSE for manual commit
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_SetAutoCommit(JDBCSessionHandle sessionId, JDBCBool autoCommit, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Get current auto-commit mode
 * @param sessionId Session handle
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if auto-commit is enabled, JDBC_FALSE if disabled or on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_GetAutoCommit(JDBCSessionHandle sessionId, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

// ============================================================================
// Savepoint APIs
// ============================================================================

/**
 * @brief Set an unnamed savepoint within the current transaction
 * @param sessionId Session handle
 * @param errorInfo Error information structure
 * @return Savepoint handle on success, 0 on failure
 * @note Requires an active transaction (auto-commit must be disabled)
 * @note Supported by: Oracle, PostgreSQL, MySQL, SQL Server, DB2, MariaDB,
 *       SAP HANA, Tibero, Altibase, Cubrid, Goldilocks, SUNDB, DuckDB,
 *       Greenplum, Vertica, Sybase ASE, Teradata, Snowflake, Redshift, SQLite (20/30 DBs)
 */
JDBC_EXPORT JDBCSavepointHandle JDBC_CALL JDBC_SetSavepoint(JDBCSessionHandle sessionId, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Set a named savepoint within the current transaction
 * @param sessionId Session handle
 * @param name Savepoint name (UTF-8 string)
 * @param errorInfo Error information structure
 * @return Savepoint handle on success, 0 on failure
 */
JDBC_EXPORT JDBCSavepointHandle JDBC_CALL JDBC_SetSavepointNamed(JDBCSessionHandle sessionId, const JDBCChar* name, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Rollback to a previously set savepoint
 * @param sessionId Session handle
 * @param savepointId Savepoint handle returned by JDBC_SetSavepoint/JDBC_SetSavepointNamed
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_RollbackToSavepoint(JDBCSessionHandle sessionId, JDBCSavepointHandle savepointId, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Release a previously set savepoint (frees resources without rollback)
 * @param sessionId Session handle
 * @param savepointId Savepoint handle
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_ReleaseSavepoint(JDBCSessionHandle sessionId, JDBCSavepointHandle savepointId, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

// ============================================================================
// Generated Keys APIs
// ============================================================================

/**
 * @brief Execute a SQL update and request auto-generated keys
 * @param sessionId Session handle
 * @param sql SQL statement (INSERT typically)
 * @param errorInfo Error information structure
 * @return Number of affected rows on success, -1 on failure
 * @note After calling this, use JDBC_GetGeneratedKeys() to retrieve the keys ResultSet
 * @note Supported by: Oracle, MySQL, SQL Server, PostgreSQL, MariaDB, DB2,
 *       SAP HANA, Tibero, Altibase, Cubrid, Goldilocks, SUNDB, DuckDB,
 *       Vertica, Snowflake, Redshift, SQLite (17/30 DBs)
 */
JDBC_EXPORT JDBCInt32 JDBC_CALL JDBC_ExecuteUpdateWithKeys(JDBCSessionHandle sessionId, const JDBCChar* sql, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Retrieve auto-generated keys from the last JDBC_ExecuteUpdateWithKeys call
 * @param sessionId Session handle
 * @param errorInfo Error information structure
 * @return ResultSet handle containing generated keys, 0 on failure or no keys
 * @note The returned ResultSet handle can be used with standard JDBC_ResultSet* functions
 */
JDBC_EXPORT JDBCResultSetHandle JDBC_CALL JDBC_GetGeneratedKeys(JDBCSessionHandle sessionId, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Add SQL to batch
 * @param sessionId Session handle
 * @param sql SQL statement to add to batch
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_AddBatch(JDBCSessionHandle sessionId, const JDBCChar* sql, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Execute batch
 * @param sessionId Session handle
 * @param updateCounts Array to store update counts for each statement
 * @param arraySize Size of updateCounts array
 * @param errorInfo Error information structure
 * @return Number of statements executed, -1 on failure
 */
JDBC_EXPORT JDBCInt32 JDBC_CALL JDBC_ExecuteBatch(JDBCSessionHandle sessionId, JDBCInt32* updateCounts, JDBCInt32 arraySize, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Clear batch
 * @param sessionId Session handle
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_ClearBatch(JDBCSessionHandle sessionId, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Get database metadata information
 * @param sessionId Session handle
 * @param metadataType Type of metadata to retrieve
 * @param params Additional parameters for metadata query
 * @param errorInfo Error information structure
 * @return Result set containing metadata, 0 on failure
 */
JDBC_EXPORT JDBCResultSetHandle JDBC_CALL JDBC_GetDatabaseMetadata(JDBCSessionHandle sessionId, JDBCMetadataType metadataType, const JDBCChar* params, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Set database-specific property
 * @param sessionId Session handle
 * @param propertyName Property name
 * @param propertyValue Property value
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_SetDatabaseProperty(JDBCSessionHandle sessionId, const JDBCChar* propertyName, const JDBCChar* propertyValue, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Get database-specific property
 * @param sessionId Session handle
 * @param propertyName Property name
 * @param propertyValue Buffer to store property value
 * @param bufferSize Size of property value buffer
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_GetDatabaseProperty(JDBCSessionHandle sessionId, const JDBCChar* propertyName, JDBCChar* propertyValue, JDBCSize bufferSize, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Set fetch size for Statement (number of rows fetched per round trip)
 * @param sessionId Session handle
 * @param fetchSize Number of rows to fetch per database round trip (must be > 0)
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_SetFetchSize(JDBCSessionHandle sessionId, JDBCInt32 fetchSize, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Get current fetch size for Statement
 * @param sessionId Session handle
 * @param errorInfo Error information structure
 * @return Current fetch size, -1 on failure
 */
JDBC_EXPORT JDBCInt32 JDBC_CALL JDBC_GetFetchSize(JDBCSessionHandle sessionId, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Set query timeout for Statement (maximum time in seconds a query can run)
 * @param sessionId Session handle
 * @param seconds Query timeout in seconds (0 = no timeout)
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_SetQueryTimeout(JDBCSessionHandle sessionId, JDBCInt32 seconds, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Get current query timeout for Statement
 * @param sessionId Session handle
 * @param errorInfo Error information structure
 * @return Current query timeout in seconds, -1 on failure
 */
JDBC_EXPORT JDBCInt32 JDBC_CALL JDBC_GetQueryTimeout(JDBCSessionHandle sessionId, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief 세션에서 실행 중인 일반 Statement 실행을 취소합니다.
 *
 * JDBC_ExecuteQuery / JDBC_ExecuteUpdate / JDBC_Execute / JDBC_ExecutePLSQL / JDBC_ExecuteTSQL 로
 * 실행 중인 문장에 java.sql.Statement.cancel() 을 보냅니다. 실행 중인 스레드와 다른 스레드에서
 * 호출하는 것을 전제로 하며, 세션 단위 잠금을 잡지 않습니다.
 * 취소된 실행 함수는 드라이버의 취소 예외(예: ORA-01013)로 실패를 반환합니다.
 *
 * @param sessionId Session handle
 * @param errorInfo Error information structure
 * @return 취소 요청을 보낸 문장 수 (실행 중인 문장이 없으면 0, 실패 시 -1)
 */
JDBC_EXPORT JDBCInt32 JDBC_CALL JDBC_CancelSessionExecution(JDBCSessionHandle sessionId, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;


#ifdef __cplusplus
}
#endif

#endif // JDBC_JDBC_STATEMENT_API_H
