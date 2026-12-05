#pragma once

#ifdef _WIN32
// Suppress C4251: needs to have dll-interface warning for STL containers
#pragma warning(push)
#pragma warning(disable: 4251)
#endif

#include "adapter/JDBCDatabaseAdapter.h"
#include <unordered_map>


/**
 * SQL Server Database Adapter
 * Handles SQL Server-specific features including HIERARCHYID, GEOGRAPHY, GEOMETRY, XML, etc.
 */
class JDBC_EXPORT JDBCSQLServerAdapter : public JDBCDatabaseAdapter {
public:
    JDBCSQLServerAdapter();
    virtual ~JDBCSQLServerAdapter() = default;

    // Core methods from base class
    JDBCResult prepareAdapterConfig(const JDBCConnectionInfo& connectionInfo, 
                                 JDBCAdapterConfig& config) const override;
    JDBCResult convertResultSetTypes(const std::vector<JDBCColumnInfo>& columns,
                                  const std::vector<std::string>& rawValues,
                                  std::vector<JDBCColumnValue>& convertedValues) const override;

    // SQL Server-specific type handlers
    JDBCResult convertSQLServerType(int sqlType, const std::string& typeName, 
                                 const std::string& rawValue, JDBCColumnValue& result) const;
    JDBCResult handleHierarchyIdType(const std::string& value, JDBCColumnValue& result) const;
    JDBCResult handleGeographyType(const std::string& value, JDBCColumnValue& result) const;
    JDBCResult handleGeometryType(const std::string& value, JDBCColumnValue& result) const;
    JDBCResult handleDateTimeOffsetType(const std::string& value, JDBCColumnValue& result) const;
    JDBCResult handleDateTime2Type(const std::string& value, JDBCColumnValue& result) const;
    JDBCResult handleTimeType(const std::string& value, JDBCColumnValue& result) const;
    JDBCResult handleUniqueIdentifierType(const std::string& value, JDBCColumnValue& result) const;
    JDBCResult handleSqlVariantType(const std::string& value, JDBCColumnValue& result) const;
    JDBCResult handleRowVersionType(const std::string& value, JDBCColumnValue& result) const;
    JDBCResult handleXMLType(const std::string& value, JDBCColumnValue& result) const;

    // Connection URL building
    std::string buildConnectionURL(const JDBCConnectionInfo& connectionInfo) const;
    JDBCResult buildConnectionProperties(const JDBCConnectionInfo& connectionInfo,
                                      std::map<std::string, std::string>& properties) const;

private:
    // SQL Server specific types (using constants to avoid compile-time dependencies)
    enum SQLServerTypes {
        SQLSERVER_DATETIMEOFFSET = -155,
        SQLSERVER_HIERARCHYID = -156,
        SQLSERVER_GEOMETRY = -157,
        SQLSERVER_GEOGRAPHY = -158,
        SQLSERVER_DATETIME2 = -159,
        SQLSERVER_TIME = -154,
        SQLSERVER_DATE = 91,
        SQLSERVER_UNIQUEIDENTIFIER = 5001,
        SQLSERVER_XML = 2009,
        SQLSERVER_ROWVERSION = -2,
        SQLSERVER_SQL_VARIANT = 5002,
        SQLSERVER_MONEY = 5003,
        SQLSERVER_SMALLMONEY = 5004
    };

    // Type mapping cache
    mutable std::unordered_map<std::string, int> m_typeMapping;
    
    void initializeTypeMapping() const;
    int getSQLServerTypeCode(const std::string& typeName) const;
    JDBCResult parseHierarchyPath(const std::string& path, std::vector<std::string>& levels) const;
    JDBCResult parseSpatialWKT(const std::string& wkt, std::map<std::string, std::string>& properties) const;
    JDBCResult parseDateTimeOffset(const std::string& value, std::map<std::string, std::string>& properties) const;
    JDBCResult parseUUID(const std::string& uuid, std::map<std::string, std::string>& properties) const;
    bool isValidSQLServerVersion(const std::string& version) const;
};


#ifdef _WIN32
#pragma warning(pop)
#endif