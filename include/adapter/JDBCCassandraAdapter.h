#pragma once

#ifdef _WIN32
// Suppress C4251: needs to have dll-interface warning for STL containers
#pragma warning(push)
#pragma warning(disable: 4251)
#endif

#include "adapter/JDBCDatabaseAdapter.h"


class JDBC_EXPORT JDBCCassandraAdapter : public JDBCDatabaseAdapter {
public:
    JDBCCassandraAdapter();
    virtual ~JDBCCassandraAdapter() = default;

    JDBCResult prepareAdapterConfig(const JDBCConnectionInfo& connectionInfo, 
                                 JDBCAdapterConfig& config) const override;
    JDBCResult convertResultSetTypes(const std::vector<JDBCColumnInfo>& columns,
                                  const std::vector<std::string>& rawValues,
                                  std::vector<JDBCColumnValue>& convertedValues) const override;

    JDBCResult handleUUIDType(const std::string& value, JDBCColumnValue& result) const;
    JDBCResult handleSetType(const std::string& value, JDBCColumnValue& result) const;
    JDBCResult handleListType(const std::string& value, JDBCColumnValue& result) const;
    JDBCResult handleMapType(const std::string& value, JDBCColumnValue& result) const;

    std::string buildConnectionURL(const JDBCConnectionInfo& connectionInfo) const;
    JDBCResult buildConnectionProperties(const JDBCConnectionInfo& connectionInfo,
                                      std::map<std::string, std::string>& properties) const;
};


#ifdef _WIN32
#pragma warning(pop)
#endif