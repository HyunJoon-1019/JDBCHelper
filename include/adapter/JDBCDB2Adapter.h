#pragma once

#ifdef _WIN32
// Suppress C4251: needs to have dll-interface warning for STL containers
#pragma warning(push)
#pragma warning(disable: 4251)
#endif

#include "adapter/JDBCDatabaseAdapter.h"
#include <unordered_map>


/**
 * IBM DB2 Database Adapter
 * Supports DB2 for z/OS, DB2 for LUW (Linux, Unix, Windows)
 * Handles DB2-specific features including XML, ROWID, BLOB/CLOB, and advanced SQL types
 */
class JDBC_EXPORT JDBCDB2Adapter : public JDBCDatabaseAdapter {
public:
    JDBCDB2Adapter();
    virtual ~JDBCDB2Adapter() = default;

    // Core methods from base class
    JDBCResult prepareAdapterConfig(const JDBCConnectionInfo& connectionInfo, 
                                 JDBCAdapterConfig& config) const override;
    JDBCResult convertResultSetTypes(const std::vector<JDBCColumnInfo>& columns,
                                  const std::vector<std::string>& rawValues,
                                  std::vector<JDBCColumnValue>& convertedValues) const override;

    // DB2-specific type handlers
    JDBCResult convertDB2Type(int sqlType, const std::string& typeName, 
                           const std::string& rawValue, JDBCColumnValue& result) const;
    JDBCResult handleXMLType(const std::string& value, JDBCColumnValue& result) const;
    JDBCResult handleRowIDType(const std::string& value, JDBCColumnValue& result) const;
    JDBCResult handleBinaryType(const std::string& value, JDBCColumnValue& result) const;
    JDBCResult handleDecFloatType(const std::string& value, JDBCColumnValue& result) const;
    JDBCResult handleGraphicType(const std::string& value, JDBCColumnValue& result) const;

    // Connection URL building
    std::string buildConnectionURL(const JDBCConnectionInfo& connectionInfo) const;
    JDBCResult buildConnectionProperties(const JDBCConnectionInfo& connectionInfo,
                                      std::map<std::string, std::string>& properties) const;

    // DB2-specific features
    JDBCResult handleStoredProcedure(const std::string& procedureName, 
                                  const std::vector<std::string>& parameters) const;
    JDBCResult buildPaginationQuery(const std::string& baseQuery, int offset, int limit,
                                 std::string& paginatedQuery) const;

private:
    enum DB2Types {
        DB2_XML = -370,
        DB2_ROWID = -8,
        DB2_BINARY_LARGE_OBJECT = -98,
        DB2_DECFLOAT = -360,
        DB2_GRAPHIC = -95,
        DB2_VARGRAPHIC = -96,
        DB2_LONGVARGRAPHIC = -97,
        DB2_DBCLOB = 2005
    };

    mutable std::unordered_map<std::string, int> m_typeMapping;
    void initializeTypeMapping() const;
    
    // DB2 specific helpers
    std::string formatDB2Timestamp(const std::string& timestamp) const;
    std::string escapeDB2Identifier(const std::string& identifier) const;
};


#ifdef _WIN32
#pragma warning(pop)
#endif