#pragma once

/**
 * @file JDBCInternalState.h
 * @brief Internal shared state for JDBCHelper API modules
 *
 * This header exposes internal global state (adapters, memory trackers,
 * session state) so that API implementation can be split across multiple
 * translation units without breaking encapsulation to external consumers.
 *
 * WARNING: This header is INTERNAL to the library. Do NOT expose to consumers.
 */

#ifndef JDBC_INTERNAL_STATE_H
#define JDBC_INTERNAL_STATE_H

#include "../common/JDBCDefines.h"
#include "../common/JDBCStructs.h"
#include "../common/JDBCEnums.h"
#include "../common/JDBCLogger.h"
#include "../core/JDBCJVMManager.h"

#include <atomic>
#include <map>
#include <memory>
#include <mutex>
#include <string>
#include <vector>
#include <jni.h>

// Forward declarations
class JDBCSession;

// ============================================================================
// 1. Memory Tracking (JDBCHelper namespace)
// ============================================================================

namespace JDBCHelper {

    struct VariantMemoryBlock {
        void* ptr;
        JDBCSize size;
        bool isString;

        VariantMemoryBlock(void* p, JDBCSize s, bool str)
            : ptr(p), size(s), isString(str) {}
    };

    struct HandleMemoryTracker {
        std::vector<VariantMemoryBlock> allocatedMemory;
        std::mutex mutex;

        void track(void* ptr, JDBCSize size, bool isString) {
            std::lock_guard<std::mutex> lock(mutex);
            allocatedMemory.emplace_back(ptr, size, isString);
        }

        void freeAll() {
            std::lock_guard<std::mutex> lock(mutex);
            for (auto& block : allocatedMemory) {
                if (block.ptr) {
                    free(block.ptr);
                    block.ptr = nullptr;
                }
            }
            allocatedMemory.clear();
        }

        ~HandleMemoryTracker() {
            freeAll();
        }
    };

    // Session parameter storage
    struct SessionParameterStorage {
        static const int MAX_PARAMETERS = 256;
        JDBCVariant parameters[MAX_PARAMETERS];

        SessionParameterStorage() {
            for (int i = 0; i < MAX_PARAMETERS; ++i) {
                parameters[i].isNull = JDBC_TRUE;
                parameters[i].type = JDBC_DATA_TYPE_VARCHAR;
                parameters[i].value.string.stringValue = nullptr;
            }
        }

        ~SessionParameterStorage() {
            for (int i = 0; i < MAX_PARAMETERS; ++i) {
                if (!parameters[i].isNull) {
                    if ((parameters[i].type == JDBC_DATA_TYPE_VARCHAR ||
                         parameters[i].type == JDBC_DATA_TYPE_CHAR ||
                         parameters[i].type == JDBC_DATA_TYPE_LONGVARCHAR ||
                         parameters[i].type == JDBC_DATA_TYPE_NCHAR ||
                         parameters[i].type == JDBC_DATA_TYPE_NVARCHAR) &&
                        parameters[i].value.string.stringValue != nullptr) {
                        free(parameters[i].value.string.stringValue);
                        parameters[i].value.string.stringValue = nullptr;
                    }
                    else if ((parameters[i].type == JDBC_DATA_TYPE_BLOB ||
                              parameters[i].type == JDBC_DATA_TYPE_CLOB ||
                              parameters[i].type == JDBC_DATA_TYPE_NCLOB ||
                              parameters[i].type == JDBC_DATA_TYPE_BINARY ||
                              parameters[i].type == JDBC_DATA_TYPE_VARBINARY ||
                              parameters[i].type == JDBC_DATA_TYPE_LONGVARBINARY) &&
                             parameters[i].value.binary.binaryValue != nullptr) {
                        free(parameters[i].value.binary.binaryValue);
                        parameters[i].value.binary.binaryValue = nullptr;
                    }
                }
            }
        }
    };

    // Adapter handle info
    struct AdapterInfo {
        jobject adapterManager;
        JDBCDatabaseType databaseType;
        std::map<JDBCSessionHandle, jobject> sessions;
        std::map<JDBCResultSetHandle, jobject> resultSets;
        std::map<JDBCStatementHandle, jobject> statements;
        std::map<JDBCCallableHandle, jobject> callables;
        std::map<JDBCSessionHandle, std::unique_ptr<SessionParameterStorage>> sessionParameters;

        ~AdapterInfo() {
            try {
                // Check if JVM is still alive before attempting JNI cleanup
                JDBCJVMManager& jvm = JDBCJVMManager::getInstance();
                if (!jvm.getJVM()) {
                    // JVM already shut down — skip JNI cleanup to avoid crash
                    return;
                }

                JNIEnv* env = reinterpret_cast<JNIEnv*>(jvm.getJNIEnv());
                if (!env) {
                    JDBCLogger_Error("AdapterInfo cleanup: failed to get JNIEnv, resources may leak");
                    return;
                }

                if (adapterManager) {
                    env->DeleteGlobalRef(adapterManager);
                }
                for (auto& pair : sessions) {
                    if (pair.second) env->DeleteGlobalRef(pair.second);
                }
                for (auto& pair : resultSets) {
                    if (pair.second) env->DeleteGlobalRef(pair.second);
                }
                for (auto& pair : statements) {
                    if (pair.second) env->DeleteGlobalRef(pair.second);
                }
                for (auto& pair : callables) {
                    if (pair.second) env->DeleteGlobalRef(pair.second);
                }
            } catch (...) {
                JDBCLogger_Error("Exception during AdapterInfo cleanup");
            }
        }
    };

    // Adapter handle generator
    JDBCAdapterHandle createAdapterHandle();

} // namespace JDBCHelper

// ============================================================================
// 2. Extern Global State Declarations
// ============================================================================

// Memory tracking
extern std::map<JDBCCallableHandle, std::unique_ptr<JDBCHelper::HandleMemoryTracker>> g_callableMemory;
extern std::map<JDBCResultSetHandle, std::unique_ptr<JDBCHelper::HandleMemoryTracker>> g_resultSetMemory;
extern std::mutex g_memoryTrackerMutex;

// Adapter management
extern std::map<uint64_t, std::unique_ptr<JDBCHelper::AdapterInfo>> s_adapters;
extern std::mutex s_adapterMutex;

// ============================================================================
// 3. Global State (Session/Init)
// ============================================================================

struct GlobalState {
    std::mutex sessionMutex;
    std::map<JDBCSessionHandle, std::unique_ptr<JDBCSession>> activeSessions;
    std::map<JDBCSessionHandle, std::unique_ptr<JDBCHelper::SessionParameterStorage>> sessionParameters;
    std::vector<std::string> jdbcDriverPaths;
    std::atomic<uint64_t> nextSessionId{1};
    std::atomic<bool> jvmInitialized{false};
    std::atomic<bool> jvmHealthy{false};

    JDBCSessionHandle createSessionId() {
        return static_cast<JDBCSessionHandle>(nextSessionId.fetch_add(1));
    }
};

// Meyers' Singleton for safe initialization order
GlobalState& getGlobalState();

// Helper function to get session parameters
JDBCVariant* GetSessionParameters(JDBCSessionHandle sessionId);

#endif // JDBC_INTERNAL_STATE_H
