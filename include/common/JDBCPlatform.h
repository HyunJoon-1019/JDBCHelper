#pragma once

/**
 * @file JDBCPlatform.h
 * @brief Platform-specific functionality
 */

#ifndef JDBCPLATFORM_H
#define JDBCPLATFORM_H

// Suppress common compiler warnings
#ifdef _WIN32
    // Disable warning about conversion from 'size_t' to 'int', possible loss of data
    #pragma warning(disable: 4267)
    // Disable warning about conversion from 'int' to 'size_t', signed/unsigned mismatch
    #pragma warning(disable: 4018)
    // Disable warning about unreferenced formal parameter
    #pragma warning(disable: 4100)
    // Disable warning about potentially uninitialized local variable
    #pragma warning(disable: 4701)
    // Disable warning about deprecated POSIX function names
    #pragma warning(disable: 4996)
    // Disable warning about conditional expression is constant
    #pragma warning(disable: 4127)
    // Disable warning about assignment operator could not be generated
    #pragma warning(disable: 4512)
#endif

#include "JDBCDefines.h"

#ifdef __cplusplus
extern "C" {
#endif

// Time functions
JDBCInt64 JDBCPlatform_GetCurrentTimeMillis();

// File system functions
JDBCBool JDBCPlatform_FileExists(const JDBCChar* filePath);
JDBCBool JDBCPlatform_DirectoryExists(const JDBCChar* dirPath);

// System functions
void JDBCPlatform_Sleep(JDBCInt32 milliseconds);
JDBCInt32 JDBCPlatform_GetLastError();

#ifdef __cplusplus
}
#endif

#endif // JDBCPLATFORM_H