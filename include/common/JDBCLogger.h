#pragma once

/**
 * @file JDBCLogger.h
 * @brief Logging functionality
 */



#ifndef JDBCLOGGER_H
#define JDBCLOGGER_H

#include "JDBCDefines.h"

#ifdef __cplusplus
extern "C" {
#endif

// Log levels
typedef enum {
    JDBC_LOG_TRACE = 0,
    JDBC_LOG_DEBUG = 1,
    JDBC_LOG_INFO  = 2,
    JDBC_LOG_WARN  = 3,
    JDBC_LOG_ERROR = 4,
    JDBC_LOG_FATAL = 5,
    JDBC_LOG_OFF   = 6
} JDBCLogLevel;

// Logger functions
void JDBCLogger_SetLogLevel(JDBCLogLevel level);
JDBCLogLevel JDBCLogger_GetLogLevel();
void JDBCLogger_Log(JDBCLogLevel level, const JDBCChar* format, ...);
void JDBCLogger_Info(const JDBCChar* format, ...);
void JDBCLogger_Debug(const JDBCChar* format, ...);
void JDBCLogger_Warn(const JDBCChar* format, ...);
void JDBCLogger_Error(const JDBCChar* format, ...);
void JDBCLogger_Fatal(const JDBCChar* format, ...);

// Convenience macros
#define JDBC_LOG_TRACE_MSG(msg, ...) JDBCLogger_Log(JDBC_LOG_TRACE, msg, ##__VA_ARGS__)
#define JDBC_LOG_DEBUG_MSG(msg, ...) JDBCLogger_Log(JDBC_LOG_DEBUG, msg, ##__VA_ARGS__)
#define JDBC_LOG_INFO_MSG(msg, ...)  JDBCLogger_Info(msg, ##__VA_ARGS__)
#define JDBC_LOG_WARN_MSG(msg, ...)  JDBCLogger_Warn(msg, ##__VA_ARGS__)
#define JDBC_LOG_ERROR_MSG(msg, ...) JDBCLogger_Error(msg, ##__VA_ARGS__)
#define JDBC_LOG_FATAL_MSG(msg, ...) JDBCLogger_Fatal(msg, ##__VA_ARGS__)

#ifdef __cplusplus
}
#endif

#endif // JDBCLOGGER_H