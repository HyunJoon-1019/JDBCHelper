#pragma once

#ifdef _WIN32
// Suppress C4251: needs to have dll-interface warning for STL containers
#pragma warning(push)
#pragma warning(disable: 4251)
#endif

#include "adapter/JDBCDatabaseAdapter.h"
#include <unordered_map>


/**
 * Sybase IQ (SAP IQ) Database Adapter
 * Supports Sybase IQ/SAP IQ 15.x, 16.x versions
 * Handles columnar database features, advanced analytics, and IQ-specific data types
 */
class JDBC_EXPORT JDBCSybaseIQAdapter : public JDBCDatabaseAdapter {
public:
    JDBCSybaseIQAdapter();
    virtual ~JDBCSybaseIQAdapter() = default;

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

    // Sybase IQ-specific type handlers
    JDBCResult convertSybaseIQType(int sqlType, const std::string& typeName, 
                                const std::string& rawValue, JDBCColumnValue& result) const;
    JDBCResult handleBigintType(const std::string& value, JDBCColumnValue& result) const;
    JDBCResult handleUnsignedBigintType(const std::string& value, JDBCColumnValue& result) const;
    JDBCResult handleUnsignedIntType(const std::string& value, JDBCColumnValue& result) const;
    JDBCResult handleUnsignedSmallintType(const std::string& value, JDBCColumnValue& result) const;
    JDBCResult handleStringType(const std::string& value, JDBCColumnValue& result) const;
    JDBCResult handleBinaryType(const std::string& value, JDBCColumnValue& result) const;

    // Connection URL building
    std::string buildConnectionURL(const JDBCConnectionInfo& connectionInfo) const;
    JDBCResult buildConnectionProperties(const JDBCConnectionInfo& connectionInfo,
                                      std::map<std::string, std::string>& properties) const;

    // Sybase IQ-specific features
    JDBCResult handleAnalyticsFunction(const std::string& functionName, 
                                    const std::vector<std::string>& parameters) const;
    JDBCResult buildTopQuery(const std::string& baseQuery, int limit,
                          std::string& topQuery) const;
    JDBCResult buildAnalyticsQuery(const std::string& baseQuery, 
                                const std::string& partitionBy,
                                const std::string& orderBy) const;

private:
    enum SybaseIQTypes {
        IQ_BIGINT = -5,
        IQ_UNSIGNED_BIGINT = -201,
        IQ_UNSIGNED_INT = 4,
        IQ_UNSIGNED_SMALLINT = 5,
        IQ_STRING = 12,
        IQ_BINARY = -2
    };

    mutable std::unordered_map<std::string, int> m_typeMapping;
    void initializeTypeMapping() const;
    
    // Sybase IQ specific helpers
    std::string formatIQDateTime(const std::string& datetime) const;
    std::string formatIQNumeric(const std::string& numeric) const;
    std::string escapeIQIdentifier(const std::string& identifier) const;
    
    // Analytics functions support
    bool isAnalyticsFunction(const std::string& functionName) const;
    std::vector<std::string> getAnalyticsFunctions() const;
};


#ifdef _WIN32
#pragma warning(pop)
#endif