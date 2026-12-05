#pragma once

/**
 * @file JDBCJNIAdapter.h
 * @brief JNI adapter for database connections and operations
 */

#ifndef JDBCJNIADAPTER_H
#define JDBCJNIADAPTER_H

#include <jni.h>
#include "common/JDBCDefines.h"
#include "common/JDBCEnums.h"
#include "common/JDBCStructs.h"

extern "C" {

/**
 * @brief JNI library initialization callback
 * @param jvm Java Virtual Machine instance
 * @param reserved Reserved parameter
 * @return JNI version on success, -1 on failure
 */
JNIEXPORT jint JNICALL JNI_OnLoad(JavaVM *jvm, void *reserved);

/**
 * @brief JNI library cleanup callback
 * @param jvm Java Virtual Machine instance
 * @param reserved Reserved parameter
 */
JNIEXPORT void JNICALL JNI_OnUnload(JavaVM *jvm, void *reserved);

/**
 * @brief Initialize database adapter for specific database type
 * @param env JNI environment
 * @param clazz Java class
 * @param databaseType Database type identifier
 * @return Success/failure result
 */
JNIEXPORT jint JNICALL Java_com_JDBCHelper_WVJNIAdapter_initializeAdapter(
    JNIEnv *env, jclass clazz, jint databaseType);

/**
 * @brief Create database connection
 * @param env JNI environment
 * @param clazz Java class
 * @param databaseType Database type identifier
 * @param connectionInfo Connection parameters
 * @return Connection handle or null on failure
 */
JNIEXPORT jobject JNICALL Java_com_JDBCHelper_WVJNIAdapter_createConnection(
    JNIEnv *env, jclass clazz, jint databaseType, jobject connectionInfo);

/**
 * @brief Test database connection
 * @param env JNI environment
 * @param clazz Java class
 * @param databaseType Database type identifier
 * @param connectionInfo Connection parameters
 * @return True if connection successful, false otherwise
 */
JNIEXPORT jboolean JNICALL Java_com_JDBCHelper_WVJNIAdapter_testConnection(
    JNIEnv *env, jclass clazz, jint databaseType, jobject connectionInfo);

/**
 * @brief Execute SQL query
 * @param env JNI environment
 * @param clazz Java class
 * @param connection Database connection
 * @param sql SQL query string
 * @return ResultSet object or null on failure
 */
JNIEXPORT jobject JNICALL Java_com_JDBCHelper_WVJNIAdapter_executeQuery(
    JNIEnv *env, jclass clazz, jobject connection, jstring sql);

/**
 * @brief Execute SQL update
 * @param env JNI environment
 * @param clazz Java class
 * @param connection Database connection
 * @param sql SQL update string
 * @return Number of affected rows
 */
JNIEXPORT jint JNICALL Java_com_JDBCHelper_WVJNIAdapter_executeUpdate(
    JNIEnv *env, jclass clazz, jobject connection, jstring sql);

/**
 * @brief Close database connection
 * @param env JNI environment
 * @param clazz Java class
 * @param connection Database connection to close
 */
JNIEXPORT void JNICALL Java_com_JDBCHelper_WVJNIAdapter_closeConnection(
    JNIEnv *env, jclass clazz, jobject connection);

/**
 * @brief Get database metadata
 * @param env JNI environment
 * @param clazz Java class
 * @param connection Database connection
 * @return DatabaseMetaData object
 */
JNIEXPORT jobject JNICALL Java_com_JDBCHelper_WVJNIAdapter_getMetadata(
    JNIEnv *env, jclass clazz, jobject connection);

/**
 * @brief Cleanup database adapter resources
 * @param env JNI environment
 * @param clazz Java class
 * @param databaseType Database type identifier
 */
JNIEXPORT void JNICALL Java_com_JDBCHelper_WVJNIAdapter_cleanupAdapter(
    JNIEnv *env, jclass clazz, jint databaseType);

} // extern "C"

#endif // JDBCJNIADAPTER_H