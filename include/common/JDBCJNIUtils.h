#pragma once

/**
 * @file JDBCJNIUtils.h
 * @brief Shared JNI utility functions for JDBCHelper API modules
 *
 * Provides common JNI environment access and exception handling
 * used across all API implementation files.
 */

#ifndef JDBC_JNI_UTILS_H
#define JDBC_JNI_UTILS_H

#include "JDBCDefines.h"
#include "JDBCStructs.h"
#include "../core/JDBCJVMManager.h"
#include <jni.h>

// Shared JNI environment accessor (defined in JDBCInternalState.cpp)
JNIEnv* JDBC_GetJNIEnv();

// Forward declaration - implemented in JDBCHelper_API.cpp
void extractSQLExceptionInfo(JNIEnv* env, JDBCErrorInfo* errorInfo);

#endif // JDBC_JNI_UTILS_H
