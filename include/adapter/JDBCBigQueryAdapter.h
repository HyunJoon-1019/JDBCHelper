#pragma once

#ifdef _WIN32
#pragma warning(push)
#pragma warning(disable: 4251)
#endif

#include "adapter/JDBCDatabaseAdapter.h"

/**
 * @brief Google BigQuery JDBC Adapter (Simba driver)
 *
 * JDBC Driver: com.simba.googlebigquery.jdbc42.Driver
 * URL format:
 *   jdbc:bigquery://https://googleapis.com/bigquery/v2:443;
 *     ProjectId=<project>;
 *     OAuthType=0;                  // Service Account
 *     OAuthServiceAcctEmail=<email>;
 *     OAuthPvtKeyPath=<key.json>;
 *
 * Key characteristics:
 *  - Transactions NOT supported (DML is auto-committed)
 *  - Strongly-typed schema (partitioned, clustered tables)
 *  - JSON / STRUCT / ARRAY types
 *  - LIMIT/OFFSET supported
 *  - Stored procedures NOT supported
 *  - Authentication: OAuth2 (service account JSON key)
 *
 * (comment)  Requires Simba BigQuery JDBC driver JAR (commercial license).
 */
class JDBC_EXPORT JDBCBigQueryAdapter : public JDBCDatabaseAdapter {
public:
    JDBCBigQueryAdapter();
    virtual ~JDBCBigQueryAdapter() = default;

    JDBCResult prepareAdapterConfig(const JDBCConnectionInfo& connectionInfo,
                                  JDBCAdapterConfig& config) const override;
    JDBCResult convertResultSetTypes(const std::vector<JDBCColumnInfo>& columns,
                                   const std::vector<std::string>& rawValues,
                                   std::vector<JDBCColumnValue>& convertedValues) const override;

    // Type handlers
    virtual JDBCResult handleNumberType    (const std::string& rawValue, int precision, int scale, JDBCColumnValue& result) const override;
    virtual JDBCResult handleTimestampType (const std::string& rawValue, const std::string& format, JDBCColumnValue& result) const override;
    virtual JDBCResult handleClobType      (const std::string& rawValue, JDBCColumnValue& result) const override;
    virtual JDBCResult handleBlobType      (const std::vector<uint8_t>& rawData, JDBCColumnValue& result) const override;
    virtual JDBCResult handleRefCursorType (const std::string& cursorData, JDBCColumnValue& result) const override;
    virtual JDBCResult handleCollectionType(const std::string& collectionData, const std::string& elementType, JDBCColumnValue& result) const override;
    virtual JDBCResult handleIntervalType  (const std::string& rawValue, const std::string& intervalType, JDBCColumnValue& result) const override;
    virtual JDBCResult handleRawType       (const std::vector<uint8_t>& rawData, JDBCColumnValue& result) const override;
    virtual JDBCResult handleXMLType       (const std::string& xmlData, JDBCColumnValue& result) const override;
    virtual JDBCResult handleJSONType      (const std::string& jsonData, JDBCColumnValue& result) const override;
    virtual JDBCResult handleGeometryType  (const std::string& geometryData, JDBCColumnValue& result) const override;
    virtual JDBCResult handleArrayType     (const std::string& arrayData, const std::string& elementType, JDBCColumnValue& result) const override;

    std::string buildConnectionURL(const JDBCConnectionInfo& connectionInfo) const;
    JDBCResult    buildConnectionProperties(const JDBCConnectionInfo& connectionInfo,
                                          std::map<std::string, std::string>& properties) const;
};

#ifdef _WIN32
#pragma warning(pop)
#endif
