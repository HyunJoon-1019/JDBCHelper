#pragma once

#ifdef _WIN32
// Suppress C4251: needs to have dll-interface warning for STL containers
#pragma warning(push)
#pragma warning(disable: 4251)
#endif

#include "adapter/JDBCDatabaseAdapter.h"
#include <unordered_map>

/**
 * DuckDB Database Adapter
 * Handles DuckDB-specific features including LIST, STRUCT, MAP, UNION types,
 * columnar storage, vectorized execution, and analytical query support.
 * DuckDB is an in-process analytical database similar to SQLite but optimized for OLAP.
 */
class JDBC_EXPORT JDBCDuckDBAdapter : public JDBCDatabaseAdapter {
public:
    JDBCDuckDBAdapter();
    virtual ~JDBCDuckDBAdapter() = default;

    // Basic database info
    JDBCDatabaseType getDatabaseType() const;
    const char* getDriverClassName() const;
    int getDefaultPort() const;

    // Connection management
    std::string buildConnectionURL(const JDBCConnectionInfo& connectionInfo) const;
    std::map<std::string, std::string> buildConnectionProperties(const JDBCConnectionInfo& connectionInfo) const;
    JDBCResult validateConnectionInfo(const JDBCConnectionInfo& connectionInfo) const;
    const char* getValidationQuery() const;

    // SQL generation
    std::string escapeIdentifier(const std::string& identifier) const;
    std::string escapeLiteral(const std::string& literal) const;
    std::string getLimitClause(int limit, int offset) const;
    const char* getCurrentTimestampFunction() const;

    // Advanced type support
    bool supportsAdvancedTypes() const;
    bool supportsArrayTypes() const;
    bool supportsJSONType() const;
    bool supportsXMLType() const;
    std::vector<std::string> getSupportedAdvancedTypes() const;

    // Core methods from base class
    JDBCResult prepareAdapterConfig(const JDBCConnectionInfo& connectionInfo, 
                                 JDBCAdapterConfig& config) const;
    JDBCResult convertResultSetTypes(const std::vector<JDBCColumnInfo>& columns,
                                  const std::vector<std::string>& rawValues,
                                  std::vector<JDBCColumnValue>& convertedValues) const;

    // DuckDB-specific type handlers
    JDBCResult convertDuckDBType(int sqlType, const std::string& typeName, 
                              const std::string& rawValue, JDBCColumnValue& result) const;

    // Override base class virtual methods
    JDBCResult handleNumberType(const std::string& rawValue, int precision, int scale, JDBCColumnValue& result) const;
    JDBCResult handleTimestampType(const std::string& rawValue, const std::string& format, JDBCColumnValue& result) const;
    JDBCResult handleClobType(const std::string& rawValue, JDBCColumnValue& result) const;
    JDBCResult handleBlobType(const std::vector<uint8_t>& rawData, JDBCColumnValue& result) const;
    JDBCResult handleRefCursorType(const std::string& cursorData, JDBCColumnValue& result) const;
    JDBCResult handleCollectionType(const std::string& collectionData, const std::string& elementType, JDBCColumnValue& result) const;
    JDBCResult handleIntervalType(const std::string& rawValue, const std::string& intervalType, JDBCColumnValue& result) const;
    JDBCResult handleRawType(const std::vector<uint8_t>& rawData, JDBCColumnValue& result) const;
    JDBCResult handleXMLType(const std::string& xmlData, JDBCColumnValue& result) const;
    JDBCResult handleJSONType(const std::string& jsonData, JDBCColumnValue& result) const;
    JDBCResult handleGeometryType(const std::string& geometryData, JDBCColumnValue& result) const;
    JDBCResult handleArrayType(const std::string& arrayData, const std::string& elementType, JDBCColumnValue& result) const;

    // DuckDB-specific type handlers
    JDBCResult handleListType(const std::string& value, JDBCColumnValue& result) const;
    JDBCResult handleStructType(const std::string& value, JDBCColumnValue& result) const;
    JDBCResult handleMapType(const std::string& value, JDBCColumnValue& result) const;
    JDBCResult handleUnionType(const std::string& value, JDBCColumnValue& result) const;
    JDBCResult handleHugeIntType(const std::string& value, JDBCColumnValue& result) const;
    JDBCResult handleUUIDType(const std::string& value, JDBCColumnValue& result) const;
    JDBCResult handleTimestampTZType(const std::string& value, JDBCColumnValue& result) const;
    JDBCResult handleEnumType(const std::string& value, JDBCColumnValue& result) const;
    JDBCResult handleBitStringType(const std::string& value, JDBCColumnValue& result) const;

private:
    // DuckDB type constants
    enum DuckDBTypes {
        DUCKDB_BOOLEAN     = 16,
        DUCKDB_TINYINT     = -6,
        DUCKDB_SMALLINT    = 5,
        DUCKDB_INTEGER     = 4,
        DUCKDB_BIGINT      = -5,
        DUCKDB_HUGEINT     = 5001,
        DUCKDB_UTINYINT    = 5002,
        DUCKDB_USMALLINT   = 5003,
        DUCKDB_UINTEGER    = 5004,
        DUCKDB_UBIGINT     = 5005,
        DUCKDB_FLOAT       = 6,
        DUCKDB_DOUBLE      = 8,
        DUCKDB_DECIMAL     = 3,
        DUCKDB_VARCHAR     = 12,
        DUCKDB_BLOB        = -4,
        DUCKDB_TIMESTAMP   = 93,
        DUCKDB_TIMESTAMP_S = 5010,
        DUCKDB_TIMESTAMP_MS = 5011,
        DUCKDB_TIMESTAMP_NS = 5012,
        DUCKDB_TIMESTAMP_TZ = 5013,
        DUCKDB_DATE        = 91,
        DUCKDB_TIME        = 92,
        DUCKDB_TIME_TZ     = 5014,
        DUCKDB_INTERVAL    = 5015,
        DUCKDB_UUID        = 5016,
        DUCKDB_JSON        = 5017,
        DUCKDB_LIST        = 5020,
        DUCKDB_STRUCT      = 5021,
        DUCKDB_MAP         = 5022,
        DUCKDB_UNION       = 5023,
        DUCKDB_ENUM        = 5024,
        DUCKDB_BIT         = 5025
    };

    // Java SQL Types constants
    static constexpr int java_sql_Types_OTHER = 1111;

    // Type mapping cache
    mutable std::unordered_map<std::string, int> m_typeMapping;
    
    void initializeTypeMapping() const;
    int getDuckDBTypeCode(const std::string& typeName) const;
};

#ifdef _WIN32
#pragma warning(pop)
#endif
