#pragma once

/**
 * @file JDBCDefines.h  
 * @brief Core definitions for JDBCHelper
 */


#ifndef JDBCDEFINES_H
#define JDBCDEFINES_H

#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

// ============================================================================
// Platform Detection
// ============================================================================
#ifdef _WIN32
    #ifndef JDBC_WINDOWS
        #define JDBC_WINDOWS
    #endif
    #ifdef JDBC_EXPORTS
        #define JDBC_EXPORT __declspec(dllexport)
    #else
        #define JDBC_EXPORT __declspec(dllimport)
    #endif
    #define JDBC_CALL __stdcall
    #define JDBC_PATH_SEPARATOR "\\"
    #define JDBC_ENV_PATH_SEPARATOR ";"
#elif defined(__APPLE__)
    #ifndef JDBC_MACOS
    #define JDBC_MACOS
    #endif
    #ifdef JDBC_EXPORTS
        #define JDBC_EXPORT __attribute__((visibility("default")))
    #else
        #define JDBC_EXPORT
    #endif
    #define JDBC_CALL
    #define JDBC_PATH_SEPARATOR "/"
    #define JDBC_ENV_PATH_SEPARATOR ":"
#else
    #define JDBC_LINUX
    #ifdef JDBC_EXPORTS
        #define JDBC_EXPORT __attribute__((visibility("default")))
    #else
        #define JDBC_EXPORT
    #endif
    #define JDBC_CALL
    #define JDBC_PATH_SEPARATOR "/"
    #define JDBC_ENV_PATH_SEPARATOR ":"
#endif

// ============================================================================
// Cross-platform String Macros (for legacy compatibility)
// ============================================================================
// Note: Main string macros are defined at the bottom of this file

// ============================================================================
// API and Exception Macros
// ============================================================================
#define JDBC_API              JDBC_EXPORT JDBC_CALL
#ifdef __cplusplus
    #define JDBC_NOTHROW      noexcept
#else
    #define JDBC_NOTHROW
#endif

// ============================================================================
// Basic Type Definitions
// ============================================================================
typedef int             JDBCBool;
typedef int8_t          JDBCInt8;
typedef int16_t         JDBCInt16;
typedef int32_t         JDBCInt32;
typedef int64_t         JDBCInt64;
typedef uint8_t         JDBCUInt8;
typedef uint16_t        JDBCUInt16;
typedef uint32_t        JDBCUInt32;
typedef uint64_t        JDBCUInt64;
typedef float           JDBCFloat;
typedef double          JDBCDouble;
typedef size_t          JDBCSize;

// Character and string types - UTF-8 on all platforms
typedef char        JDBCChar;
typedef char*       JDBCString;
typedef const char* JDBCConstString;

typedef unsigned char   JDBCByte;

// ============================================================================
// Date/Time Types
// ============================================================================
typedef struct {
    JDBCInt32     year;       // Year (e.g., 2024)
    JDBCInt32     month;      // Month (1-12)
    JDBCInt32     day;        // Day (1-31)
    JDBCInt32     hour;       // Hour (0-23)
    JDBCInt32     minute;     // Minute (0-59)
    JDBCInt32     second;     // Second (0-59)
    JDBCInt32     nanosecond; // Nanosecond (0-999999999)
} JDBCTimestamp;

typedef struct {
    JDBCInt32     year;       // Year (e.g., 2024)
    JDBCInt32     month;      // Month (1-12)
    JDBCInt32     day;        // Day (1-31)
} JDBCDate;

typedef struct {
    JDBCInt32     hour;       // Hour (0-23)
    JDBCInt32     minute;     // Minute (0-59)
    JDBCInt32     second;     // Second (0-59)
    JDBCInt32     nanosecond; // Nanosecond (0-999999999)
} JDBCTime;

// ============================================================================
// Boolean Constants
// ============================================================================
#define JDBC_TRUE         1
#define JDBC_FALSE        0

// ============================================================================
// Constants and Limits
// ============================================================================
#define JDBC_MAX_STRING_LENGTH        1024
#define JDBC_MAX_URL_LENGTH           2048
#define JDBC_MAX_PATH_LENGTH          2048
#define JDBC_MAX_SESSION_ID_LENGTH    64
#define JDBC_MAX_CONNECTION_ID_LENGTH 64
#define JDBC_MAX_COLUMN_NAME_LENGTH   256
#define JDBC_MAX_TYPE_NAME_LENGTH     128
#define JDBC_MAX_ERROR_MESSAGE_LENGTH 1024
#define JDBC_MAX_SQL_STATE_LENGTH     16
#define JDBC_MAX_CATEGORY_LENGTH      64
#define JDBC_MAX_SQL_LENGTH           8192
#define JDBC_MAX_ADDITIONAL_PROPERTIES 32
#define JDBC_MAX_DRIVER_CLASSES       8

// ============================================================================
// Default Values
// ============================================================================
#define JDBC_DEFAULT_CONNECTION_TIMEOUT   30
#define JDBC_DEFAULT_QUERY_TIMEOUT        0
#define JDBC_DEFAULT_MAX_POOL_SIZE        10
#define JDBC_DEFAULT_MIN_POOL_SIZE        1
#define JDBC_DEFAULT_FETCH_SIZE           100

// ============================================================================
// Special Values
// ============================================================================
#define JDBC_INVALID_HANDLE           ((void*)0)
#define JDBC_INVALID_SESSION_HANDLE   0
#define JDBC_NO_TIMEOUT               0
#define JDBC_CURRENT_ROW             -1

// ============================================================================
// Library Information
// ============================================================================
#define JDBC_JDBC_CONNECTOR_VERSION_MAJOR    1
#define JDBC_JDBC_CONNECTOR_VERSION_MINOR    0
#define JDBC_JDBC_CONNECTOR_VERSION_PATCH    0
#define JDBC_JDBC_CONNECTOR_VERSION_STRING   "1.0.0"

// ============================================================================
// JDBC SQL Types Constants (from java.sql.Types)
// ============================================================================

// Basic SQL Types
#define JDBC_TYPE_BIT                  -7
#define JDBC_TYPE_TINYINT              -6
#define JDBC_TYPE_SMALLINT              5
#define JDBC_TYPE_INTEGER               4
#define JDBC_TYPE_BIGINT               -5
#define JDBC_TYPE_FLOAT                 6
#define JDBC_TYPE_REAL                  7
#define JDBC_TYPE_DOUBLE                8
#define JDBC_TYPE_NUMERIC               2
#define JDBC_TYPE_DECIMAL               3

// Character Types
#define JDBC_TYPE_CHAR                  1
#define JDBC_TYPE_VARCHAR              12
#define JDBC_TYPE_LONGVARCHAR          -1
#define JDBC_TYPE_NCHAR               -15
#define JDBC_TYPE_NVARCHAR             -9
#define JDBC_TYPE_LONGNVARCHAR        -16

// Date/Time Types
#define JDBC_TYPE_DATE                 91
#define JDBC_TYPE_TIME                 92
#define JDBC_TYPE_TIMESTAMP            93
#define JDBC_TYPE_TIME_WITH_TIMEZONE  2013   // Java 8+ java.sql.Types.TIME_WITH_TIMEZONE
#define JDBC_TYPE_TIMESTAMP_WITH_TIMEZONE 2014 // Java 8+ java.sql.Types.TIMESTAMP_WITH_TIMEZONE (Cassandra, etc.)

// Binary Types
#define JDBC_TYPE_BINARY               -2
#define JDBC_TYPE_VARBINARY            -3
#define JDBC_TYPE_LONGVARBINARY        -4

// Special Types
#define JDBC_TYPE_NULL                  0
#define JDBC_TYPE_OTHER              1111
#define JDBC_TYPE_JAVA_OBJECT        2000
#define JDBC_TYPE_DISTINCT           2001
#define JDBC_TYPE_STRUCT             2002
#define JDBC_TYPE_ARRAY              2003
#define JDBC_TYPE_BLOB               2004
#define JDBC_TYPE_CLOB               2005
#define JDBC_TYPE_REF                2006
#define JDBC_TYPE_DATALINK             70
#define JDBC_TYPE_BOOLEAN              16
#define JDBC_TYPE_ROWID                -8
#define JDBC_TYPE_NCLOB              2011
#define JDBC_TYPE_SQLXML             2009

// ============================================================================
// Multi ResultSet Close Options (from java.sql.Statement)
// ============================================================================
#define JDBC_CLOSE_CURRENT_RESULT      1
#define JDBC_KEEP_CURRENT_RESULT       2
#define JDBC_CLOSE_ALL_RESULTS         3

// ============================================================================
// Macros
// ============================================================================
#define JDBC_UNUSED(x) ((void)(x))
#define JDBC_ARRAY_SIZE(a) (sizeof(a) / sizeof((a)[0]))

// Safe string operations for JDBCChar type (UTF-8 char on all platforms)
// Case-insensitive string comparison (cross-platform)
#ifdef JDBC_WINDOWS
    #define JDBC_STRICMP(s1, s2)  _stricmp(s1, s2)
#else
    #define JDBC_STRICMP(s1, s2)  strcasecmp(s1, s2)
#endif

#ifdef JDBC_WINDOWS
    #define JDBC_STRCPY(dest, src, size) strcpy_s(dest, size, src)
    #define JDBC_STRNCPY(dest, src, size) strncpy_s(dest, size, src, _TRUNCATE)
    #define JDBC_STRLEN(str) strlen(str)
    #define JDBC_STRCMP(s1, s2) strcmp(s1, s2)
    #define JDBC_STRNCMP(s1, s2, n) strncmp(s1, s2, n)
    #define JDBC_STRCAT(dest, src, size) strcat_s(dest, size, src)
    #define JDBC_SPRINTF(dest, size, fmt, ...) sprintf_s(dest, size, fmt, ##__VA_ARGS__)
    #define JDBC_SNPRINTF(dest, size, fmt, ...) _snprintf_s(dest, size, _TRUNCATE, fmt, ##__VA_ARGS__)
    #define JDBC_ITOA(value, dest, size, radix) _itoa_s(value, dest, size, radix)
#else
    #include <stdio.h>
    #include <string.h>
    #define JDBC_STRCPY(dest, src, size) do { strncpy(dest, src, (size)-1); (dest)[(size)-1] = '\0'; } while(0)
    #define JDBC_STRNCPY(dest, src, size) do { strncpy(dest, src, (size)-1); (dest)[(size)-1] = '\0'; } while(0)
    #define JDBC_STRLEN(str) strlen(str)
    #define JDBC_STRCMP(s1, s2) strcmp(s1, s2)
    #define JDBC_STRNCMP(s1, s2, n) strncmp(s1, s2, n)
    #define JDBC_STRCAT(dest, src, size) do { strncat(dest, src, (size)-strlen(dest)-1); } while(0)
    #define JDBC_SPRINTF(dest, size, fmt, ...) snprintf(dest, size, fmt, ##__VA_ARGS__)
    #define JDBC_SNPRINTF(dest, size, fmt, ...) snprintf(dest, size, fmt, ##__VA_ARGS__)
    // Custom itoa/i64toa implementation for non-Windows
    static inline void jdbc_itoa_impl(int value, char* dest, size_t size, int radix) {
        if (radix == 10) { snprintf(dest, size, "%d", value); }
        else if (radix == 16) { snprintf(dest, size, "%x", value); }
        else { dest[0] = '\0'; }
    }
    static inline void jdbc_i64toa_impl(long long value, char* dest, size_t size, int radix) {
        if (radix == 10) { snprintf(dest, size, "%lld", value); }
        else if (radix == 16) { snprintf(dest, size, "%llx", value); }
        else { dest[0] = '\0'; }
    }
    #define JDBC_ITOA(value, dest, size, radix) jdbc_itoa_impl(value, dest, size, radix)
#endif

// Cross-platform compatibility macros for direct usage
#ifndef JDBC_WINDOWS
    // Provide _s function compatibility for non-Windows platforms
    #ifndef strcpy_s
        #define strcpy_s(dest, size, src) do { strncpy(dest, src, (size)-1); (dest)[(size)-1] = '\0'; } while(0)
    #endif
    #ifndef strncpy_s
        #define strncpy_s(dest, size, src, count) do { strncpy(dest, src, ((count) < (size)-1) ? (count) : (size)-1); (dest)[(size)-1] = '\0'; } while(0)
    #endif
    #ifndef strcat_s
        #define strcat_s(dest, size, src) strncat(dest, src, (size)-strlen(dest)-1)
    #endif
    #ifndef sprintf_s
        #define sprintf_s(dest, size, fmt, ...) snprintf(dest, size, fmt, ##__VA_ARGS__)
    #endif
    #ifndef _snprintf_s
        #define _snprintf_s(dest, size, count, fmt, ...) snprintf(dest, size, fmt, ##__VA_ARGS__)
    #endif
    #ifndef _itoa_s
        #define _itoa_s(value, dest, size, radix) jdbc_itoa_impl(value, dest, size, radix)
    #endif
    #ifndef _i64toa_s
        #define _i64toa_s(value, dest, size, radix) jdbc_i64toa_impl((long long)(value), dest, size, radix)
    #endif
    #ifndef _TRUNCATE
        #define _TRUNCATE ((size_t)-1)
    #endif
    #ifndef sscanf_s
        #define sscanf_s sscanf
    #endif
#endif

#ifdef __cplusplus
}
#endif


// ============================================================================
// Cross-platform safe string macros
// ============================================================================
#ifdef _WIN32
    #define JDBC_STRCPY_S(dest, size, src)        strcpy_s(dest, size, src)
    #define JDBC_STRNCPY_S(dest, size, src, count) strncpy_s(dest, size, src, count)
    #define JDBC_SPRINTF_S(dest, size, fmt, ...)   sprintf_s(dest, size, fmt, __VA_ARGS__)
    #define JDBC_ITOA_S(val, buf, size, radix)     _itoa_s(val, buf, size, radix)
    #define JDBC_I64TOA_S(val, buf, size, radix)   _i64toa_s(val, buf, size, radix)
#else
    #define JDBC_STRCPY_S(dest, size, src)        do { strncpy(dest, src, (size)-1); (dest)[(size)-1] = '\0'; } while(0)
    #define JDBC_STRNCPY_S(dest, size, src, count) do { strncpy(dest, src, (count)); (dest)[(size)-1] = '\0'; } while(0)
    #define JDBC_SPRINTF_S(dest, size, fmt, ...)   snprintf(dest, size, fmt, __VA_ARGS__)
    #define JDBC_ITOA_S(val, buf, size, radix)     snprintf(buf, size, "%d", val)
    #define JDBC_I64TOA_S(val, buf, size, radix)   snprintf(buf, size, "%lld", (long long)(val))
#endif

#endif // JDBCDEFINES_H