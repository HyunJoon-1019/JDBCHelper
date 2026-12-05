#pragma once

/**
 * @file JDBCHelper_Warning_API.h
 * @brief SQL Warning API declarations
 *
 * JDBC drivers produce SQLWarning chains for non-fatal diagnostic events
 * (e.g. data truncation, implicit conversions, deprecated features).
 * These APIs expose that chain to C/C++ callers.
 *
 * All functions are pure additions — they do NOT affect existing APIs.
 * Supported by all JDBC-based adapters (23+ databases).
 */

#ifndef JDBC_JDBC_WARNING_API_H
#define JDBC_JDBC_WARNING_API_H

#include "../common/JDBCDefines.h"
#include "../common/JDBCStructs.h"
#include "../common/JDBCEnums.h"

#ifdef __cplusplus
extern "C" {
#endif

// ============================================================================
// Warning APIs
// ============================================================================

/**
 * @brief Get warnings from a session's connection
 * @param sessionId Session handle
 * @param warnings Array of JDBCWarningInfo to fill
 * @param maxCount Maximum number of warnings to retrieve
 * @param errorInfo Error information structure
 * @return Number of warnings filled (0 if none), -1 on failure
 */
JDBC_EXPORT JDBCInt32 JDBC_CALL JDBC_GetSessionWarnings(JDBCSessionHandle sessionId,
                                                  JDBCWarningInfo* warnings,
                                                  JDBCInt32 maxCount,
                                                  JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Get warnings from a statement (Statement, PreparedStatement, or CallableStatement)
 * @param statementHandle Statement handle (any type)
 * @param warnings Array of JDBCWarningInfo to fill
 * @param maxCount Maximum number of warnings to retrieve
 * @param errorInfo Error information structure
 * @return Number of warnings filled (0 if none), -1 on failure
 */
JDBC_EXPORT JDBCInt32 JDBC_CALL JDBC_GetStatementWarnings(JDBCStatementHandle statementHandle,
                                                    JDBCWarningInfo* warnings,
                                                    JDBCInt32 maxCount,
                                                    JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Get warnings from a result set
 * @param resultSetHandle ResultSet handle
 * @param warnings Array of JDBCWarningInfo to fill
 * @param maxCount Maximum number of warnings to retrieve
 * @param errorInfo Error information structure
 * @return Number of warnings filled (0 if none), -1 on failure
 */
JDBC_EXPORT JDBCInt32 JDBC_CALL JDBC_GetResultSetWarnings(JDBCResultSetHandle resultSetHandle,
                                                    JDBCWarningInfo* warnings,
                                                    JDBCInt32 maxCount,
                                                    JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Clear all warnings from a session's connection
 * @param sessionId Session handle
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_ClearSessionWarnings(JDBCSessionHandle sessionId,
                                                   JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Clear all warnings from a statement
 * @param statementHandle Statement handle (any type)
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_ClearStatementWarnings(JDBCStatementHandle statementHandle,
                                                     JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

#ifdef __cplusplus
}
#endif

#endif // JDBC_JDBC_WARNING_API_H
