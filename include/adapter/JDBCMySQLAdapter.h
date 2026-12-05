#pragma once

#ifdef _WIN32
// Suppress C4251: needs to have dll-interface warning for STL containers
#pragma warning(push)
#pragma warning(disable: 4251)
#endif

#include "adapter/JDBCDatabaseAdapter.h"
#include <unordered_map>


/**
 * MySQL Database Adapter
 * Handles MySQL-specific features including JSON, GEOMETRY, YEAR, SET, ENUM, etc.
 */
class JDBC_EXPORT JDBCMySQLAdapter : public JDBCDatabaseAdapter {
public:
    JDBCMySQLAdapter();
    virtual ~JDBCMySQLAdapter() = default;

    // Core methods from base class
    JDBCResult prepareAdapterConfig(const JDBCConnectionInfo& connectionInfo, 
                                 JDBCAdapterConfig& config) const override;
    JDBCResult convertResultSetTypes(const std::vector<JDBCColumnInfo>& columns,
                                  const std::vector<std::string>& rawValues,
                                  std::vector<JDBCColumnValue>& convertedValues) const override;

    // MySQL-specific type handlers
    JDBCResult convertMySQLType(int sqlType, const std::string& typeName, 
                             const std::string& rawValue, JDBCColumnValue& result) const;
    JDBCResult handleJSONType(const std::string& value, JDBCColumnValue& result) const;
    JDBCResult handleGeometryType(const std::string& typeName, const std::string& value, JDBCColumnValue& result) const;
    JDBCResult handleYearType(const std::string& value, JDBCColumnValue& result) const;
    JDBCResult handleSetType(const std::string& value, JDBCColumnValue& result) const;
    JDBCResult handleEnumType(const std::string& value, JDBCColumnValue& result) const;
    JDBCResult handleBitType(const std::string& value, JDBCColumnValue& result) const;
    JDBCResult handleTimeType(const std::string& value, JDBCColumnValue& result) const;

    // Connection URL building
    std::string buildConnectionURL(const JDBCConnectionInfo& connectionInfo) const;
    JDBCResult buildConnectionProperties(const JDBCConnectionInfo& connectionInfo,
                                      std::map<std::string, std::string>& properties) const;

private:
    // MySQL specific types
    enum MySQLTypes {
        MYSQL_JSON = 245,
        MYSQL_GEOMETRY = -2,
        MYSQL_YEAR = 91,
        MYSQL_SET = -101,
        MYSQL_ENUM = 12,
        MYSQL_BIT = -102,
        MYSQL_TINYTEXT = -103,
        MYSQL_MEDIUMTEXT = -104,
        MYSQL_LONGTEXT = -105,
        MYSQL_TINYBLOB = -106,
        MYSQL_MEDIUMBLOB = -107,
        MYSQL_LONGBLOB = -108
    };

    // Type mapping cache
    mutable std::unordered_map<std::string, int> m_typeMapping;
    
    void initializeTypeMapping() const;
    int getMySQLTypeCode(const std::string& typeName) const;
    JDBCResult parseGeometryWKT(const std::string& wkt, std::map<std::string, std::string>& properties) const;
    JDBCResult parseSetValues(const std::string& setValue, std::vector<std::string>& values) const;
    JDBCResult parseBitValue(const std::string& bitValue, std::map<std::string, std::string>& properties) const;
    bool isSupportedMySQLVersion(const std::string& version) const;
    std::string formatMySQLVersion(int major, int minor, int patch) const;
};


#ifdef _WIN32
#pragma warning(pop)
#endif