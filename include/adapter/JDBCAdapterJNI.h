// Simplified JNI header
#pragma once

#include <jni.h>
#include <map>

// Forward declarations
bool initializeJNICache(JNIEnv* env);

// Global cached references
extern jclass g_connectorClass;
extern jmethodID g_createAdapterManagerMethod;
extern jmethodID g_configureStatementForPaginationMethod;
extern jmethodID g_configureResultSetForPaginationMethod;
extern jmethodID g_createPaginationCursorMethod;
extern jmethodID g_createStreamingHandlerMethod;
extern jmethodID g_getFetchSizeRecommendationsMethod;
extern jmethodID g_checkOffsetSupportMethod;
extern jmethodID g_fetchNextPageMethod;

// Global adapter storage
extern std::map<long, jobject> g_adapterManagers;
extern std::map<long, jobject> g_paginationCursors;
extern std::map<long, jobject> g_streamingHandlers;
extern long g_nextAdapterId;
