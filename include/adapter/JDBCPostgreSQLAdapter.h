#pragma once

#ifdef _WIN32
// Suppress C4251: needs to have dll-interface warning for STL containers
#pragma warning(push)
#pragma warning(disable: 4251)
#endif

#include "adapter/JDBCDatabaseAdapter.h"
#include <unordered_map>


/**
 * PostgreSQL Database Adapter
 * Handles PostgreSQL-specific features including arrays, JSON/JSONB, UUID, geometric types, etc.
 */
class JDBC_EXPORT JDBCPostgreSQLAdapter : public JDBCDatabaseAdapter {
public:
    JDBCPostgreSQLAdapter();
    virtual ~JDBCPostgreSQLAdapter() = default;

    // Core methods from base class
    JDBCResult prepareAdapterConfig(const JDBCConnectionInfo& connectionInfo, 
                                 JDBCAdapterConfig& config) const override;
    JDBCResult convertResultSetTypes(const std::vector<JDBCColumnInfo>& columns,
                                  const std::vector<std::string>& rawValues,
                                  std::vector<JDBCColumnValue>& convertedValues) const override;

    // PostgreSQL-specific type handlers
    JDBCResult convertPostgreSQLType(int sqlType, const std::string& typeName, 
                                  const std::string& rawValue, JDBCColumnValue& result) const;
    JDBCResult handleArrayType(const std::string& value, JDBCColumnValue& result) const;
    JDBCResult handleJSONType(const std::string& value, JDBCColumnValue& result) const;
    JDBCResult handleJSONBType(const std::string& value, JDBCColumnValue& result) const;
    JDBCResult handleUUIDType(const std::string& value, JDBCColumnValue& result) const;
    JDBCResult handleGeometricType(const std::string& typeName, const std::string& value, JDBCColumnValue& result) const;
    JDBCResult handleNetworkType(const std::string& typeName, const std::string& value, JDBCColumnValue& result) const;
    JDBCResult handleRangeType(const std::string& typeName, const std::string& value, JDBCColumnValue& result) const;
    JDBCResult handleHStoreType(const std::string& value, JDBCColumnValue& result) const;
    JDBCResult handleTSVectorType(const std::string& value, JDBCColumnValue& result) const;
    JDBCResult handleIntervalType(const std::string& value, JDBCColumnValue& result) const;
    JDBCResult handleMoneyType(const std::string& value, JDBCColumnValue& result) const;

    // Connection URL building
    std::string buildConnectionURL(const JDBCConnectionInfo& connectionInfo) const;
    JDBCResult buildConnectionProperties(const JDBCConnectionInfo& connectionInfo,
                                      std::map<std::string, std::string>& properties) const;

private:
    // PostgreSQL specific types (using constants to avoid compile-time dependencies)
    enum PostgreSQLTypes {
        POSTGRESQL_ARRAY = 2003,
        POSTGRESQL_JSON = 4001,
        POSTGRESQL_JSONB = 4002,
        POSTGRESQL_UUID = 4003,
        POSTGRESQL_INET = 4004,
        POSTGRESQL_CIDR = 4005,
        POSTGRESQL_MACADDR = 4006,
        POSTGRESQL_POINT = 4007,
        POSTGRESQL_CIRCLE = 4008,
        POSTGRESQL_POLYGON = 4009,
        POSTGRESQL_HSTORE = 4010,
        POSTGRESQL_TSVECTOR = 4011,
        POSTGRESQL_TSQUERY = 4012,
        POSTGRESQL_INTERVAL = 4013,
        POSTGRESQL_MONEY = 4014
    };

    // Type mapping cache
    mutable std::unordered_map<std::string, int> m_typeMapping;
    
    void initializeTypeMapping() const;
    int getPostgreSQLTypeCode(const std::string& typeName) const;
    JDBCResult parseArrayString(const std::string& arrayStr, std::vector<std::string>& elements) const;
    JDBCResult parseHStoreString(const std::string& hstoreStr, std::map<std::string, std::string>& pairs) const;
    JDBCResult parseGeometricValue(const std::string& typeName, const std::string& value, 
                                std::map<std::string, std::string>& properties) const;
    JDBCResult parseRangeValue(const std::string& value, std::map<std::string, std::string>& properties) const;
    JDBCResult parseNetworkAddress(const std::string& value, std::map<std::string, std::string>& properties) const;
};


#ifdef _WIN32
#pragma warning(pop)
#endif