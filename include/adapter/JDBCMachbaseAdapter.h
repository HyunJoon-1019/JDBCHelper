#pragma once

#ifdef _WIN32
// Suppress C4251: needs to have dll-interface warning for STL containers
#pragma warning(push)
#pragma warning(disable: 4251)
#endif

#include "adapter/JDBCDatabaseAdapter.h"
#include <unordered_map>

/**
 * Machbase Database Adapter
 * Handles Machbase-specific features as a time-series database.
 * Machbase specializes in high-speed time-series data ingestion and retrieval
 * with nanosecond precision timestamps, TAG tables, and time-series analytics.
 * JDBC 4.2 compliant, Driver version 3.0.0.
 */
class JDBC_EXPORT JDBCMachbaseAdapter : public JDBCDatabaseAdapter {
public:
    JDBCMachbaseAdapter();
    virtual ~JDBCMachbaseAdapter() = default;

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

    // Machbase-specific type handlers
    JDBCResult convertMachbaseType(int sqlType, const std::string& typeName, 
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

    // Machbase-specific type handlers (time-series)
    JDBCResult handleDatetimeType(const std::string& value, JDBCColumnValue& result) const;
    JDBCResult handleIPv4Type(const std::string& value, JDBCColumnValue& result) const;
    JDBCResult handleIPv6Type(const std::string& value, JDBCColumnValue& result) const;
    JDBCResult handleNanosecondTimestamp(const std::string& value, JDBCColumnValue& result) const;
    JDBCResult handleTextType(const std::string& value, JDBCColumnValue& result) const;
    JDBCResult handleBinaryType(const std::string& value, JDBCColumnValue& result) const;

private:
    // Machbase type constants
    enum MachbaseTypes {
        MACHBASE_SHORT     = 5,
        MACHBASE_USHORT    = 5001,
        MACHBASE_INTEGER   = 4,
        MACHBASE_UINTEGER  = 5002,
        MACHBASE_LONG      = -5,
        MACHBASE_ULONG     = 5003,
        MACHBASE_FLOAT     = 6,
        MACHBASE_DOUBLE    = 8,
        MACHBASE_DATETIME  = 93,    // Nanosecond precision timestamp
        MACHBASE_VARCHAR   = 12,
        MACHBASE_TEXT      = 2005,  // Large text (CLOB-like)
        MACHBASE_BINARY    = -2,    // Binary data
        MACHBASE_CLOB      = 2005,
        MACHBASE_BLOB      = 2004,
        MACHBASE_IPV4      = 6001,  // IPv4 address type
        MACHBASE_IPV6      = 6002,  // IPv6 address type
        MACHBASE_JSON      = 6003   // JSON type
    };

    // Java SQL Types constants
    static constexpr int java_sql_Types_OTHER = 1111;

    // Type mapping cache
    mutable std::unordered_map<std::string, int> m_typeMapping;
    
    void initializeTypeMapping() const;
    int getMachbaseTypeCode(const std::string& typeName) const;
};

#ifdef _WIN32
#pragma warning(pop)
#endif
