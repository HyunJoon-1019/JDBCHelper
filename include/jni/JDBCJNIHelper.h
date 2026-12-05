#pragma once

#include <jni.h>
#include <string>
#include <memory>
#include <vector>
#include "common/JDBCDefines.h"
#include "common/JDBCEnums.h"
#include "common/JDBCStructs.h"

class JDBCJVMManager;

class JDBCJNIHelper {
public:
    JDBCJNIHelper(JDBCJVMManager* jvmManager);
    ~JDBCJNIHelper();

    // Initialization and cleanup
    JDBCResult Initialize();
    void Cleanup();

    // Database connection operations
    jobject CreateJDBCConnection(const JDBCConnectionInfo* connectionInfo);
    JDBCResult TestJDBCConnection(const JDBCConnectionInfo* connectionInfo, JDBCBool* isConnected);
    void CloseJDBCConnection(jobject connection);

    // Statement operations
    jobject CreateStatement(jobject connection);
    jobject PrepareStatement(jobject connection, const JDBCChar* sql);
    jobject CreateCallableStatement(jobject connection, const JDBCChar* sql);
    JDBCResult ExecuteQuery(jobject statement, const JDBCChar* sql, jobject* resultSet);
    JDBCResult ExecuteUpdate(jobject statement, const JDBCChar* sql, JDBCInt64* affectedRows);
    JDBCResult ExecutePreparedStatement(jobject preparedStatement, jobject* resultSet);
    void CloseStatement(jobject statement);

    // ResultSet operations
    JDBCResult ResultSetNext(jobject resultSet, JDBCBool* hasNext);
    JDBCResult GetColumnCount(jobject resultSet, JDBCInt32* columnCount);
    JDBCResult GetColumnInfo(jobject resultSet, JDBCInt32 columnIndex, JDBCColumnInfo* columnInfo);
    JDBCResult GetStringValue(jobject resultSet, JDBCInt32 columnIndex, JDBCChar* buffer, JDBCSize bufferSize, JDBCSize* actualLength);
    JDBCResult GetIntValue(jobject resultSet, JDBCInt32 columnIndex, JDBCInt64* value);
    JDBCResult GetDoubleValue(jobject resultSet, JDBCInt32 columnIndex, JDBCDouble* value);
    JDBCResult IsValueNull(jobject resultSet, JDBCInt32 columnIndex, JDBCBool* isNull);
    void CloseResultSet(jobject resultSet);

    // Parameter binding operations
    JDBCResult BindParameter(jobject preparedStatement, JDBCInt32 parameterIndex, const JDBCVariant* value);
    JDBCResult BindStringParameter(jobject preparedStatement, JDBCInt32 parameterIndex, const JDBCChar* value);
    JDBCResult BindIntParameter(jobject preparedStatement, JDBCInt32 parameterIndex, JDBCInt64 value);
    JDBCResult BindDoubleParameter(jobject preparedStatement, JDBCInt32 parameterIndex, JDBCDouble value);

    // Transaction operations
    JDBCResult BeginTransaction(jobject connection);
    JDBCResult CommitTransaction(jobject connection);
    JDBCResult RollbackTransaction(jobject connection);
    JDBCResult SetAutoCommit(jobject connection, JDBCBool autoCommit);

    // Metadata operations
    JDBCResult GetDatabaseMetadata(jobject connection, JDBCDatabaseMetadata* metadata);
    JDBCResult GetTables(jobject connection, const JDBCChar* catalog, const JDBCChar* schema, 
                      const JDBCChar* tableNamePattern, const JDBCChar* tableTypes, jobject* resultSet);
    JDBCResult GetColumns(jobject connection, const JDBCChar* catalog, const JDBCChar* schema,
                       const JDBCChar* tableName, const JDBCChar* columnNamePattern, jobject* resultSet);

    // Utility methods
    jstring CreateJavaString(const JDBCChar* str);
    std::string GetJavaString(jstring jstr);
    void ReleaseJavaString(jstring jstr, const char* cstr);
    
    JDBCDataType MapJavaTypeToWVType(jint javaType);
    jint MapWVTypeToJavaType(JDBCDataType jdbcType);
    
    JDBCResult HandleJavaException();
    JDBCResult GetJavaExceptionMessage(std::string& message);
    JDBCResult GetSQLExceptionInfo(jthrowable exception, std::string& message, std::string& sqlState, int& errorCode);

    // Database adapter creation
    jobject CreateDatabaseAdapter(JDBCDatabaseType databaseType);
    jstring BuildJDBCUrl(const JDBCConnectionInfo* connectionInfo);

    // Connection pool operations (for future use)
    jobject CreateConnectionPool(const JDBCConnectionInfo* connectionInfo);
    jobject GetPooledConnection(jobject connectionPool);
    void ReturnPooledConnection(jobject connectionPool, jobject connection);

private:
    // Class and method caching
    JDBCResult CacheJavaClasses();
    JDBCResult CacheJavaMethods();
    void CleanupCachedReferences();

    // Internal utility methods
    jobject GetConnectionAdapter(JDBCDatabaseType databaseType);
    jstring GetDriverClassName(JDBCDatabaseType databaseType);
    JDBCResult SetConnectionProperties(jobject connection, const JDBCConnectionInfo* connectionInfo);

    // Get last SQLException info (after HandleJavaException)
    const std::string& GetLastSQLExceptionMessage() const { return m_lastSQLExceptionMessage; }
    const std::string& GetLastSQLState() const { return m_lastSQLState; }
    int GetLastSQLErrorCode() const { return m_lastSQLErrorCode; }

private:
    JDBCJVMManager* m_jvmManager;
    bool m_initialized;

    // Last SQLException information
    std::string m_lastSQLExceptionMessage;
    std::string m_lastSQLState;
    int m_lastSQLErrorCode;

    // Cached Java classes
    jclass m_connectionClass;
    jclass m_statementClass;
    jclass m_preparedStatementClass;
    jclass m_callableStatementClass;
    jclass m_resultSetClass;
    jclass m_resultSetMetaDataClass;
    jclass m_databaseMetaDataClass;
    jclass m_stringClass;
    jclass m_driverManagerClass;
    jclass m_propertiesClass;

    // JDBCHelper specific classes
    jclass m_jdbcHelperClass;
    jclass m_jdbcConnectionAdapterClass;
    jclass m_jdbcDatabaseAdapterClass;

    // Cached method IDs for Connection
    jmethodID m_connection_createStatement;
    jmethodID m_connection_prepareStatement;
    jmethodID m_connection_prepareCall;
    jmethodID m_connection_setAutoCommit;
    jmethodID m_connection_commit;
    jmethodID m_connection_rollback;
    jmethodID m_connection_close;
    jmethodID m_connection_getMetaData;

    // Cached method IDs for Statement
    jmethodID m_statement_executeQuery;
    jmethodID m_statement_executeUpdate;
    jmethodID m_statement_close;

    // Cached method IDs for PreparedStatement
    jmethodID m_preparedStatement_executeQuery;
    jmethodID m_preparedStatement_executeUpdate;
    jmethodID m_preparedStatement_setString;
    jmethodID m_preparedStatement_setInt;
    jmethodID m_preparedStatement_setLong;
    jmethodID m_preparedStatement_setDouble;
    jmethodID m_preparedStatement_setNull;

    // Cached method IDs for ResultSet
    jmethodID m_resultSet_next;
    jmethodID m_resultSet_getString;
    jmethodID m_resultSet_getInt;
    jmethodID m_resultSet_getLong;
    jmethodID m_resultSet_getDouble;
    jmethodID m_resultSet_wasNull;
    jmethodID m_resultSet_close;
    jmethodID m_resultSet_getMetaData;

    // Cached method IDs for ResultSetMetaData
    jmethodID m_resultSetMetaData_getColumnCount;
    jmethodID m_resultSetMetaData_getColumnName;
    jmethodID m_resultSetMetaData_getColumnType;
    jmethodID m_resultSetMetaData_getColumnTypeName;
    jmethodID m_resultSetMetaData_getColumnSize;
    jmethodID m_resultSetMetaData_getScale;
    jmethodID m_resultSetMetaData_isNullable;

    // Cached method IDs for DatabaseMetaData
    jmethodID m_databaseMetaData_getDatabaseProductName;
    jmethodID m_databaseMetaData_getDatabaseProductVersion;
    jmethodID m_databaseMetaData_getDriverName;
    jmethodID m_databaseMetaData_getDriverVersion;
    jmethodID m_databaseMetaData_getURL;
    jmethodID m_databaseMetaData_getUserName;
    jmethodID m_databaseMetaData_getTables;
    jmethodID m_databaseMetaData_getColumns;

    // Cached method IDs for DriverManager
    jmethodID m_driverManager_getConnection;

    // Cached method IDs for JDBCHelper classes
    jmethodID m_jdbcHelper_createConnection;
    jmethodID m_jdbcHelper_testConnection;
    jmethodID m_jdbcConnectionAdapter_connect;
    jmethodID m_jdbcDatabaseAdapter_buildUrl;
};