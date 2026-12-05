#pragma once

#ifdef _WIN32
// Suppress C4251: needs to have dll-interface warning for STL containers
#pragma warning(push)
#pragma warning(disable: 4251)
#endif

#include "adapter/JDBCDatabaseAdapter.h"
#include <unordered_map>


/**
 * MariaDB Database Adapter
 * Supports MariaDB-specific features and MySQL compatibility
 */
class JDBC_EXPORT JDBCMariaDBAdapter : public JDBCDatabaseAdapter {
public:
    JDBCMariaDBAdapter();
    virtual ~JDBCMariaDBAdapter() = default;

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
    virtual JDBCResult handleBlobType(const void* blobData, size_t length, JDBCColumnValue& result) const;
    virtual JDBCResult handleRefCursorType(const std::string& cursorData, JDBCColumnValue& result) const override;
    virtual JDBCResult handleCursorType(const std::string& cursorData, JDBCColumnValue& result) const;
    virtual JDBCResult handleCollectionType(const std::string& collectionData, const std::string& elementType, JDBCColumnValue& result) const override;
    virtual JDBCResult handleIntervalType(const std::string& rawValue, const std::string& intervalType, JDBCColumnValue& result) const override;
    virtual JDBCResult handleIntervalType(const std::string& intervalValue, JDBCColumnValue& result) const;
    virtual JDBCResult handleRawType(const std::vector<uint8_t>& rawData, JDBCColumnValue& result) const override;
    virtual JDBCResult handleXMLType(const std::string& xmlData, JDBCColumnValue& result) const override;
    virtual JDBCResult handleXmlType(const std::string& xmlData, JDBCColumnValue& result) const;
    virtual JDBCResult handleJSONType(const std::string& jsonData, JDBCColumnValue& result) const override;
    virtual JDBCResult handleJsonType(const std::string& jsonData, JDBCColumnValue& result) const;
    virtual JDBCResult handleUuidType(const std::string& uuidString, JDBCColumnValue& result) const;
    virtual JDBCResult handleBooleanType(bool boolValue, JDBCColumnValue& result) const;
    virtual JDBCResult handleGeometryType(const std::string& geometryData, JDBCColumnValue& result) const override;
    virtual JDBCResult handleArrayType(const std::string& arrayData, const std::string& elementType, JDBCColumnValue& result) const override;

    // MariaDB-specific features
    std::string buildConnectionURL(const JDBCConnectionInfo& connectionInfo) const;
    JDBCResult buildConnectionProperties(const JDBCConnectionInfo& connectionInfo,
                                      std::map<std::string, std::string>& properties) const;

private:
    // MariaDB-specific type handlers
    JDBCResult handleDynamicColumnType(const std::string& value, JDBCColumnValue& result) const;

    mutable std::unordered_map<std::string, int> m_typeMapping;
    void initializeTypeMapping() const;
};


#ifdef _WIN32
#pragma warning(pop)
#endif