#pragma once

/**
 * @file JDBCHelper_Utility_API.h
 * @brief Utility API declarations
 */

#ifndef JDBC_JDBC_UTILITY_API_H
#define JDBC_JDBC_UTILITY_API_H

#include "../common/JDBCDefines.h"
#include "../common/JDBCStructs.h"
#include "../common/JDBCEnums.h"

#ifdef __cplusplus
extern "C" {
#endif

// ============================================================================
// Utility APIs
// ============================================================================

/**
 * @brief Set log level for the library
 * @param logLevel Log level (0=TRACE, 1=DEBUG, 2=INFO, 3=WARN, 4=ERROR, 5=FATAL, 6=OFF)
 */
JDBC_EXPORT void JDBC_CALL JDBC_SetLogLevel(JDBCInt32 logLevel) JDBC_NOTHROW;

/**
 * @brief Get current log level
 * @return Current log level (0=TRACE, 1=DEBUG, 2=INFO, 3=WARN, 4=ERROR, 5=FATAL, 6=OFF)
 */
JDBC_EXPORT JDBCInt32 JDBC_CALL JDBC_GetLogLevel() JDBC_NOTHROW;

/**
 * @brief Log a message with specified level
 * @param logLevel Log level (0=TRACE, 1=DEBUG, 2=INFO, 3=WARN, 4=ERROR, 5=FATAL)
 * @param message Log message
 */
JDBC_EXPORT void JDBC_CALL JDBC_LogMessage(JDBCInt32 logLevel, const JDBCChar* message) JDBC_NOTHROW;

/**
 * @brief Log an info message
 * @param message Log message
 */
JDBC_EXPORT void JDBC_CALL JDBC_LogInfo(const JDBCChar* message) JDBC_NOTHROW;

/**
 * @brief Log an error message
 * @param message Log message
 */
JDBC_EXPORT void JDBC_CALL JDBC_LogError(const JDBCChar* message) JDBC_NOTHROW;

/**
 * @brief Log a debug message
 * @param message Log message
 */
JDBC_EXPORT void JDBC_CALL JDBC_LogDebug(const JDBCChar* message) JDBC_NOTHROW;

/**
 * @brief Log a warning message
 * @param message Log message
 */
JDBC_EXPORT void JDBC_CALL JDBC_LogWarning(const JDBCChar* message) JDBC_NOTHROW;

/**
 * @brief Remove leading whitespace from a string
 * @param str String to trim (modified in-place)
 * @return JDBC_TRUE on success, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_TrimLeft(JDBCChar* str) JDBC_NOTHROW;

/**
 * @brief Remove trailing whitespace from a string
 * @param str String to trim (modified in-place)
 * @return JDBC_TRUE on success, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_TrimRight(JDBCChar* str) JDBC_NOTHROW;

/**
 * @brief Remove leading and trailing whitespace from a string
 * @param str String to trim (modified in-place)
 * @return JDBC_TRUE on success, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_Trim(JDBCChar* str) JDBC_NOTHROW;

/**
 * @brief Parse date string to JDBCDate structure
 * @param dateStr Date string in format "YYYY-MM-DD" or "YYYYMMDD"
 * @param date Output JDBCDate structure
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if parsing successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_ParseDate(const JDBCChar* dateStr, JDBCDate* date, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Parse time string to JDBCTime structure
 * @param timeStr Time string in format "HH:MM:SS", "HH:MM:SS.nnnnnnnnn", "HHMMSS", or "HHMM"
 * @param time Output JDBCTime structure
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if parsing successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_ParseTime(const JDBCChar* timeStr, JDBCTime* time, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Parse timestamp string to JDBCTimestamp structure
 * @param timestampStr Timestamp string in format "YYYY-MM-DD HH:MM:SS", "YYYY-MM-DD HH:MM:SS.nnnnnnnnn", or "YYYYMMDDHHMMSSnnnnnnnnn"
 * @param timestamp Output JDBCTimestamp structure
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if parsing successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_ParseTimestamp(const JDBCChar* timestampStr, JDBCTimestamp* timestamp, JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Free memory allocated by library for JDBCVariant string/binary data
 * @param variant Pointer to JDBCVariant containing library-allocated memory
 * @return JDBC_TRUE if memory was freed, JDBC_FALSE if no library-allocated memory found
 * @note This is optional. Memory is automatically freed when the associated handle (CallableStatement, ResultSet, etc.) is closed.
 *       Use this function only if you need to free memory before closing the handle.
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_FreeVariant(JDBCVariant* variant) JDBC_NOTHROW;

// ============================================================================
// JDBC Driver Discovery APIs
// ============================================================================

/**
 * @brief Find JDBC driver class names in JAR file(s)
 *
 * Scans the given JAR file(s) for JDBC Driver implementations using a
 * two-phase approach:
 *   Phase 1: Read META-INF/services/java.sql.Driver (SPI standard, fast)
 *   Phase 2: Full JAR class scan with isAssignableFrom (fallback)
 *
 * This function has no side effects - it does not register drivers or
 * modify any internal state.
 *
 * @param jarPath         [IN]  Absolute path to JAR file (';' separated for multiple JARs)
 * @param outClassNames   [OUT] Array of class name buffers (caller-allocated)
 * @param maxClasses      [IN]  Maximum number of entries in outClassNames (use JDBC_MAX_DRIVER_CLASSES)
 * @param outClassCount   [OUT] Actual number of driver classes found
 * @param errorInfo       [OUT] Error information structure
 * @return JDBC_TRUE on success (even if 0 classes found), JDBC_FALSE on error
 *
 * @code
 *   JDBCChar classNames[JDBC_MAX_DRIVER_CLASSES][JDBC_MAX_STRING_LENGTH] = {};
 *   JDBCInt32 classCount = 0;
 *   JDBCErrorInfo errorInfo = {};
 *   if (JDBC_FindDriverClasses("C:/drivers/ojdbc11.jar",
 *                            classNames, JDBC_MAX_DRIVER_CLASSES,
 *                            &classCount, &errorInfo)) {
 *       for (int i = 0; i < classCount; i++)
 *           printf("Driver: %s\n", classNames[i]);
 *   }
 * @endcode
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_FindDriverClasses(
    const JDBCChar* jarPath,
    JDBCChar outClassNames[][JDBC_MAX_STRING_LENGTH],
    JDBCInt32 maxClasses,
    JDBCInt32* outClassCount,
    JDBCErrorInfo* errorInfo
) JDBC_NOTHROW;


#ifdef __cplusplus
}
#endif

#endif // JDBC_JDBC_UTILITY_API_H
