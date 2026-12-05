#pragma once

/**
 * @file JDBCHelper_Parameter_API.h
 * @brief Parameter API declarations
 */

#ifndef JDBC_JDBC_PARAMETER_API_H
#define JDBC_JDBC_PARAMETER_API_H

#include "../common/JDBCDefines.h"
#include "../common/JDBCStructs.h"
#include "../common/JDBCEnums.h"

#ifdef __cplusplus
extern "C" {
#endif

// ============================================================================
// Parameter APIs
// ============================================================================

/**
 * @brief Set parameter value for prepared statement
 * @param statementId Statement handle
 * @param paramIndex Parameter index (1-based)
 * @param value Parameter value
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_SetParameter(JDBCStatementHandle statementId, JDBCInt32 paramIndex, const JDBCVariant* value, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Set integer parameter value for prepared statement (automatic type conversion)
 * @param statementId Statement handle
 * @param paramIndex Parameter index (1-based)
 * @param value Integer value
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_SetParameterInt(JDBCStatementHandle statementId, JDBCInt32 paramIndex, JDBCInt32 value, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Set long integer parameter value for prepared statement (automatic type conversion)
 * @param statementId Statement handle
 * @param paramIndex Parameter index (1-based)
 * @param value Long integer value
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_SetParameterLong(JDBCStatementHandle statementId, JDBCInt32 paramIndex, JDBCInt64 value, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Set double parameter value for prepared statement (automatic type conversion)
 * @param statementId Statement handle
 * @param paramIndex Parameter index (1-based)
 * @param value Double value
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_SetParameterDouble(JDBCStatementHandle statementId, JDBCInt32 paramIndex, JDBCDouble value, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Bind a numeric (double) value to a PreparedStatement parameter with automatic type detection.
 *        Queries ParameterMetaData to detect the target column type (int, bigint, float, double, decimal)
 *        and binds accordingly. Useful for Cassandra and other strictly-typed DBs where the exact
 *        numeric type must match the column definition.
 * @param statementId Statement handle
 * @param paramIndex Parameter index (1-based)
 * @param value Numeric value as double (will be downcast as needed)
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_SetParameterNumericSafe(JDBCStatementHandle statementId, JDBCInt32 paramIndex, JDBCDouble value, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Set NUMERIC parameter from string (no double precision loss)
 * @param statementId Statement handle
 * @param paramIndex Parameter index (1-based)
 * @param value Numeric value as string (e.g. "-99999999999999999999999999999.999999999")
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_SetParameterNumericFromString(JDBCStatementHandle statementId, JDBCInt32 paramIndex, const JDBCChar* value, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Set BIGNUMERIC parameter from string (no double precision loss)
 * @param statementId Statement handle
 * @param paramIndex Parameter index (1-based)
 * @param value Numeric value as string
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_SetParameterBigNumericFromString(JDBCStatementHandle statementId, JDBCInt32 paramIndex, const JDBCChar* value, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Set BigQuery DATETIME parameter from string (timezone-less local time)
 * @param statementId Statement handle
 * @param paramIndex Parameter index (1-based)
 * @param value Datetime value as string (format: "YYYY/MM/DD HH:MM:SS.ffffff")
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_SetParameterDatetimeFromString(JDBCStatementHandle statementId, JDBCInt32 paramIndex, const JDBCChar* value, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Set string parameter value for prepared statement (automatic type conversion)
 * @param statementId Statement handle
 * @param paramIndex Parameter index (1-based)
 * @param value String value (null-terminated)
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_SetParameterString(JDBCStatementHandle statementId, JDBCInt32 paramIndex, const JDBCChar* value, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Set boolean parameter value for prepared statement (automatic type conversion)
 * @param statementId Statement handle
 * @param paramIndex Parameter index (1-based)
 * @param value Boolean value
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_SetParameterBool(JDBCStatementHandle statementId, JDBCInt32 paramIndex, JDBCBool value, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Set NULL parameter value for prepared statement
 * @param statementId Statement handle
 * @param paramIndex Parameter index (1-based)
 * @param dataType Data type for the NULL parameter
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_SetParameterNull(JDBCStatementHandle statementId, JDBCInt32 paramIndex, JDBCDataType dataType, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Set binary/blob parameter value for prepared statement
 * @param statementId Statement handle
 * @param paramIndex Parameter index (1-based)
 * @param data Binary data pointer
 * @param length Length of binary data in bytes
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_SetParameterBinary(JDBCStatementHandle statementId, JDBCInt32 paramIndex, const JDBCByte* data, JDBCSize length, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Set timestamp parameter value for prepared statement (automatic type conversion)
 * @param statementId Statement handle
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
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_SetParameterTimestamp(JDBCStatementHandle statementId, JDBCInt32 paramIndex, JDBCInt32 year, JDBCInt32 month, JDBCInt32 day, JDBCInt32 hour, JDBCInt32 minute, JDBCInt32 second, JDBCInt32 nanosecond, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Set date parameter value for prepared statement (automatic type conversion)
 * @param statementId Statement handle
 * @param paramIndex Parameter index (1-based)
 * @param year Year (e.g., 2024)
 * @param month Month (1-12)
 * @param day Day (1-31)
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_SetParameterDate(JDBCStatementHandle statementId, JDBCInt32 paramIndex, JDBCInt32 year, JDBCInt32 month, JDBCInt32 day, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Set integer parameter value for session-based function call (automatic type conversion)
 * @param sessionId Session handle
 * @param paramIndex Parameter index (0-based for function parameters)
 * @param value Integer value
 * @param parameters Output array to store the parameter
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_SetSessionParameterInt(JDBCSessionHandle sessionId, JDBCInt32 paramIndex, JDBCInt32 value, JDBCVariant* parameters, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Set long integer parameter value for session-based function call (automatic type conversion)
 * @param sessionId Session handle
 * @param paramIndex Parameter index (0-based for function parameters)
 * @param value Long integer value
 * @param parameters Output array to store the parameter
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_SetSessionParameterLong(JDBCSessionHandle sessionId, JDBCInt32 paramIndex, JDBCInt64 value, JDBCVariant* parameters, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Set double parameter value for session-based function call (automatic type conversion)
 * @param sessionId Session handle
 * @param paramIndex Parameter index (0-based for function parameters)
 * @param value Double value
 * @param parameters Output array to store the parameter
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_SetSessionParameterDouble(JDBCSessionHandle sessionId, JDBCInt32 paramIndex, JDBCDouble value, JDBCVariant* parameters, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Set string parameter value for session-based function call (automatic type conversion)
 * @param sessionId Session handle
 * @param paramIndex Parameter index (0-based for function parameters)
 * @param value String value
 * @param parameters Output array to store the parameter
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_SetSessionParameterString(JDBCSessionHandle sessionId, JDBCInt32 paramIndex, const JDBCChar* value, JDBCVariant* parameters, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Set parameter with automatic string conversion (Statement Handle)
 * @param statementId Statement handle
 * @param paramIndex Parameter index (1-based)
 * @param value Integer value to convert to string
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_SetParameterAutoInt(JDBCStatementHandle statementId, JDBCInt32 paramIndex, JDBCInt32 value, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Set parameter with automatic string conversion (Statement Handle)
 * @param statementId Statement handle
 * @param paramIndex Parameter index (1-based)
 * @param value Long value to convert to string
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_SetParameterAutoLong(JDBCStatementHandle statementId, JDBCInt32 paramIndex, JDBCInt64 value, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Set parameter with automatic string conversion (Statement Handle)
 * @param statementId Statement handle
 * @param paramIndex Parameter index (1-based)
 * @param value Double value to convert to string
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_SetParameterAutoDouble(JDBCStatementHandle statementId, JDBCInt32 paramIndex, JDBCDouble value, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Set parameter with automatic string conversion (Statement Handle)
 * @param statementId Statement handle
 * @param paramIndex Parameter index (1-based)
 * @param value Boolean value to convert to string
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_SetParameterAutoBool(JDBCStatementHandle statementId, JDBCInt32 paramIndex, JDBCBool value, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Set parameter with automatic string conversion (Session Handle)
 * @param sessionId Session handle
 * @param paramIndex Parameter index (1-based)
 * @param value Integer value to convert to string
 * @param parameters Parameter array
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_SetSessionParameterAutoInt(JDBCSessionHandle sessionId, JDBCInt32 paramIndex, JDBCInt32 value, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Set parameter with automatic string conversion (Session Handle)
 * @param sessionId Session handle
 * @param paramIndex Parameter index (1-based)
 * @param value Long value to convert to string
 * @param parameters Parameter array
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_SetSessionParameterAutoLong(JDBCSessionHandle sessionId, JDBCInt32 paramIndex, JDBCInt64 value, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Set parameter with automatic string conversion (Session Handle)
 * @param sessionId Session handle
 * @param paramIndex Parameter index (1-based)
 * @param value Double value to convert to string
 * @param parameters Parameter array
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_SetSessionParameterAutoDouble(JDBCSessionHandle sessionId, JDBCInt32 paramIndex, JDBCDouble value, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Set parameter with automatic string conversion (Session Handle)
 * @param sessionId Session handle
 * @param paramIndex Parameter index (1-based)
 * @param value Boolean value to convert to string
 * @param parameters Parameter array
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_SetSessionParameterAutoBool(JDBCSessionHandle sessionId, JDBCInt32 paramIndex, JDBCBool value, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Set parameter with automatic numeric conversion (Statement Handle)
 * @param statementId Statement handle
 * @param paramIndex Parameter index (1-based)
 * @param variant Variant containing numeric value (INTEGER, BIGINT, FLOAT, DOUBLE, etc.)
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_SetParameterAutoNumeric(JDBCStatementHandle statementId, JDBCInt32 paramIndex, const JDBCVariant* variant, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Set parameter with automatic text conversion (Statement Handle)
 * @param statementId Statement handle
 * @param paramIndex Parameter index (1-based)
 * @param variant Variant containing text value (VARCHAR, CHAR, etc.)
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_SetParameterAutoText(JDBCStatementHandle statementId, JDBCInt32 paramIndex, const JDBCVariant* variant, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Set parameter with BLOB/CLOB handling (Statement Handle)
 * @param statementId Statement handle
 * @param paramIndex Parameter index (1-based)
 * @param variant Variant containing BLOB/CLOB value
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_SetParameterAutoBlob(JDBCStatementHandle statementId, JDBCInt32 paramIndex, const JDBCVariant* variant, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Set parameter with automatic numeric conversion (Session Handle)
 * @param sessionId Session handle
 * @param paramIndex Parameter index (1-based)
 * @param variant Variant containing numeric value
 * @param parameters Parameter array
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_SetSessionParameterAutoNumeric(JDBCSessionHandle sessionId, JDBCInt32 paramIndex, const JDBCVariant* variant, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Set parameter with automatic text conversion (Session Handle)
 * @param sessionId Session handle
 * @param paramIndex Parameter index (1-based)
 * @param variant Variant containing text value
 * @param parameters Parameter array
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_SetSessionParameterAutoText(JDBCSessionHandle sessionId, JDBCInt32 paramIndex, const JDBCVariant* variant, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Set parameter with BLOB/CLOB handling (Session Handle)
 * @param sessionId Session handle
 * @param paramIndex Parameter index (1-based)
 * @param variant Variant containing BLOB/CLOB value
 * @param parameters Parameter array
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_SetSessionParameterAutoBlob(JDBCSessionHandle sessionId, JDBCInt32 paramIndex, const JDBCVariant* variant, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Set time parameter from string for prepared statement
 * @param statementId Statement handle
 * @param paramIndex Parameter index (1-based)
 * @param timeStr Time string in format "HH:MM:SS", "HH:MM:SS.nnnnnnnnn", "HHMMSS", or "HHMM"
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_SetParameterTimeFromString(JDBCStatementHandle statementId, JDBCInt32 paramIndex, const JDBCChar* timeStr, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Set date parameter from string for prepared statement
 * @param statementId Statement handle
 * @param paramIndex Parameter index (1-based)
 * @param dateStr Date string in format "YYYY-MM-DD" or "YYYYMMDD"
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_SetParameterDateFromString(JDBCStatementHandle statementId, JDBCInt32 paramIndex, const JDBCChar* dateStr, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Set timestamp parameter from string for prepared statement
 * @param statementId Statement handle
 * @param paramIndex Parameter index (1-based)
 * @param timestampStr Timestamp string in format "YYYY-MM-DD HH:MM:SS", "YYYY-MM-DD HH:MM:SS.nnnnnnnnn", or "YYYYMMDDHHMMSSnnnnnnnnn"
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_SetParameterTimestampFromString(JDBCStatementHandle statementId, JDBCInt32 paramIndex, const JDBCChar* timestampStr, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

// ============================================================================
// Extended Type Parameter APIs (BigQuery, PostgreSQL, etc.)
// ============================================================================

/**
 * @brief Set JSON parameter value for prepared statement
 * @param statementId Statement handle
 * @param paramIndex Parameter index (1-based)
 * @param jsonStr JSON string value (e.g., '{"key": "value"}')
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 * @note Internally uses setString() — the JDBC driver handles JSON type mapping.
 *       For BigQuery, PostgreSQL, MySQL 8.0+ JSON columns.
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_SetParameterJSON(JDBCStatementHandle statementId, JDBCInt32 paramIndex, const JDBCChar* jsonStr, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Set GEOGRAPHY parameter value for prepared statement (WKT format)
 * @param statementId Statement handle
 * @param paramIndex Parameter index (1-based)
 * @param wktStr Well-Known Text string (e.g., "POINT(30 10)", "POLYGON((...))")
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 * @note Internally uses setString() — for BigQuery GEOGRAPHY, PostGIS, SQL Server.
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_SetParameterGeography(JDBCStatementHandle statementId, JDBCInt32 paramIndex, const JDBCChar* wktStr, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Set INTERVAL parameter value for prepared statement (string format)
 * @param statementId Statement handle
 * @param paramIndex Parameter index (1-based)
 * @param intervalStr Interval string (e.g., "1-6" for YEAR-MONTH, "1 12:30:00" for DAY-TIME)
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 * @note Internally uses setString() — for BigQuery INTERVAL, PostgreSQL interval, Oracle INTERVAL.
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_SetParameterInterval(JDBCStatementHandle statementId, JDBCInt32 paramIndex, const JDBCChar* intervalStr, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Set BigQuery-specific typed parameter from string value
 * @param statementId Statement handle
 * @param paramIndex Parameter index (1-based)
 * @param value String value (NULL for null parameter)
 * @param dataType JDBCDataType (JDBC_DATA_TYPE_JSON, JDBC_DATA_TYPE_INTERVAL, JDBC_DATA_TYPE_GEOGRAPHY,
 *                 JDBC_DATA_TYPE_ARRAY, JDBC_DATA_TYPE_STRUCT, JDBC_DATA_TYPE_RANGE)
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 * @note Uses setString() + reflection to override internal BigQuery sqlType.
 *       NULL handling: pass nullptr as value.
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_SetParameterStringWithBQType(JDBCStatementHandle statementId, JDBCInt32 paramIndex, const JDBCChar* value, JDBCDataType dataType, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;


#ifdef __cplusplus
}
#endif

#endif // JDBC_JDBC_PARAMETER_API_H

