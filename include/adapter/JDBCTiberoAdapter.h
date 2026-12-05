#pragma once

#ifdef _WIN32
// Suppress C4251: needs to have dll-interface warning for STL containers
#pragma warning(push)
#pragma warning(disable: 4251)
#endif

#include "adapter/JDBCDatabaseAdapter.h"
#include <unordered_map>


class JDBC_EXPORT JDBCTiberoAdapter : public JDBCDatabaseAdapter {
public:
    JDBCTiberoAdapter();
    virtual ~JDBCTiberoAdapter() = default;

    JDBCResult prepareAdapterConfig(const JDBCConnectionInfo& connectionInfo, 
                                 JDBCAdapterConfig& config) const override;
    JDBCResult convertResultSetTypes(const std::vector<JDBCColumnInfo>& columns,
                                  const std::vector<std::string>& rawValues,
                                  std::vector<JDBCColumnValue>& convertedValues) const override;

    JDBCResult convertTiberoType(int sqlType, const std::string& typeName, 
                              const std::string& rawValue, JDBCColumnValue& result) const;
    JDBCResult handleXMLType(const std::string& value, JDBCColumnValue& result) const;
    JDBCResult handleRowIDType(const std::string& value, JDBCColumnValue& result) const;

    std::string buildConnectionURL(const JDBCConnectionInfo& connectionInfo) const;
    std::map<std::string, std::string> buildConnectionProperties(const JDBCConnectionInfo& connectionInfo) const;

    // Missing method declarations from base class interface
    JDBCDatabaseType getDatabaseType() const;
    const char* getDriverClassName() const;
    int getDefaultPort() const;
    JDBCResult validateConnectionInfo(const JDBCConnectionInfo& connectionInfo) const;
    const char* getValidationQuery() const;
    std::string escapeIdentifier(const std::string& identifier) const;
    std::string escapeLiteral(const std::string& literal) const;
    std::string getLimitClause(int limit, int offset = 0) const;
    const char* getCurrentTimestampFunction() const;
    bool supportsAdvancedTypes() const;
    bool supportsArrayTypes() const;
    bool supportsJSONType() const;
    bool supportsXMLType() const;
    std::vector<std::string> getSupportedAdvancedTypes() const;

    // Override base class virtual methods
    JDBCResult handleNumberType(const std::string& rawValue, int precision, int scale, JDBCColumnValue& result) const override;
    JDBCResult handleTimestampType(const std::string& rawValue, const std::string& format, JDBCColumnValue& result) const override;
    JDBCResult handleClobType(const std::string& rawValue, JDBCColumnValue& result) const override;
    JDBCResult handleBlobType(const std::vector<uint8_t>& rawData, JDBCColumnValue& result) const override;
    JDBCResult handleRefCursorType(const std::string& cursorData, JDBCColumnValue& result) const override;
    JDBCResult handleCollectionType(const std::string& collectionData, const std::string& elementType, JDBCColumnValue& result) const override;
    JDBCResult handleIntervalType(const std::string& rawValue, const std::string& intervalType, JDBCColumnValue& result) const override;
    JDBCResult handleRawType(const std::vector<uint8_t>& rawData, JDBCColumnValue& result) const override;
    JDBCResult handleJSONType(const std::string& jsonData, JDBCColumnValue& result) const override;
    JDBCResult handleGeometryType(const std::string& geometryData, JDBCColumnValue& result) const override;
    JDBCResult handleArrayType(const std::string& arrayData, const std::string& elementType, JDBCColumnValue& result) const override;

private:
    enum TiberoTypes {
        TIBERO_XML = 2009,
        TIBERO_ROWID = -8
    };

    mutable std::unordered_map<std::string, int> m_typeMapping;
    void initializeTypeMapping() const;
};


#ifdef _WIN32
#pragma warning(pop)
#endif