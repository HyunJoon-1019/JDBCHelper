#pragma once

/**
 * @file JDBCHelper_ResultSet_API.h
 * @brief ResultSet API declarations
 */

#ifndef JDBC_JDBC_RESULTSET_API_H
#define JDBC_JDBC_RESULTSET_API_H

#include "../common/JDBCDefines.h"
#include "../common/JDBCStructs.h"
#include "../common/JDBCEnums.h"

#ifdef __cplusplus
extern "C" {
#endif

// ============================================================================
// ResultSet APIs
// ============================================================================

/**
 * @brief Move cursor to next row in result set
 * @param resultSetId Result set handle
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if next row exists, JDBC_FALSE if no more rows
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_ResultSetNext(JDBCResultSetHandle resultSetId, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Move cursor to first row in result set
 * @param resultSetId Result set handle
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if first row exists, JDBC_FALSE otherwise
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_ResultSetFirst(JDBCResultSetHandle resultSetId, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Move cursor to last row in result set
 * @param resultSetId Result set handle
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if last row exists, JDBC_FALSE otherwise
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_ResultSetLast(JDBCResultSetHandle resultSetId, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Move cursor to previous row in result set
 * @param resultSetId Result set handle
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if previous row exists, JDBC_FALSE otherwise
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_ResultSetPrevious(JDBCResultSetHandle resultSetId, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Move cursor before the first row
 * @param resultSetId Result set handle
 * @param errorInfo Error information structure
 * @return JDBC_TRUE on success, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_ResultSetBeforeFirst(JDBCResultSetHandle resultSetId, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Move cursor after the last row
 * @param resultSetId Result set handle
 * @param errorInfo Error information structure
 * @return JDBC_TRUE on success, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_ResultSetAfterLast(JDBCResultSetHandle resultSetId, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Move cursor to absolute position (1-based index)
 * @param resultSetId Result set handle
 * @param row Row number (1-based, negative values count from end)
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if row exists at position, JDBC_FALSE otherwise
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_ResultSetAbsolute(JDBCResultSetHandle resultSetId, JDBCInt32 row, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Move cursor relative to current position
 * @param resultSetId Result set handle
 * @param rows Number of rows to move (positive=forward, negative=backward)
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if target row exists, JDBC_FALSE otherwise
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_ResultSetRelative(JDBCResultSetHandle resultSetId, JDBCInt32 rows, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Check if cursor is before the first row
 * @param resultSetId Result set handle
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if before first row, JDBC_FALSE otherwise
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_ResultSetIsBeforeFirst(JDBCResultSetHandle resultSetId, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Check if cursor is after the last row
 * @param resultSetId Result set handle
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if after last row, JDBC_FALSE otherwise
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_ResultSetIsAfterLast(JDBCResultSetHandle resultSetId, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Check if ResultSet is empty (has no rows)
 * Useful to distinguish between empty ResultSet (valid execution, no data) vs ResultSet with data
 * @param resultSetId Result set handle
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if ResultSet is empty (no rows), JDBC_FALSE if it has data
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_ResultSetIsEmpty(JDBCResultSetHandle resultSetId, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Check if cursor is on the first row
 * @param resultSetId Result set handle
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if on first row, JDBC_FALSE otherwise
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_ResultSetIsFirst(JDBCResultSetHandle resultSetId, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Check if cursor is on the last row
 * @param resultSetId Result set handle
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if on last row, JDBC_FALSE otherwise
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_ResultSetIsLast(JDBCResultSetHandle resultSetId, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Get current row number (1-based)
 * @param resultSetId Result set handle
 * @param errorInfo Error information structure
 * @return Row number (1-based), 0 if before first or after last, -1 on error
 */
JDBC_EXPORT JDBCInt32 JDBC_CALL JDBC_ResultSetGetRow(JDBCResultSetHandle resultSetId, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Get string value from current row
 * @param resultSetId Result set handle
 * @param columnIndex Column index (1-based)
 * @param buffer Buffer to fill
 * @param bufferSize Buffer size
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_GetString(JDBCResultSetHandle resultSetId, JDBCInt32 columnIndex, JDBCChar* buffer, JDBCSize bufferSize, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Get string value from current row by column name
 * @param resultSetId Result set handle
 * @param columnName Column name
 * @param buffer Buffer to fill
 * @param bufferSize Buffer size
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_GetStringByName(JDBCResultSetHandle resultSetId, const JDBCChar* columnName, JDBCChar* buffer, JDBCSize bufferSize, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Get UTF-8 byte length of string value for buffer pre-allocation
 * @param resultSetId Result set handle
 * @param columnIndex Column index (1-based)
 * @param errorInfo Error information structure
 * @return Byte length on success, 0 if NULL, -1 on failure
 */
JDBC_EXPORT JDBCInt32 JDBC_CALL JDBC_GetStringLength(JDBCResultSetHandle resultSetId, JDBCInt32 columnIndex, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Get UTF-8 byte length of string value by column name for buffer pre-allocation
 * @param resultSetId Result set handle
 * @param columnName Column name
 * @param errorInfo Error information structure
 * @return Byte length on success, 0 if NULL, -1 on failure
 */
JDBC_EXPORT JDBCInt32 JDBC_CALL JDBC_GetStringLengthByName(JDBCResultSetHandle resultSetId, const JDBCChar* columnName, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Get integer value from current row
 * @param resultSetId Result set handle
 * @param columnIndex Column index (1-based)
 * @param value Pointer to integer to fill
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_GetInt(JDBCResultSetHandle resultSetId, JDBCInt32 columnIndex, JDBCInt32* value, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Get double value from current row
 * @param resultSetId Result set handle
 * @param columnIndex Column index (1-based)
 * @param value Pointer to double to fill
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_GetDouble(JDBCResultSetHandle resultSetId, JDBCInt32 columnIndex, JDBCDouble* value, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Get column count in result set
 * @param resultSetId Result set handle
 * @param errorInfo Error information structure
 * @return Column count, -1 on failure
 */
JDBC_EXPORT JDBCInt32 JDBC_CALL JDBC_GetColumnCount(JDBCResultSetHandle resultSetId, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Check if value is NULL
 * @param resultSetId Result set handle
 * @param columnIndex Column index (1-based)
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if NULL, JDBC_FALSE if not NULL
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_IsNull(JDBCResultSetHandle resultSetId, JDBCInt32 columnIndex, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Get integer value from current row by column name
 * @param resultSetId Result set handle
 * @param columnName Column name
 * @param value Pointer to integer to fill
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_GetIntByName(JDBCResultSetHandle resultSetId, const JDBCChar* columnName, JDBCInt32* value, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Get double value from current row by column name
 * @param resultSetId Result set handle
 * @param columnName Column name
 * @param value Pointer to double to fill
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_GetDoubleByName(JDBCResultSetHandle resultSetId, const JDBCChar* columnName, JDBCDouble* value, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Get long/bigint value from current row
 * @param resultSetId Result set handle
 * @param columnIndex Column index (1-based)
 * @param value Pointer to long to fill
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_GetLong(JDBCResultSetHandle resultSetId, JDBCInt32 columnIndex, JDBCInt64* value, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Get long/bigint value from current row by column name
 * @param resultSetId Result set handle
 * @param columnName Column name
 * @param value Pointer to long to fill
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_GetLongByName(JDBCResultSetHandle resultSetId, const JDBCChar* columnName, JDBCInt64* value, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Get float value from current row
 * @param resultSetId Result set handle
 * @param columnIndex Column index (1-based)
 * @param value Pointer to float to fill
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_GetFloat(JDBCResultSetHandle resultSetId, JDBCInt32 columnIndex, JDBCFloat* value, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Get float value from current row by column name
 * @param resultSetId Result set handle
 * @param columnName Column name
 * @param value Pointer to float to fill
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_GetFloatByName(JDBCResultSetHandle resultSetId, const JDBCChar* columnName, JDBCFloat* value, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Get boolean value from current row
 * @param resultSetId Result set handle
 * @param columnIndex Column index (1-based)
 * @param value Pointer to boolean to fill
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_GetBool(JDBCResultSetHandle resultSetId, JDBCInt32 columnIndex, JDBCBool* value, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Get boolean value from current row by column name
 * @param resultSetId Result set handle
 * @param columnName Column name
 * @param value Pointer to boolean to fill
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_GetBoolByName(JDBCResultSetHandle resultSetId, const JDBCChar* columnName, JDBCBool* value, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Check if value is NULL by column name
 * @param resultSetId Result set handle
 * @param columnName Column name
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if NULL, JDBC_FALSE if not NULL
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_IsNullByName(JDBCResultSetHandle resultSetId, const JDBCChar* columnName, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Get column type information
 * @param resultSetId Result set handle
 * @param columnIndex Column index (1-based)
 * @param sqlType Pointer to store SQL type
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_GetColumnType(JDBCResultSetHandle resultSetId, JDBCInt32 columnIndex, JDBCSqlType* sqlType, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Get column name by index
 * @param resultSetId Result set handle
 * @param columnIndex Column index (1-based)
 * @param columnName Buffer to store column name
 * @param bufferSize Size of buffer
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_GetColumnName(JDBCResultSetHandle resultSetId, JDBCInt32 columnIndex, JDBCChar* columnName, JDBCSize bufferSize, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Check if column is numeric type (supports precision and scale)
 * @param resultSetId Result set handle
 * @param columnIndex Column index (1-based)
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if column is numeric type, JDBC_FALSE otherwise or on error
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_IsNumericColumn(JDBCResultSetHandle resultSetId, JDBCInt32 columnIndex, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Get string representation of any column value (automatic type conversion)
 * @param resultSetId Result set handle
 * @param columnIndex Column index (1-based)
 * @param buffer Buffer to fill
 * @param bufferSize Buffer size
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_GetStringAuto(JDBCResultSetHandle resultSetId, JDBCInt32 columnIndex, JDBCChar* buffer, JDBCSize bufferSize, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Get string representation of any column value by name (automatic type conversion)
 * @param resultSetId Result set handle
 * @param columnName Column name
 * @param buffer Buffer to fill
 * @param bufferSize Buffer size
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_GetStringAutoByName(JDBCResultSetHandle resultSetId, const JDBCChar* columnName, JDBCChar* buffer, JDBCSize bufferSize, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Get timestamp value from current row
 * @param resultSetId Result set handle
 * @param columnIndex Column index (1-based)
 * @param timestamp Pointer to timestamp structure to fill
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_GetTimestamp(JDBCResultSetHandle resultSetId, JDBCInt32 columnIndex, JDBCTimestamp* timestamp, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Get timestamp value from current row by column name
 * @param resultSetId Result set handle
 * @param columnName Column name
 * @param timestamp Pointer to timestamp structure to fill
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_GetTimestampByName(JDBCResultSetHandle resultSetId, const JDBCChar* columnName, JDBCTimestamp* timestamp, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Get BLOB data from current row
 * @param resultSetId Result set handle
 * @param columnIndex Column index (1-based)
 * @param buffer Buffer to fill with BLOB data
 * @param bufferSize Size of buffer
 * @param actualSize Pointer to store actual BLOB size
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_GetBlob(JDBCResultSetHandle resultSetId, JDBCInt32 columnIndex, JDBCByte* buffer, JDBCSize bufferSize, JDBCSize* actualSize, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Get BLOB data from current row by column name
 * @param resultSetId Result set handle
 * @param columnName Column name
 * @param buffer Buffer to fill with BLOB data
 * @param bufferSize Size of buffer
 * @param actualSize Pointer to store actual BLOB size
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_GetBlobByName(JDBCResultSetHandle resultSetId, const JDBCChar* columnName, JDBCByte* buffer, JDBCSize bufferSize, JDBCSize* actualSize, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Get BLOB size from current row
 * @param resultSetId Result set handle
 * @param columnIndex Column index (1-based)
 * @param blobSize Pointer to store BLOB size
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_GetBlobSize(JDBCResultSetHandle resultSetId, JDBCInt32 columnIndex, JDBCSize* blobSize, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Get column information
 * @param resultSetId Result set handle
 * @param columnIndex Column index (1-based)
 * @param columnInfo Column information structure to fill
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_GetColumnInfo(JDBCResultSetHandle resultSetId, JDBCInt32 columnIndex, JDBCColumnInfo* columnInfo, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Get value from current row by column index
 * @param resultSetId Result set handle
 * @param columnIndex Column index (1-based)
 * @param value Value structure to fill
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_GetValue(JDBCResultSetHandle resultSetId, JDBCInt32 columnIndex, JDBCVariant* value, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Get value from current row by column name
 * @param resultSetId Result set handle
 * @param columnName Column name
 * @param value Value structure to fill
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_GetValueByName(JDBCResultSetHandle resultSetId, const JDBCChar* columnName, JDBCVariant* value, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Close result set
 * @param resultSetId Result set handle
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_CloseResultSet(JDBCResultSetHandle resultSetId, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Get integer value from result set
 * @param resultSetHandle ResultSet handle
 * @param columnIndex Column index (1-based)
 * @param value Output integer value
 * @param errorInfo Error information output
 * @return JDBC_TRUE on success, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_GetIntegerValue(
    JDBCResultSetHandle resultSetHandle,
    JDBCInt32 columnIndex,
    JDBCInt32* value,
    JDBCErrorInfo* errorInfo
) JDBC_NOTHROW;

/**
 * @brief Get long value from result set
 * @param resultSetHandle ResultSet handle
 * @param columnIndex Column index (1-based)
 * @param value Output long value
 * @param errorInfo Error information output
 * @return JDBC_TRUE on success, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_GetLongValue(
    JDBCResultSetHandle resultSetHandle,
    JDBCInt32 columnIndex,
    JDBCInt64* value,
    JDBCErrorInfo* errorInfo
) JDBC_NOTHROW;

/**
 * @brief Get double value from result set
 * @param resultSetHandle ResultSet handle
 * @param columnIndex Column index (1-based)
 * @param value Output double value
 * @param errorInfo Error information output
 * @return JDBC_TRUE on success, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_GetDoubleValue(
    JDBCResultSetHandle resultSetHandle,
    JDBCInt32 columnIndex,
    JDBCDouble* value,
    JDBCErrorInfo* errorInfo
) JDBC_NOTHROW;

/**
 * @brief Get timestamp value from result set
 * @param resultSetHandle ResultSet handle
 * @param columnIndex Column index (1-based)
 * @param timestamp Output timestamp structure
 * @param errorInfo Error information output
 * @return JDBC_TRUE on success, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_GetTimestampValue(
    JDBCResultSetHandle resultSetHandle,
    JDBCInt32 columnIndex,
    JDBCTimestamp* timestamp,
    JDBCErrorInfo* errorInfo
) JDBC_NOTHROW;

/**
 * @brief Get string value from result set
 * @param resultSetHandle ResultSet handle
 * @param columnIndex Column index (1-based)
 * @param buffer Output string buffer
 * @param bufferSize Size of buffer
 * @param actualLength Actual string length (output)
 * @param errorInfo Error information output
 * @return JDBC_TRUE on success, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_GetStringValue(
    JDBCResultSetHandle resultSetHandle,
    JDBCInt32 columnIndex,
    JDBCChar* buffer,
    JDBCInt32 bufferSize,
    JDBCInt32* actualLength,
    JDBCErrorInfo* errorInfo
) JDBC_NOTHROW;

/**
 * @brief Get binary data from result set
 * @param resultSetHandle ResultSet handle
 * @param columnIndex Column index (1-based)
 * @param buffer Output binary buffer
 * @param bufferSize Size of buffer
 * @param actualLength Actual data length (output)
 * @param errorInfo Error information output
 * @return JDBC_TRUE on success, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_GetBinaryValue(
    JDBCResultSetHandle resultSetHandle,
    JDBCInt32 columnIndex,
    JDBCByte* buffer,
    JDBCInt32 bufferSize,
    JDBCInt32* actualLength,
    JDBCErrorInfo* errorInfo
) JDBC_NOTHROW;

/**
 * @brief Get strongly-typed column value from result set
 * @param resultSetHandle ResultSet handle
 * @param columnIndex Column index (1-based)
 * @param columnType Expected column type
 * @param value Output value buffer
 * @param valueSize Size of value buffer
 * @param errorInfo Error information output
 * @return JDBC_TRUE on success, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_GetTypedColumnValue(
    JDBCResultSetHandle resultSetHandle,
    JDBCInt32 columnIndex,
    JDBCColumnType columnType,
    void* value,
    JDBCInt32 valueSize,
    JDBCErrorInfo* errorInfo
) JDBC_NOTHROW;


#ifdef __cplusplus
}
#endif

#endif // JDBC_JDBC_RESULTSET_API_H
