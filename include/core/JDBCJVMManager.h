#pragma once

/**
 * @file JDBCJVMManager.h
 * @brief Simple JVM manager header
 */

#ifndef JDBCJVMMANAGER_H
#define JDBCJVMMANAGER_H

#include "common/JDBCDefines.h"
#include <string>

class JDBCJVMManager {
public:
    static JDBCJVMManager& getInstance();

    // Legacy methods
    JDBCBool initializeJVM();
    void shutdownJVM();

    // Enhanced methods for portable JRE
    JDBCBool initialize(const std::string& jreDir = "");
    void shutdown();
    JDBCBool isJVMInitialized() const;
    JDBCBool isJVMHealthy() const;

    JDBCBool addJDBCDriverPath(const JDBCChar* jarPath);
    void clearJDBCDriverPaths();

    // JVM access methods
    void* getJVM() const { return m_jvm; }
    void* getJNIEnv() const; // Thread-safe implementation

    // JNI wrapper methods
    bool IsInitialized() const { return m_initialized; }
    void* FindClass(const char* className);
    void* GetMethodID(void* clazz, const char* name, const char* sig);
    void* GetStaticMethodID(void* clazz, const char* name, const char* sig);
    void* CallStaticMethod(void* clazz, void* methodID, ...);
    void* CallMethod(void* obj, void* methodID, ...);
    void* ConvertToJavaString(const char* str);
    std::string ConvertFromJavaString(void* jstr);

    // Additional JNI methods
    void* NewObject(void* clazz, void* methodID, ...);
    void* NewGlobalRef(void* obj);
    void DeleteGlobalRef(void* globalRef);
    void DeleteLocalRef(void* localRef);

    // More JNI wrapper methods
    void* CallStaticObjectMethod(void* clazz, void* methodID, ...);
    void* CallObjectMethod(void* obj, void* methodID, ...);
    void CallVoidMethod(void* obj, void* methodID, ...);
    bool ExceptionCheck();
    void ExceptionClear();
    void* ExceptionOccurred();
    void* NewStringUTF(const char* str);
    const char* GetStringUTFChars(void* jstr, bool* isCopy);
    void ReleaseStringUTFChars(void* jstr, const char* chars);

    // Get JNI environment (thread-safe: uses GetEnv/AttachCurrentThread)
    // Note: getEnv() was removed — always use getJNIEnv() for thread safety

private:
    JDBCJVMManager();
    ~JDBCJVMManager();
    JDBCJVMManager(const JDBCJVMManager&) = delete;
    JDBCJVMManager& operator=(const JDBCJVMManager&) = delete;

    JDBCBool initializeWithPortableJRE(const std::string& jreDir);
    JDBCBool createJavaVM(const std::string& jreDir);

    bool m_initialized;
    bool m_healthy;
    void* m_jvm;           // JavaVM*
    void* m_env;           // JNIEnv*
    void* m_jvmHandle;     // HMODULE for portable JRE
    std::string m_jreDir;
};

#endif // JDBCJVMMANAGER_H