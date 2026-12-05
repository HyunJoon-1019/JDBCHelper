#pragma once

#ifdef _WIN32
#pragma warning(push)
#pragma warning(disable: 4251)
#endif

#include "adapter/JDBCDatabaseAdapter.h"

/**
 * @brief Generic / User-defined JDBC Adapter
 *
 * Used when the target database does not match any built-in adapter,
 * or when the user wants to supply their own JDBC driver and URL.
 *
 * The user must provide via JDBCConnectionInfo::additionalProperties:
 *  - "driverClassName"  (comment) fully-qualified JDBC driver class
 *                         e.g. "org.h2.Driver"
 *  - "jdbcUrl"          (comment) complete JDBC URL including all parameters
 *                         e.g. "jdbc:h2:file:/data/test;MODE=MySQL"
 *
 * Alternatively, set JDBCConnectionInfo::jdbcUrl and JDBCConnectionInfo::driverClassName
 * directly if those fields are present.
 *
 * SQL dialect handling:
 *  - No DB-specific SQL wrapping (LIMIT / OFFSET / quote char are configurable)
 *  - Defaults: LIMIT clause, " identifier quote, SELECT 1 validation
 *  - User can override via additionalProperties:
 *      "limitClause", "identifierQuoteChar", "validationQuery"
 */
class JDBC_EXPORT JDBCGenericAdapter : public JDBCDatabaseAdapter {
public:
    JDBCGenericAdapter();
    virtual ~JDBCGenericAdapter() = default;

    JDBCResult prepareAdapterConfig(const JDBCConnectionInfo& connectionInfo,
                                  JDBCAdapterConfig& config) const override;
    JDBCResult convertResultSetTypes(const std::vector<JDBCColumnInfo>& columns,
                                   const std::vector<std::string>& rawValues,
                                   std::vector<JDBCColumnValue>& convertedValues) const override;

    // (comment)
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
};

#ifdef _WIN32
#pragma warning(pop)
#endif
