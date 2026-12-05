#pragma once

/**
 * @file JDBCJNIStringHelper.h
 * @brief Safe JNI string conversion utilities
 *
 * Provides encoding-safe conversion from native C strings to Java strings.
 * On Windows Korean systems, input may be CP949/EUC-KR encoded rather than UTF-8.
 * JNI's NewStringUTF() requires Modified UTF-8, so non-UTF-8 input causes corruption.
 * These utilities detect the encoding and convert appropriately.
 */

#ifndef JDBC_JNI_STRING_HELPER_H
#define JDBC_JNI_STRING_HELPER_H

#include <jni.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Create a Java String from a native C string with encoding safety.
 *
 * - If the input is valid UTF-8, uses NewStringUTF() directly.
 * - If the input is NOT valid UTF-8 (e.g., CP949 on Windows Korean systems),
 *   converts via the system's default code page to UTF-16, then uses NewString().
 *
 * @param env  JNI environment pointer
 * @param str  Native C string (may be UTF-8 or CP949/EUC-KR)
 * @return     Java String, or nullptr on failure
 */
jstring JDBC_CreateSafeJString(JNIEnv* env, const char* str);

/**
 * @brief Check if a byte sequence is valid UTF-8.
 *
 * @param str  Null-terminated byte string to validate
 * @return     true if the entire string is valid UTF-8, false otherwise
 */
bool JDBC_IsValidUTF8(const char* str);

#ifdef __cplusplus
}
#endif

#endif // JDBC_JNI_STRING_HELPER_H
