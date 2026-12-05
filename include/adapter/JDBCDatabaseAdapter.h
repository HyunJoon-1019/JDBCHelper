#pragma once

#ifdef _WIN32
// Suppress C4251: needs to have dll-interface warning for STL containers
#pragma warning(push)
#pragma warning(disable: 4251)
#endif

#include "common/JDBCDefines.h"
#include "common/JDBCEnums.h"
#include "common/JDBCStructs.h"
#include "common/JDBCSQLTypes.h"
#include <string>
#include <map>
#include <vector>
#include <memory>

/**
 * Database Adapter Configuration Bundle
 * All adapter information prepared once and passed to Java
 */
struct JDBC_EXPORT JDBCAdapterConfig {
    // Basic database information
    JDBCDatabaseType databaseType;
    std::string driverClassName;
    int defaultPort;
    std::string validationQuery;
    
    // Connection configuration
    std::string connectionURL;
    std::map<std::string, std::string> connectionProperties;
    std::vector<std::string> postConnectionCommands;
    
    // SQL syntax configuration
    std::string identifierQuoteChar;
    std::string literalQuoteChar;
    bool supportsOffset;
    std::string currentTimestampFunction;
    std::string limitClause;                // Database-specific LIMIT syntax
    std::string topClause;                  // Database-specific TOP syntax
    
    // Type support configuration
    bool supportsAdvancedTypes;
    bool supportsArrayTypes;
    bool supportsJSONType;
    bool supportsXMLType;
    bool supportsSpatialTypes;
    bool supportsFullTextSearch;
    bool supportsTransactions;
    bool supportsStoredProcedures;
    bool supportsFunctions;
    std::map<std::string, int> typeMapping;
    std::vector<std::string> advancedTypes;
    
    // Metadata query templates
    std::string schemaQuery;
    std::string tableListQuery;
    std::string columnInfoQuery;
    std::string indexListQuery;
    std::string procedureListQuery;
    std::string functionListQuery;
    
    // Database-specific features
    std::map<std::string, std::string> databaseFeatures;
    std::vector<std::string> supportedFunctions;
    
    JDBCAdapterConfig() :
        databaseType(JDBC_DB_UNKNOWN),
        defaultPort(0),
        supportsOffset(true),
        supportsAdvancedTypes(false),
        supportsArrayTypes(false),
        supportsJSONType(false),
        supportsXMLType(false),
        supportsSpatialTypes(false),
        supportsFullTextSearch(false),
        supportsTransactions(true),
        supportsStoredProcedures(false),
        supportsFunctions(false) {}
};

/**
 * C++ Database Adapter Interface - Performance Optimized
 * Called ONCE during connection setup to prepare all configuration
 * No runtime JNI calls for better performance
 */
class JDBC_EXPORT JDBCDatabaseAdapter {
public:
    virtual ~JDBCDatabaseAdapter() = default;

    // Core method: prepare all adapter configuration at once
    virtual JDBCResult prepareAdapterConfig(const JDBCConnectionInfo& connectionInfo, 
                                         JDBCAdapterConfig& config) const = 0;

    // Batch type conversion for ResultSet processing
    virtual JDBCResult convertResultSetTypes(const std::vector<JDBCColumnInfo>& columns,
                                          const std::vector<std::string>& rawValues,
                                          std::vector<JDBCColumnValue>& convertedValues) const = 0;

    // Database-specific SQL generation helpers
    virtual std::string buildLimitQuery(const std::string& baseQuery, int limit) const;
    virtual std::string buildOffsetQuery(const std::string& baseQuery, int offset, int limit) const;
    virtual std::string buildPaginationQuery(const std::string& baseQuery, int offset, int limit) const;
    virtual std::string escapeName(const std::string& name) const;
    virtual std::string escapeValue(const std::string& value) const;

protected:
    JDBCDatabaseAdapter(JDBCDatabaseType type) : m_databaseType(type) {}
    
    JDBCDatabaseType m_databaseType;
    
    // Helper methods for common operations
    JDBCResult parseJSONString(const std::string& jsonStr, JDBCColumnValue& result) const;
    JDBCResult parseXMLString(const std::string& xmlStr, JDBCColumnValue& result) const;
    JDBCResult parseArrayString(const std::string& arrayStr, JDBCColumnValue& result) const;
    JDBCResult parseSpatialString(const std::string& spatialStr, JDBCColumnValue& result) const;
    JDBCResult parseNetworkString(const std::string& networkStr, JDBCColumnValue& result) const;
    JDBCResult parseRangeString(const std::string& rangeStr, JDBCColumnValue& result) const;
    JDBCResult parseCustomType(const std::string& customStr, const std::string& typeName, JDBCColumnValue& result) const;
    std::string formatErrorMessage(const std::string& operation, const std::string& error) const;
    
    // Database-specific type handlers - must be implemented by each adapter
    virtual JDBCResult handleNumberType(const std::string& rawValue, int precision, int scale, JDBCColumnValue& result) const;
    virtual JDBCResult handleTimestampType(const std::string& rawValue, const std::string& format, JDBCColumnValue& result) const;
    virtual JDBCResult handleClobType(const std::string& rawValue, JDBCColumnValue& result) const;
    virtual JDBCResult handleBlobType(const std::vector<uint8_t>& rawData, JDBCColumnValue& result) const;
    virtual JDBCResult handleRefCursorType(const std::string& cursorData, JDBCColumnValue& result) const;
    virtual JDBCResult handleCollectionType(const std::string& collectionData, const std::string& elementType, JDBCColumnValue& result) const;
    virtual JDBCResult handleIntervalType(const std::string& rawValue, const std::string& intervalType, JDBCColumnValue& result) const;
    virtual JDBCResult handleRawType(const std::vector<uint8_t>& rawData, JDBCColumnValue& result) const;
    virtual JDBCResult handleXMLType(const std::string& xmlData, JDBCColumnValue& result) const;
    virtual JDBCResult handleJSONType(const std::string& jsonData, JDBCColumnValue& result) const;
    virtual JDBCResult handleGeometryType(const std::string& geometryData, JDBCColumnValue& result) const;
    virtual JDBCResult handleArrayType(const std::string& arrayData, const std::string& elementType, JDBCColumnValue& result) const;
};

// C API functions are implemented in JDBCDatabaseAdapter.cpp
// Declarations moved to separate C API header if needed

/**
 * Factory class for creating database adapters
 */
class JDBC_EXPORT JDBCAdapterFactory {
public:
    static std::unique_ptr<JDBCDatabaseAdapter> createAdapter(JDBCDatabaseType databaseType);
    static std::vector<JDBCDatabaseType> getSupportedDatabaseTypes();
    static const char* getDatabaseTypeName(JDBCDatabaseType type);
    static JDBCDatabaseType getDatabaseTypeFromName(const char* typeName);
    static bool isSupported(JDBCDatabaseType databaseType);
    static std::vector<std::string> getAllDatabaseNames();
    
private:
    JDBCAdapterFactory() = default;
};

// Additional helper functions for all adapters
JDBCResult ParseStandardSQLType(int sqlType, const std::string& rawValue, JDBCColumnValue& result);
std::string FormatTimestamp(const std::string& timestamp, const std::string& format);
JDBCResult ValidateConnectionString(const std::string& connectionString);
std::string GenerateConnectionId();

#ifdef _WIN32
#pragma warning(pop)
#endif