#pragma once

#ifdef _WIN32
// Suppress C4251: needs to have dll-interface warning for STL containers
#pragma warning(push)
#pragma warning(disable: 4251)
#endif

#include "adapter/JDBCDatabaseAdapter.h"
#include <unordered_map>

/**
 * Oracle Database Adapter
 * Handles Oracle-specific features including XMLType, REF CURSOR, VARRAY, etc.
 */
class JDBC_EXPORT JDBCOracleAdapter : public JDBCDatabaseAdapter {
public:
    JDBCOracleAdapter();
    virtual ~JDBCOracleAdapter() = default;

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

    // Oracle-specific type handlers
    JDBCResult convertOracleType(int sqlType, const std::string& typeName, 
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
    
    // Oracle-specific helper methods
    JDBCResult handleTimestampTZ(const std::string& value, JDBCColumnValue& result) const;
    JDBCResult handleObjectType(const std::string& value, JDBCColumnValue& result) const;
    JDBCResult handleOracleNumber(const std::string& value, JDBCColumnValue& result) const;
    JDBCResult handleRowId(const std::string& value, JDBCColumnValue& result) const;
    JDBCResult handleBFileType(const std::string& value, JDBCColumnValue& result) const;
    JDBCResult handleRefCursor(const std::string& value, JDBCColumnValue& result) const;
    JDBCResult handleSDOGeometryType(const std::string& value, JDBCColumnValue& result) const;
    JDBCResult handleURowIdType(const std::string& value, JDBCColumnValue& result) const;
    JDBCResult handleVArrayType(const std::string& value, JDBCColumnValue& result) const;
    JDBCResult handleNestedTableType(const std::string& value, JDBCColumnValue& result) const;
    
    // Oracle-specific features
    JDBCResult handlePLSQLCollection(const std::string& value, JDBCColumnValue& result) const;
    JDBCResult handleXMLTypeExtract(const std::string& xmlData, const std::string& xpath, std::string& result) const;
    JDBCResult parseOracleDate(const std::string& dateStr, JDBCColumnValue& result) const;
    JDBCResult handleOracleBoolean(const std::string& value, JDBCColumnValue& result) const;


private:
    // Oracle type constants
    enum OracleTypes {
        ORACLE_CURSOR = -10,
        ORACLE_BFILE = -13,
        ORACLE_ROWID = -8,
        ORACLE_UROWID = -301,
        ORACLE_TIMESTAMPTZ = -302,
        ORACLE_TIMESTAMPLTZ = -303,
        ORACLE_INTERVALYM = -304,
        ORACLE_INTERVALDS = -305,
        ORACLE_OPAQUE = 2007,
        ORACLE_JAVA_STRUCT = 2008,
        ORACLE_PLSQL_INDEX_TABLE = -14,
        ORACLE_NUMBER = 2,
        ORACLE_RAW = -2,
        ORACLE_FIXED_CHAR = 999,
        ORACLE_SDO_GEOMETRY = 2002,
        ORACLE_VARRAY = 2003,
        ORACLE_NESTED_TABLE = 2003,
        ORACLE_XMLTYPE = 2009,
        ORACLE_ANYTYPE = 2000,
        ORACLE_ANYDATA = 2000,
        ORACLE_ANYDATASET = 2000,
        ORACLE_JSON = 2016
    };
    
    // Java SQL Types constants (to avoid dependencies)
    static constexpr int java_sql_Types_OTHER = 1111;

    // Type mapping cache
    mutable std::unordered_map<std::string, int> m_typeMapping;
    
    void initializeTypeMapping() const;
    int getOracleTypeCode(const std::string& typeName) const;
    std::string formatOracleConnectionString(const JDBCConnectionInfo& connectionInfo) const;
    JDBCResult parseOracleError(const std::string& error) const;
    
    // Oracle SDO_GEOMETRY parsing helper functions
    std::string parseSDOGeometry(const std::string& sdo_geom) const;
    std::string extractGeometryType(const std::string& sdo_geom) const;
    std::string extractSRID(const std::string& sdo_geom) const;
    std::string extractDimensions(const std::string& sdo_geom) const;
    std::string extractCoordinatesFromSDO(const std::string& sdo_content) const;
    
    // Oracle BFILE helper functions
    std::string extractBFileDirectory(const std::string& bfile_value) const;
    std::string extractBFileName(const std::string& bfile_value) const;
    
    // Oracle collection parsing
    void parseOracleCollection(const std::string& collection_str, JDBCColumnValue& result) const;
    
    // Utility functions
    std::vector<uint8_t> hexStringToBytes(const std::string& hex) const;
};

#ifdef _WIN32
#pragma warning(pop)
#endif