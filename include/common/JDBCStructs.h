#pragma once

#ifndef JDBCSTRUCTS_H
#define JDBCSTRUCTS_H

#include "JDBCDefines.h"
#include "JDBCEnums.h"

#ifdef __cplusplus
extern "C" {
#endif

// ============================================================================
// Forward Declarations
// ============================================================================
typedef JDBCInt64 JDBCSessionHandle;
typedef JDBCInt64 JDBCConnectionHandle;
typedef JDBCInt64 JDBCStatementHandle;
typedef JDBCInt64 JDBCResultSetHandle;
typedef JDBCInt64 JDBCCallableHandle;
typedef JDBCInt64 JDBCPaginationCursorHandle;
typedef JDBCInt64 JDBCStreamingHandlerHandle;
typedef JDBCInt64 JDBCAdapterHandle;
typedef JDBCInt64 JDBCSavepointHandle;
typedef JDBCInt64 JDBCLobHandle;

// ============================================================================
// Warning Information Structure
// ============================================================================
typedef struct {
    JDBCChar  message[JDBC_MAX_ERROR_MESSAGE_LENGTH];
    JDBCChar  sqlState[JDBC_MAX_SQL_STATE_LENGTH];
    JDBCInt32 vendorCode;
} JDBCWarningInfo;

// ============================================================================
// Connection Information Structure
// ============================================================================
typedef struct {
    JDBCDatabaseType  databaseType;
    JDBCChar          host[JDBC_MAX_STRING_LENGTH];
    JDBCInt32         port;
    JDBCChar          database[JDBC_MAX_STRING_LENGTH];
    JDBCChar          username[JDBC_MAX_STRING_LENGTH];
    JDBCChar          password[JDBC_MAX_STRING_LENGTH];
    JDBCChar          jdbcUrl[JDBC_MAX_URL_LENGTH];
    JDBCChar          driverClass[JDBC_MAX_STRING_LENGTH];
    JDBCChar          driverJarPath[JDBC_MAX_PATH_LENGTH];
    
    // Connection settings
    JDBCInt32         connectionTimeout;
    JDBCInt32         queryTimeout;
    JDBCBool          autoCommit;
    
    // Oracle specific
    JDBCChar          serviceName[JDBC_MAX_STRING_LENGTH];
    JDBCChar          sid[JDBC_MAX_STRING_LENGTH];
    JDBCBool          useServiceName;
    
    // Connection pooling
    JDBCInt32         maxPoolSize;
    JDBCInt32         minPoolSize;
    
    // Application name (for MongoDB appName)
    JDBCChar          appName[JDBC_MAX_STRING_LENGTH];

    // Additional properties
    JDBCChar          additionalProperties[JDBC_MAX_ADDITIONAL_PROPERTIES][JDBC_MAX_STRING_LENGTH];
    JDBCInt32         additionalPropertyCount;
} JDBCConnectionInfo;

// ============================================================================
// Session Information Structure
// ============================================================================
typedef struct {
    JDBCSessionHandle sessionHandle;
    JDBCChar          sessionId[JDBC_MAX_SESSION_ID_LENGTH];
    JDBCInt64         createdTime;
    JDBCInt32         connectionCount;
    JDBCBool          isActive;
} JDBCSessionInfo;

// ============================================================================
// Column Information Structure
// ============================================================================
typedef struct {
    JDBCChar          columnName[JDBC_MAX_COLUMN_NAME_LENGTH];
    JDBCInt32         columnNameLength;   // Length of column name string
    JDBCInt32         columnIndex;
    JDBCDataType      dataType;
    JDBCChar          typeName[JDBC_MAX_TYPE_NAME_LENGTH];
    JDBCInt32         columnSize;         // Column size (string length for VARCHAR, display size for others)
    JDBCInt32         decimalDigits;      // Scale (decimal digits) - kept for backward compatibility
    JDBCInt32         precision;          // Column precision (total number of significant digits for numeric types)
    JDBCInt32         scale;              // Column scale (number of digits after decimal point for numeric types)
    JDBCColumnNullable nullable;
    JDBCBool          isAutoIncrement;
    JDBCChar          catalogName[JDBC_MAX_STRING_LENGTH];
    JDBCChar          schemaName[JDBC_MAX_STRING_LENGTH];
    JDBCChar          tableName[JDBC_MAX_STRING_LENGTH];
    JDBCBool          isWritable;         // ResultSetMetaData.isWritable() - true if column is writable
} JDBCColumnInfo;

// ============================================================================
// Error Information Structure
// ============================================================================
typedef struct {
    JDBCResult        errorCode;
    JDBCChar          errorMessage[JDBC_MAX_ERROR_MESSAGE_LENGTH];
    JDBCChar          sqlState[JDBC_MAX_SQL_STATE_LENGTH];
    JDBCInt32         nativeErrorCode;
    JDBCChar          category[JDBC_MAX_CATEGORY_LENGTH];
    JDBCInt64         timestamp;
    JDBCChar          connectionId[JDBC_MAX_CONNECTION_ID_LENGTH];
	JDBCInt32			errorPos;
} JDBCErrorInfo;

// ============================================================================
// Database Metadata Structure
// ============================================================================
typedef struct {
    JDBCChar          databaseProductName[JDBC_MAX_STRING_LENGTH];
    JDBCChar          databaseProductVersion[JDBC_MAX_STRING_LENGTH];
    JDBCChar          databaseNumericVersion[JDBC_MAX_STRING_LENGTH];
    JDBCChar          driverName[JDBC_MAX_STRING_LENGTH];
    JDBCChar          driverVersion[JDBC_MAX_STRING_LENGTH];
    JDBCChar          url[JDBC_MAX_URL_LENGTH];
    JDBCChar          userName[JDBC_MAX_STRING_LENGTH];
    JDBCBool          isReadOnly;
    JDBCBool          supportsTransactions;
    JDBCBool          supportsStoredProcedures;
    JDBCBool          supportsBatchUpdates;
    JDBCInt32         maxConnections;
    JDBCInt32         maxStatements;
    JDBCInt32         maxTablesInSelect;
    JDBCInt32         maxColumnsInTable;
} JDBCDatabaseMetadata;

// ============================================================================
// Variant Structure for Parameter Binding
// ============================================================================
typedef struct {
    JDBCDataType      type;
    JDBCBool          isNull;
    union {
        JDBCBool      boolValue;
        JDBCInt8      tinyIntValue;
        JDBCInt16     smallIntValue;
        JDBCInt32     intValue;
        JDBCInt64     bigIntValue;
        JDBCFloat     floatValue;
        JDBCDouble    doubleValue;
        struct {
            JDBCChar* stringValue;
            JDBCSize  stringLength;
        } string;
        struct {
            JDBCByte* binaryValue;
            JDBCSize  binaryLength;
        } binary;
        struct {
            JDBCInt32 year;
            JDBCInt32 month;
            JDBCInt32 day;
        } date;
        struct {
            JDBCInt32 hour;
            JDBCInt32 minute;
            JDBCInt32 second;
            JDBCInt32 nanosecond;
        } time;
        struct {
            JDBCInt32 year;
            JDBCInt32 month;
            JDBCInt32 day;
            JDBCInt32 hour;
            JDBCInt32 minute;
            JDBCInt32 second;
            JDBCInt32 nanosecond;
        } timestamp;
    } value;
} JDBCVariant;

// ============================================================================
// Statement Information Structure
// ============================================================================
typedef struct {
    JDBCStatementHandle   statementHandle;
    JDBCStatementType     statementType;
    JDBCChar              sql[JDBC_MAX_SQL_LENGTH];
    JDBCInt32             parameterCount;
    JDBCBool              isExecuted;
    JDBCInt64             lastExecuteTime;
    JDBCInt32             fetchSize;
    JDBCInt32             queryTimeout;
} JDBCStatementInfo;

// ============================================================================
// Result Set Information Structure
// ============================================================================
typedef struct {
    JDBCResultSetHandle   resultSetHandle;
    JDBCInt32             columnCount;
    JDBCInt32             currentRow;
    JDBCBool              isBeforeFirst;
    JDBCBool              isAfterLast;
    JDBCBool              isClosed;
    JDBCResultSetType     resultSetType;
    JDBCResultSetConcurrency concurrency;
} JDBCResultSetInfo;

// ============================================================================
// Connection Pool Status Structure
// ============================================================================
typedef struct {
    JDBCInt32             totalConnections;
    JDBCInt32             activeConnections;
    JDBCInt32             idleConnections;
    JDBCInt32             maxPoolSize;
    JDBCInt32             minPoolSize;
    JDBCBool              isClosed;
    JDBCDouble            utilizationRate;
} JDBCConnectionPoolStatus;

// ============================================================================
// Column Value Structure
// ============================================================================
typedef struct {
    JDBCDataType          dataType;
    JDBCBool              isNull;
    union {
        JDBCInt64         intValue;
        JDBCDouble        doubleValue;
        JDBCBool          boolValue;
        struct {
            JDBCChar*     data;
            JDBCInt32     length;
        } stringValue;
        struct {
            void*       data;
            JDBCInt32     length;
        } binaryValue;
    } data;
} JDBCColumnValue;

// ============================================================================
// Statistics Structure
// ============================================================================
typedef struct {
    JDBCInt64             totalConnectionsCreated;
    JDBCInt64             totalStatementsExecuted;
    JDBCInt64             totalQueriesExecuted;
    JDBCInt64             totalUpdatesExecuted;
    JDBCInt64             totalRowsSelected;
    JDBCInt64             totalRowsUpdated;
    JDBCInt64             totalErrors;
    JDBCDouble            averageConnectionTime;
    JDBCDouble            averageQueryTime;
    JDBCInt64             lastResetTime;
} JDBCStatistics;

// ============================================================================
// Query Options Structure
// ============================================================================
typedef struct {
    JDBCInt32             maxRows;
    JDBCInt32             fetchSize;
    JDBCInt32             timeoutSeconds;
    JDBCBool              enableStreaming;
    JDBCBool              enablePagination;
    JDBCInt32             pageSize;
} JDBCQueryOptions;

#ifdef __cplusplus
}

#include <string>
#include <map>
#include <vector>

// Add C++ member functions to JDBCConnectionInfo
inline std::string JDBCConnectionInfo_GetHost(const JDBCConnectionInfo* info) {
#ifdef JDBC_WINDOWS
    return std::string((char*)info->host);
#else
    return std::string(info->host);
#endif
}

inline void JDBCConnectionInfo_SetHost(JDBCConnectionInfo* info, const std::string& host) {
#ifdef JDBC_WINDOWS
    JDBC_STRCPY_S((char*)info->host, sizeof(info->host), host.c_str());
#else
    strncpy(info->host, host.c_str(), sizeof(info->host) - 1);
    info->host[sizeof(info->host) - 1] = '\0';
#endif
}

inline std::string JDBCConnectionInfo_GetDatabase(const JDBCConnectionInfo* info) {
#ifdef JDBC_WINDOWS
    return std::string((char*)info->database);
#else
    return std::string(info->database);
#endif
}

inline void JDBCConnectionInfo_SetDatabase(JDBCConnectionInfo* info, const std::string& database) {
#ifdef JDBC_WINDOWS
    JDBC_STRCPY_S((char*)info->database, sizeof(info->database), database.c_str());
#else
    strncpy(info->database, database.c_str(), sizeof(info->database) - 1);
    info->database[sizeof(info->database) - 1] = '\0';
#endif
}

inline std::string JDBCConnectionInfo_GetUsername(const JDBCConnectionInfo* info) {
#ifdef JDBC_WINDOWS
    return std::string((char*)info->username);
#else
    return std::string(info->username);
#endif
}

inline void JDBCConnectionInfo_SetUsername(JDBCConnectionInfo* info, const std::string& username) {
#ifdef JDBC_WINDOWS
    JDBC_STRCPY_S((char*)info->username, sizeof(info->username), username.c_str());
#else
    strncpy(info->username, username.c_str(), sizeof(info->username) - 1);
    info->username[sizeof(info->username) - 1] = '\0';
#endif
}

inline std::string JDBCConnectionInfo_GetPassword(const JDBCConnectionInfo* info) {
#ifdef JDBC_WINDOWS
    return std::string((char*)info->password);
#else
    return std::string(info->password);
#endif
}

inline void JDBCConnectionInfo_SetPassword(JDBCConnectionInfo* info, const std::string& password) {
#ifdef JDBC_WINDOWS
    JDBC_STRCPY_S((char*)info->password, sizeof(info->password), password.c_str());
#else
    strncpy(info->password, password.c_str(), sizeof(info->password) - 1);
    info->password[sizeof(info->password) - 1] = '\0';
#endif
}

inline int JDBCConnectionInfo_GetPort(const JDBCConnectionInfo* info) {
    return info->port;
}

inline void JDBCConnectionInfo_SetPort(JDBCConnectionInfo* info, int port) {
    info->port = port;
}

inline JDBCDatabaseType JDBCConnectionInfo_GetDatabaseType(const JDBCConnectionInfo* info) {
    return info->databaseType;
}

inline void JDBCConnectionInfo_SetDatabaseType(JDBCConnectionInfo* info, JDBCDatabaseType dbType) {
    info->databaseType = dbType;
}

// Add helper function for JDBCColumnValue
inline void JDBCColumnValue_SetString(JDBCColumnValue* value, JDBCDataType type, const char* str) {
    value->dataType = type;
    value->isNull = JDBC_FALSE;
    if (str && strlen(str) > 0) {
        size_t len = strlen(str);
#ifdef JDBC_WINDOWS
        value->data.stringValue.data = (JDBCChar*)malloc((len + 1) * sizeof(JDBCChar));
        if (value->data.stringValue.data) {
            JDBC_STRCPY_S((char*)value->data.stringValue.data, len + 1, str);
            value->data.stringValue.length = (JDBCInt32)len;
        }
#else
        value->data.stringValue.data = (JDBCChar*)malloc(len + 1);
        if (value->data.stringValue.data) {
            strcpy(value->data.stringValue.data, str);
            value->data.stringValue.length = (JDBCInt32)len;
        }
#endif
    }
}

// Add C++ helper functions for JDBCColumnValue
inline void JDBCColumnValue_SetType(JDBCColumnValue* value, JDBCColumnType type) {
    // Map JDBCColumnType to JDBCDataType for compatibility
    value->dataType = static_cast<JDBCDataType>(type);
}

inline JDBCColumnType JDBCColumnValue_GetType(const JDBCColumnValue* value) {
    return static_cast<JDBCColumnType>(value->dataType);
}

// ============================================================================
// JDBCConnectionInfo C++ Methods - Additional Set
// ============================================================================

// Service Name and SID (Oracle specific)
inline std::string JDBCConnectionInfo_GetServiceName(const JDBCConnectionInfo* info) {
#ifdef JDBC_WINDOWS
    return std::string((char*)info->serviceName);
#else
    return std::string(info->serviceName);
#endif
}

inline void JDBCConnectionInfo_SetServiceName(JDBCConnectionInfo* info, const std::string& serviceName) {
#ifdef JDBC_WINDOWS
    JDBC_STRCPY_S((char*)info->serviceName, sizeof(info->serviceName), serviceName.c_str());
#else
    strncpy(info->serviceName, serviceName.c_str(), sizeof(info->serviceName) - 1);
    info->serviceName[sizeof(info->serviceName) - 1] = '\0';
#endif
}

inline std::string JDBCConnectionInfo_GetSid(const JDBCConnectionInfo* info) {
#ifdef JDBC_WINDOWS
    return std::string((char*)info->sid);
#else
    return std::string(info->sid);
#endif
}

inline void JDBCConnectionInfo_SetSid(JDBCConnectionInfo* info, const std::string& sid) {
#ifdef JDBC_WINDOWS
    JDBC_STRCPY_S((char*)info->sid, sizeof(info->sid), sid.c_str());
#else
    strncpy(info->sid, sid.c_str(), sizeof(info->sid) - 1);
    info->sid[sizeof(info->sid) - 1] = '\0';
#endif
}

inline bool JDBCConnectionInfo_IsUseServiceName(const JDBCConnectionInfo* info) {
    return info->useServiceName == JDBC_TRUE;
}

inline void JDBCConnectionInfo_SetUseServiceName(JDBCConnectionInfo* info, bool useServiceName) {
    info->useServiceName = useServiceName ? JDBC_TRUE : JDBC_FALSE;
}

// Connection Timeouts
inline JDBCInt32 JDBCConnectionInfo_GetConnectionTimeout(const JDBCConnectionInfo* info) {
    return info->connectionTimeout;
}

inline void JDBCConnectionInfo_SetConnectionTimeout(JDBCConnectionInfo* info, JDBCInt32 timeout) {
    info->connectionTimeout = timeout;
}

inline JDBCInt32 JDBCConnectionInfo_GetQueryTimeout(const JDBCConnectionInfo* info) {
    return info->queryTimeout;
}

inline void JDBCConnectionInfo_SetQueryTimeout(JDBCConnectionInfo* info, JDBCInt32 timeout) {
    info->queryTimeout = timeout;
}

// Auto Commit
inline bool JDBCConnectionInfo_GetAutoCommit(const JDBCConnectionInfo* info) {
    return info->autoCommit == JDBC_TRUE;
}

inline void JDBCConnectionInfo_SetAutoCommit(JDBCConnectionInfo* info, bool autoCommit) {
    info->autoCommit = autoCommit ? JDBC_TRUE : JDBC_FALSE;
}

// Additional Properties Management
inline void JDBCConnectionInfo_AddProperty(JDBCConnectionInfo* info, const std::string& key, const std::string& value) {
    if (info->additionalPropertyCount < JDBC_MAX_ADDITIONAL_PROPERTIES) {
        std::string property = key + "=" + value;
#ifdef JDBC_WINDOWS
        JDBC_STRCPY_S((char*)info->additionalProperties[info->additionalPropertyCount],
                 sizeof(info->additionalProperties[info->additionalPropertyCount]),
                 property.c_str());
#else
        strncpy(info->additionalProperties[info->additionalPropertyCount],
                property.c_str(),
                sizeof(info->additionalProperties[info->additionalPropertyCount]) - 1);
        info->additionalProperties[info->additionalPropertyCount][sizeof(info->additionalProperties[info->additionalPropertyCount]) - 1] = '\0';
#endif
        info->additionalPropertyCount++;
    }
}

inline std::map<std::string, std::string> JDBCConnectionInfo_GetAdditionalProperties(const JDBCConnectionInfo* info) {
    std::map<std::string, std::string> properties;
    for (JDBCInt32 i = 0; i < info->additionalPropertyCount && i < JDBC_MAX_ADDITIONAL_PROPERTIES; i++) {
        std::string property = std::string((char*)info->additionalProperties[i]);
        size_t pos = property.find('=');
        if (pos != std::string::npos) {
            std::string key = property.substr(0, pos);
            std::string value = property.substr(pos + 1);
            properties[key] = value;
        }
    }
    return properties;
}

// Auth Method (Oracle specific)
inline std::string JDBCConnectionInfo_GetAuthMethod(const JDBCConnectionInfo* info) {
    // Auth method is stored in additional properties
    std::map<std::string, std::string> props = JDBCConnectionInfo_GetAdditionalProperties(info);
    std::map<std::string, std::string>::const_iterator it = props.find("authMethod");
    if (it != props.end()) {
        return it->second;
    }
    return "";
}

// C++ style wrapper class (optional use)
class JDBCConnectionInfoWrapper {
private:
    JDBCConnectionInfo* m_info;

public:
    JDBCConnectionInfoWrapper(JDBCConnectionInfo* info) : m_info(info) {}

    // Database Type
    void setDatabaseType(JDBCDatabaseType type) { JDBCConnectionInfo_SetDatabaseType(m_info, type); }
    JDBCDatabaseType getDatabaseType() const { return JDBCConnectionInfo_GetDatabaseType(m_info); }

    // Host
    void setHost(const std::string& host) { JDBCConnectionInfo_SetHost(m_info, host); }
    std::string getHost() const { return JDBCConnectionInfo_GetHost(m_info); }

    // Port
    void setPort(int port) { JDBCConnectionInfo_SetPort(m_info, port); }
    int getPort() const { return JDBCConnectionInfo_GetPort(m_info); }

    // Database
    void setDatabase(const std::string& database) { JDBCConnectionInfo_SetDatabase(m_info, database); }
    std::string getDatabase() const { return JDBCConnectionInfo_GetDatabase(m_info); }

    // Username
    void setUsername(const std::string& username) { JDBCConnectionInfo_SetUsername(m_info, username); }
    std::string getUsername() const { return JDBCConnectionInfo_GetUsername(m_info); }

    // Password
    void setPassword(const std::string& password) { JDBCConnectionInfo_SetPassword(m_info, password); }
    std::string getPassword() const { return JDBCConnectionInfo_GetPassword(m_info); }

    // Service Name
    void setServiceName(const std::string& serviceName) { JDBCConnectionInfo_SetServiceName(m_info, serviceName); }
    std::string getServiceName() const { return JDBCConnectionInfo_GetServiceName(m_info); }

    // SID
    void setSid(const std::string& sid) { JDBCConnectionInfo_SetSid(m_info, sid); }
    std::string getSid() const { return JDBCConnectionInfo_GetSid(m_info); }

    // Use Service Name
    void setUseServiceName(bool useServiceName) { JDBCConnectionInfo_SetUseServiceName(m_info, useServiceName); }
    bool isUseServiceName() const { return JDBCConnectionInfo_IsUseServiceName(m_info); }

    // Connection Timeout
    void setConnectionTimeout(JDBCInt32 timeout) { JDBCConnectionInfo_SetConnectionTimeout(m_info, timeout); }
    JDBCInt32 getConnectionTimeout() const { return JDBCConnectionInfo_GetConnectionTimeout(m_info); }

    // Query Timeout
    void setQueryTimeout(JDBCInt32 timeout) { JDBCConnectionInfo_SetQueryTimeout(m_info, timeout); }
    JDBCInt32 getQueryTimeout() const { return JDBCConnectionInfo_GetQueryTimeout(m_info); }

    // Auto Commit
    void setAutoCommit(bool autoCommit) { JDBCConnectionInfo_SetAutoCommit(m_info, autoCommit); }
    bool getAutoCommit() const { return JDBCConnectionInfo_GetAutoCommit(m_info); }

    // Additional Properties
    void addProperty(const std::string& key, const std::string& value) { JDBCConnectionInfo_AddProperty(m_info, key, value); }
    std::map<std::string, std::string> getAdditionalProperties() const { return JDBCConnectionInfo_GetAdditionalProperties(m_info); }
    std::string getAuthMethod() const { return JDBCConnectionInfo_GetAuthMethod(m_info); }
};

#endif

#endif // JDBCSTRUCTS_H
