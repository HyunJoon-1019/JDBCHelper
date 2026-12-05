#pragma once

#ifdef _WIN32
// Suppress C4251: needs to have dll-interface warning for STL containers
#pragma warning(push)
#pragma warning(disable: 4251)
#endif

#include "adapter/JDBCDatabaseAdapter.h"
#include <unordered_map>


/**
 * Sybase ASE (Adaptive Server Enterprise) Database Adapter
 * Supports Sybase ASE 15.x, 16.x versions
 * Handles Sybase-specific features including IMAGE, TEXT, UNITEXT, and stored procedures
 */
class JDBC_EXPORT JDBCSybaseASEAdapter : public JDBCDatabaseAdapter {
public:
    JDBCSybaseASEAdapter();
    virtual ~JDBCSybaseASEAdapter() = default;

    // Core methods from base class
    JDBCResult prepareAdapterConfig(const JDBCConnectionInfo& connectionInfo, 
                                 JDBCAdapterConfig& config) const override;
    JDBCResult convertResultSetTypes(const std::vector<JDBCColumnInfo>& columns,
                                  const std::vector<std::string>& rawValues,
                                  std::vector<JDBCColumnValue>& convertedValues) const override;

    // Type-specific handlers
    virtual JDBCResult handleNumberType(const std::string& rawValue, int precision, int scale, JDBCColumnValue& result) const override;
    virtual JDBCResult handleTimestampType(const std::string& rawValue, const std::string& format, JDBCColumnValue& result) const override;
    virtual JDBCResult handleClobType(const std::string& rawValue, JDBCColumnValue& result) const override;
    virtual JDBCResult handleBlobType(const std::vector<uint8_t>& rawData, JDBCColumnValue& result) const override;
    virtual JDBCResult handleRefCursorType(const std::string& cursorData, JDBCColumnValue& result) const override;
    virtual JDBCResult handleCollectionType(const std::string& collectionData, const std::string& elementType, JDBCColumnValue& result) const override;
    virtual JDBCResult handleIntervalType(const std::string& rawValue, const std::string& intervalType, JDBCColumnValue& result) const override;
    virtual JDBCResult handleRawType(const std::vector<uint8_t>& rawData, JDBCColumnValue& result) const override;
    virtual JDBCResult handleXMLType(const std::string& xmlData, JDBCColumnValue& result) const override;
    virtual JDBCResult handleJSONType(const std::string& jsonData, JDBCColumnValue& result) const override;
    virtual JDBCResult handleGeometryType(const std::string& geometryData, JDBCColumnValue& result) const override;
    virtual JDBCResult handleArrayType(const std::string& arrayData, const std::string& elementType, JDBCColumnValue& result) const override;

    // Sybase ASE-specific type handlers
    JDBCResult convertSybaseASEType(int sqlType, const std::string& typeName, 
                                 const std::string& rawValue, JDBCColumnValue& result) const;
    JDBCResult handleImageType(const std::string& value, JDBCColumnValue& result) const;
    JDBCResult handleTextType(const std::string& value, JDBCColumnValue& result) const;
    JDBCResult handleUnitextType(const std::string& value, JDBCColumnValue& result) const;
    JDBCResult handleTimestampType(const std::string& value, JDBCColumnValue& result) const;
    JDBCResult handleDatetimeType(const std::string& value, JDBCColumnValue& result) const;
    JDBCResult handleMoneyType(const std::string& value, JDBCColumnValue& result) const;

    // Connection URL building
    std::string buildConnectionURL(const JDBCConnectionInfo& connectionInfo) const;
    JDBCResult buildConnectionProperties(const JDBCConnectionInfo& connectionInfo,
                                      std::map<std::string, std::string>& properties) const;

    // Sybase ASE-specific features
    JDBCResult handleStoredProcedure(const std::string& procedureName, 
                                  const std::vector<std::string>& parameters) const;
    JDBCResult buildTopQuery(const std::string& baseQuery, int limit,
                          std::string& topQuery) const;
    JDBCResult handleIdentityColumn(const std::string& tableName, 
                                 const std::string& columnName) const;

private:
    enum SybaseASETypes {
        SYBASE_IMAGE = -4,
        SYBASE_TEXT = -1,
        SYBASE_UNITEXT = -10,
        SYBASE_TIMESTAMP = -2,
        SYBASE_DATETIME = 93,
        SYBASE_SMALLDATETIME = 94,      // Changed from 93 to avoid duplicate
        SYBASE_MONEY = 3,
        SYBASE_SMALLMONEY = 4           // Changed from 3 to avoid duplicate
    };

    mutable std::unordered_map<std::string, int> m_typeMapping;
    void initializeTypeMapping() const;
    
    // Sybase ASE specific helpers
    std::string formatSybaseDateTime(const std::string& datetime) const;
    std::string formatSybaseMoney(const std::string& money) const;
    std::string escapeSybaseIdentifier(const std::string& identifier) const;
};


#ifdef _WIN32
#pragma warning(pop)
#endif