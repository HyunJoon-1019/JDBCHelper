#pragma once

/**
 * @file JDBCThread.h
 * @brief Thread utilities
 */

#ifndef JDBCTHREAD_H
#define JDBCTHREAD_H

#include "JDBCDefines.h"
#include <stdlib.h>

#ifdef __cplusplus
extern "C" {
#endif

// Thread types
typedef void* JDBCMutex;
typedef void* JDBCThread;

// Thread functions
JDBCInt64 JDBCThread_GetCurrentThreadId();
void JDBCThread_Sleep(JDBCInt32 milliseconds);

// Mutex functions
JDBCMutex* JDBCMutex_Create();
void JDBCMutex_Destroy(JDBCMutex* mutex);
JDBCBool JDBCMutex_Lock(JDBCMutex* mutex);
JDBCBool JDBCMutex_Unlock(JDBCMutex* mutex);

#ifdef __cplusplus
}
#endif

#endif // JDBCTHREAD_H