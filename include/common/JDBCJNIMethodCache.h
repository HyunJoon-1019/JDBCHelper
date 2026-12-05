#pragma once

/**
 * @file JDBCJNIMethodCache.h
 * @brief Global JNI class/method ID cache for JDBCHelper API layer
 *
 * Eliminates per-call FindClass + GetStaticMethodID overhead by caching
 * all references once at library initialization.
 *
 * All jclass entries are stored as JNI GlobalRef (GC-safe).
 * All jmethodID values are valid for the lifetime of the JVM (JNI spec).
 *
 * Usage:
 *   auto& mc = JDBCJNIMethodCache::getInstance();
 *   if (!mc.IsInitialized()) { handle error; }
 *   env->CallStaticBooleanMethod(mc.connectorClass, mc.resultSetNext, ...);
 */

#ifndef JDBC_JNI_METHOD_CACHE_H
#define JDBC_JNI_METHOD_CACHE_H

#include <jni.h>
#include <atomic>

class JDBCJNIMethodCache {
public:
    static JDBCJNIMethodCache& getInstance();

    /**
     * @brief Initialize all cached class/method references.
     * Must be called once after JVM is fully initialized.
     * @return true on success, false if any critical reference could not be resolved.
     */
    bool Initialize(JNIEnv* env);

    /**
     * @brief Release all GlobalRef and reset state.
     * Must be called before JVM shutdown.
     */
    void Invalidate(JNIEnv* env);

    bool IsInitialized() const { return m_initialized.load(std::memory_order_acquire); }

    // ====================================================================
    // Cached Classes (GlobalRef)
    // ====================================================================

    jclass connectorClass;       // com/JDBCHelper/JDBCHelper
    jclass connectionInfoClass;  // com/JDBCHelper/connection/JDBCConnectionInfo
    jclass databaseTypeClass;    // com/JDBCHelper/connection/JDBCDatabaseType
    jclass timestampClass;       // java/sql/Timestamp
    jclass localDateTimeClass;   // java/time/LocalDateTime
    jclass sqlExceptionClass;    // java/sql/SQLException
    jclass throwableClass;       // java/lang/Throwable
    jclass classClass;           // java/lang/Class
    jclass stringClass;          // java/lang/String
    jclass booleanClass;         // java/lang/Boolean
    jclass integerClass;         // java/lang/Integer
    jclass longClass;            // java/lang/Long
    jclass floatClass;           // java/lang/Float
    jclass doubleClass;          // java/lang/Double

    // ====================================================================
    // Static Methods: com/JDBCHelper/JDBCHelper
    // ====================================================================

    // --- Session / Connection ---
    jmethodID createConnectionFromNative;
    jmethodID registerSessionConnection;
    jmethodID unregisterSessionConnection;
    jmethodID registerMongoSession;
    jmethodID testMongoConnection;
    jmethodID isSessionAlive;
    jmethodID getDatabaseMetadata_map;       // (J)Ljava/util/Map;
    jmethodID getDatabaseMetadata_handle;    // (JILjava/lang/String;)J
    jmethodID getDatabaseProperty;
    jmethodID setDatabaseProperty;
    jmethodID getSessionResourceStatus;
    jmethodID hasUnclosedResources;
    jmethodID getOpenResultSetCount;
    jmethodID getOpenResultSetHandles;
    jmethodID getOpenStatementCount;
    jmethodID getOpenStatementHandles;

    // --- Transaction ---
    jmethodID beginTransaction;
    jmethodID commit;
    jmethodID rollback;
    jmethodID setAutoCommit;
    jmethodID getAutoCommit;

    // --- Savepoint ---
    jmethodID setSavepoint;
    jmethodID setSavepointNamed;
    jmethodID rollbackToSavepoint;
    jmethodID releaseSavepoint;

    // --- Generated Keys ---
    jmethodID executeUpdateWithKeys;
    jmethodID getGeneratedKeys;

    // --- Warning Chain ---
    jmethodID getSessionWarnings;
    jmethodID getStatementWarnings;
    jmethodID getResultSetWarnings;
    jmethodID clearSessionWarnings;
    jmethodID clearStatementWarnings;

    // --- LOB Streaming ---
    jmethodID openBlobStream;
    jmethodID readBlobChunk;
    jmethodID closeBlobStream;
    jmethodID openClobStream;
    jmethodID readClobChunk;
    jmethodID closeClobStream;

    // --- Statement ---
    jmethodID executeQuery;
    jmethodID executeUpdate;
    jmethodID execute;
    jmethodID executeDD;
    jmethodID executePLSQL;
    jmethodID executeTSQL;
    jmethodID getStatementResultSet;
    jmethodID getStatementLastError;
    jmethodID getCurrentUpdateCount;
    jmethodID hasCurrentResultSet;
    jmethodID getMoreResults;
    jmethodID getMoreResultsWithClose;
    jmethodID setFetchSizeStatement;
    jmethodID getFetchSizeStatement;
    jmethodID setQueryTimeoutStatement;
    jmethodID getQueryTimeoutStatement;

    // --- Statement Batch ---
    jmethodID addBatch;
    jmethodID clearBatch;
    jmethodID executeBatch;

    // --- PreparedStatement ---
    jmethodID createPreparedStatement;
    jmethodID executePreparedQuery;
    jmethodID executePreparedUpdate;
    jmethodID cancelPreparedExecution;
    jmethodID cancelSessionExecution;   // (J)I  일반 Statement 세션 단위 취소
    jmethodID closePreparedStatement;
    jmethodID getPreparedResultSet;
    jmethodID getPreparedStatementLastError;
    jmethodID getPreparedUpdateCount;
    jmethodID hasCurrentPreparedResultSet;
    jmethodID setFetchSizePrepared;
    jmethodID getFetchSizePrepared;
    jmethodID setQueryTimeoutPrepared;
    jmethodID getQueryTimeoutPrepared;

    // --- PreparedStatement Batch ---
    jmethodID addBatchPrepared;
    jmethodID clearBatchPrepared;
    jmethodID executeBatchPrepared;

    // --- PreparedStatement Parameters ---
    jmethodID setParameter;
    jmethodID setParameterNumericSafe;
    jmethodID clearParametersPrepared;
    jmethodID setPreparedParameterDateFromString;
    jmethodID setPreparedParameterTimeFromString;
    jmethodID setPreparedParameterTimestampFromString;
    jmethodID setPreparedParameterNumericFromString;
    jmethodID setPreparedParameterBigNumericFromString;
    jmethodID setPreparedParameterDatetimeFromString;
    jmethodID setPreparedParameterStringWithBQType;

    // --- CallableStatement ---
    jmethodID createCallableStatement;
    jmethodID executeCallable;
    jmethodID cancelCallableExecution;
    jmethodID closeCallableStatement;
    jmethodID getCallableResultSet;
    jmethodID getCallableStatementLastError;
    jmethodID getCallableUpdateCount;
    jmethodID hasCurrentCallableResultSet;
    jmethodID getMoreCallableResults;
    jmethodID getMoreCallableResultsWithClose;
    jmethodID setFetchSizeCallable;
    jmethodID getFetchSizeCallable;
    jmethodID setQueryTimeoutCallable;
    jmethodID getQueryTimeoutCallable;

    // --- CallableStatement Batch ---
    jmethodID addBatchCallable;
    jmethodID clearBatchCallable;
    jmethodID executeBatchCallable;

    // --- CallableStatement Parameters ---
    jmethodID setCallableParameter;
    jmethodID registerOutParameter;
    jmethodID getOutParameter;
    jmethodID clearCallableParameters;
    jmethodID clearParametersCallable;
    jmethodID setCallableParameterDate;
    jmethodID setCallableParameterDateFromString;
    jmethodID setCallableParameterTime;
    jmethodID setCallableParameterTimeFromString;
    jmethodID setCallableParameterTimestamp;
    jmethodID setCallableParameterTimestampFromString;

    // --- ResultSet Navigation ---
    jmethodID resultSetNext;
    jmethodID resultSetFirst;
    jmethodID resultSetLast;
    jmethodID resultSetPrevious;
    jmethodID resultSetBeforeFirst;
    jmethodID resultSetAfterLast;
    jmethodID resultSetAbsolute;
    jmethodID resultSetRelative;
    jmethodID resultSetGetRow;
    jmethodID resultSetIsBeforeFirst;
    jmethodID resultSetIsAfterLast;
    jmethodID resultSetIsEmpty;
    jmethodID resultSetIsFirst;
    jmethodID resultSetIsLast;
    jmethodID closeResultSet;

    // --- ResultSet Data Access ---
    jmethodID getColumnCount;
    jmethodID getColumnName;
    jmethodID getColumnType;
    jmethodID getColumnDetailInfo;
    jmethodID getStringValue;
    jmethodID getStringValueByName;
    jmethodID getStringAuto;
    jmethodID getStringAutoByName;
    jmethodID getStringLength;
    jmethodID getStringLengthByName;
    jmethodID getIntValue;
    jmethodID getIntValueByName;
    jmethodID getLongValue;
    jmethodID getLongValueByName;
    jmethodID getFloatValue;
    jmethodID getFloatValueByName;
    jmethodID getDoubleValue;
    jmethodID getDoubleValueByName;
    jmethodID getBooleanValue;
    jmethodID getBooleanValueByName;
    jmethodID getTimestampValue;
    jmethodID getTimestampValueByName;
    jmethodID getBlobValue;
    jmethodID getBlobValueByName;
    jmethodID getBlobSize;
    jmethodID isNull;
    jmethodID isNullValueByName;
    jmethodID fetchCurrentRowStrings;  // Row-level batch fetch for performance

    // --- Date/Time Parsing ---
    jmethodID parseDateToComponents;
    jmethodID parseTimeToComponents;
    jmethodID parseTimestampToComponents;

    // --- Driver Discovery ---
    jmethodID findDriverClasses;     // (Ljava/lang/String;)[Ljava/lang/String;

    // --- MongoDB ---
    jmethodID createMongoSessionMonitor;

    // --- Elasticsearch ---
    jmethodID registerEsSession;
    jmethodID testEsConnection;
    jmethodID closeEsConnection;
    jmethodID esExecuteRequest;
    jmethodID esSetDefaultIndex;
    jmethodID setEsQuerySize;
    jmethodID setEsQueryFrom;
    jmethodID setEsQuerySort;
    jmethodID clearEsQueryOptions;
    jmethodID validateEsJson;
    jmethodID validateEsJsonEx;

    // --- OpenSearch ---
    jmethodID registerOsSession;
    jmethodID testOsConnection;
    jmethodID closeOsConnection;
    jmethodID osExecuteRequest;
    jmethodID osSetDefaultIndex;
    jmethodID setOsQuerySize;
    jmethodID setOsQueryFrom;
    jmethodID setOsQuerySort;
    jmethodID clearOsQueryOptions;
    jmethodID validateOsJson;
    jmethodID validateOsJsonEx;

    // --- MongoDB (Query Options / Commands / Validation) ---
    jmethodID setMongoQueryLimit;
    jmethodID setMongoQuerySkip;
    jmethodID setMongoQuerySort;
    jmethodID clearMongoQueryOptions;
    jmethodID mongoUseDatabase;
    jmethodID runMongoCommand;
    jmethodID validateMongoDocument;
    jmethodID validateMongoDocumentEx;
    jmethodID validateMongoDocumentAllErrors;
    jmethodID validateMongoDocumentStrict;
    jmethodID validateMongoDocumentStrictEx;

    // ====================================================================
    // Static Methods: com/JDBCHelper/connection/JDBCDatabaseType
    // ====================================================================
    jmethodID databaseType_fromTypeCode;

    // ====================================================================
    // Instance Methods: java/sql/Timestamp
    // ====================================================================
    jmethodID ts_getNanos;
    jmethodID ts_toLocalDateTime;

    // ====================================================================
    // Instance Methods: java/time/LocalDateTime
    // ====================================================================
    jmethodID ldt_getYear;
    jmethodID ldt_getMonthValue;
    jmethodID ldt_getDayOfMonth;
    jmethodID ldt_getHour;
    jmethodID ldt_getMinute;
    jmethodID ldt_getSecond;

    // ====================================================================
    // Instance Methods: java/sql/SQLException
    // ====================================================================
    jmethodID sqlEx_getMessage;
    jmethodID sqlEx_getSQLState;
    jmethodID sqlEx_getErrorCode;

    // ====================================================================
    // Instance Methods: java/lang/Throwable
    // ====================================================================
    jmethodID throwable_getMessage;
    jmethodID throwable_getCause;

    // ====================================================================
    // Instance Methods: java/lang/Class
    // ====================================================================
    jmethodID class_getName;

    // ====================================================================
    // Instance Methods: Boxing classes (constructors + xxxValue)
    // ====================================================================
    jmethodID boolean_init;       // (Z)V
    jmethodID boolean_booleanValue;
    jmethodID integer_init;       // (I)V
    jmethodID integer_intValue;
    jmethodID long_init;          // (J)V
    jmethodID long_longValue;
    jmethodID float_init;         // (F)V
    jmethodID float_floatValue;
    jmethodID double_init;        // (D)V
    jmethodID double_doubleValue;

    // ====================================================================
    // Instance Methods: com/JDBCHelper/connection/JDBCConnectionInfo
    // ====================================================================
    jmethodID connInfo_init;       // ()V
    jmethodID connInfo_setHost;
    jmethodID connInfo_setPort;
    jmethodID connInfo_setDatabase;
    jmethodID connInfo_setUsername;
    jmethodID connInfo_setPassword;
    jmethodID connInfo_setDatabaseType;
    jmethodID connInfo_setDriverClass;
    jmethodID connInfo_setDriverJarPath;
    jmethodID connInfo_setJdbcUrl;
    jmethodID connInfo_setConnectionTimeout;
    jmethodID connInfo_setAppName;
    jmethodID connInfo_addAdditionalProperty;

private:
    JDBCJNIMethodCache();
    ~JDBCJNIMethodCache();
    JDBCJNIMethodCache(const JDBCJNIMethodCache&) = delete;
    JDBCJNIMethodCache& operator=(const JDBCJNIMethodCache&) = delete;

    std::atomic<bool> m_initialized{false};

    /** Cache a class as GlobalRef. Returns nullptr on failure. */
    jclass CacheClass(JNIEnv* env, const char* className);

    /** Release a GlobalRef and set to nullptr. */
    void ReleaseClass(JNIEnv* env, jclass& cls);
};

#endif // JDBC_JNI_METHOD_CACHE_H
