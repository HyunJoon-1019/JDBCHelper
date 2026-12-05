#pragma once

/**
 * @file JDBCVerticaAdapter.h
 * @brief HPE Vertica database adapter interface
 * Provides connectivity to HPE Vertica Analytics Platform
 */

#include "adapter/JDBCDatabaseAdapter.h"
#include "common/JDBCStructs.h"
#include "common/JDBCEnums.h"

/**
 * HPE Vertica Database Adapter
 *
 * Supports HPE Vertica Analytics Platform features:
 * - Columnar storage optimization
 * - Massively parallel processing (MPP)
 * - Advanced analytics functions
 * - Complex data types
 * - Projection-based storage
 */
class JDBC_EXPORT JDBCVerticaAdapter : public JDBCDatabaseAdapter {
public:
    JDBCVerticaAdapter();
    virtual ~JDBCVerticaAdapter() = default;

    // Main configuration method
    virtual JDBCResult prepareAdapterConfig(const JDBCConnectionInfo& connectionInfo,
                                         JDBCAdapterConfig& config) const override;

    // Result set type conversion
    virtual JDBCResult convertResultSetTypes(const std::vector<JDBCColumnInfo>& columns,
                                          const std::vector<std::string>& rawValues,
                                          std::vector<JDBCColumnValue>& convertedValues) const override;

    // Database-specific helper methods
    JDBCDatabaseType getDatabaseType() const;
    const char* getDriverClassName() const;
    int getDefaultPort() const;
    std::string buildConnectionURL(const JDBCConnectionInfo& connectionInfo) const;
    std::map<std::string, std::string> buildConnectionProperties(const JDBCConnectionInfo& connectionInfo) const;
    JDBCResult validateConnectionInfo(const JDBCConnectionInfo& connectionInfo) const;
    const char* getValidationQuery() const;
    std::string escapeIdentifier(const std::string& identifier) const;
    std::string escapeLiteral(const std::string& literal) const;
    std::string getLimitClause(int limit, int offset) const;
    const char* getCurrentTimestampFunction() const;
    bool supportsAdvancedTypes() const;
    bool supportsArrayTypes() const;
    bool supportsJSONType() const;
    bool supportsXMLType() const;
    std::vector<std::string> getSupportedAdvancedTypes() const;

    // Type-specific handlers for Vertica data types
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
};