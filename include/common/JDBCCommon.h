#pragma once

/**
 * @file JDBCCommon.h
 * @brief Common utility functions
 */

#ifndef JDBCCOMMON_H
#define JDBCCOMMON_H

#include "JDBCDefines.h"
#include "JDBCEnums.h"

#ifdef __cplusplus
extern "C" {
#endif

// String utility functions
JDBCBool IsStringEmpty(const JDBCChar* str);
JDBCSize GetStringLength(const JDBCChar* str);
JDBCBool StringsEqual(const JDBCChar* str1, const JDBCChar* str2);
JDBCResult CopyString(JDBCChar* dest, JDBCSize destSize, const JDBCChar* src);

// String trimming functions
JDBCResult TrimLeft(JDBCChar* str);
JDBCResult TrimRight(JDBCChar* str);
JDBCResult Trim(JDBCChar* str);

// JVM initialization functions
bool InitializePortableJVM();
void ShutdownJVM();

#ifdef __cplusplus
}

// C++ namespace for additional utilities
namespace JDBCCommon {
    JDBCBool IsStringEmpty(const JDBCChar* str);
    JDBCSize GetStringLength(const JDBCChar* str);
    JDBCBool StringsEqual(const JDBCChar* str1, const JDBCChar* str2);
    JDBCResult CopyString(JDBCChar* dest, JDBCSize destSize, const JDBCChar* src);

    // String trimming functions
    JDBCResult TrimLeft(JDBCChar* str);
    JDBCResult TrimRight(JDBCChar* str);
    JDBCResult Trim(JDBCChar* str);
}
#endif

#endif // JDBCCOMMON_H