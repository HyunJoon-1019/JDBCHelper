#pragma once

#ifdef _WIN32
// Suppress C4251: needs to have dll-interface warning for STL containers
#pragma warning(push)
#pragma warning(disable: 4251)
#endif

#include "adapter/JDBCDatabaseAdapter.h"
#include <unordered_map>


/**
 * Altibase Database Adapter
 * Handles Altibase-specific features including QUEUE, GEOMETRY, LOB locators, etc.
 * Supports Altibase HDB (Hybrid Database) features
 */
class JDBC_EXPORT JDBCAltibaseAdapter : public JDBCDatabaseAdapter {
public:
    JDBCAltibaseAdapter();
    virtual ~JDBCAltibaseAdapter() = default;

    // Core methods from base class
    JDBCResult prepareAdapterConfig(const JDBCConnectionInfo& connectionInfo, 
                                 JDBCAdapterConfig& config) const override;
    JDBCResult convertResultSetTypes(const std::vector<JDBCColumnInfo>& columns,
                                  const std::vector<std::string>& rawValues,
                                  std::vector<JDBCColumnValue>& convertedValues) const override;

    // Altibase-specific type handlers
    JDBCResult convertAltibaseType(int sqlType, const std::string& typeName,
                                const std::string& rawValue, JDBCColumnValue& result) const;
    JDBCResult handleQueueType(const std::string& value, JDBCColumnValue& result) const;
    JDBCResult handleGeometryType(const std::string& value, JDBCColumnValue& result) const;
    JDBCResult handleLobLocatorType(const std::string& value, JDBCColumnValue& result) const;
    JDBCResult handleNibbleType(const std::string& value, JDBCColumnValue& result) const;
    JDBCResult handleBitType(const std::string& value, JDBCColumnValue& result) const;
    JDBCResult handleByteType(const std::string& value, JDBCColumnValue& result) const;
    JDBCResult parseAltibaseGeometry(const std::string& geomStr, std::map<std::string, std::string>& properties) const;

    // Connection URL building
    std::string buildConnectionURL(const JDBCConnectionInfo& connectionInfo) const;
    JDBCResult buildConnectionProperties(const JDBCConnectionInfo& connectionInfo,
                                      std::map<std::string, std::string>& properties) const;

private:
    enum AltibaseTypes {
        ALTIBASE_QUEUE = 6001,
        ALTIBASE_GEOMETRY = 6002,
        ALTIBASE_LOB_LOCATOR = 6003,
        ALTIBASE_NIBBLE = 6004,
        ALTIBASE_BIT = 6005,
        ALTIBASE_VARBIT = 6006,
        ALTIBASE_BYTE = 6007,
        ALTIBASE_VARBYTE = 6008
    };

    mutable std::unordered_map<std::string, int> m_typeMapping;
    void initializeTypeMapping() const;
};


#ifdef _WIN32
#pragma warning(pop)
#endif