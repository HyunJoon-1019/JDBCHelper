#pragma once

#ifdef _WIN32
// Suppress C4251: needs to have dll-interface warning for STL containers
#pragma warning(push)
#pragma warning(disable: 4251)
#endif

#include "adapter/JDBCDatabaseAdapter.h"
#include <unordered_map>


class JDBC_EXPORT JDBCCubridAdapter : public JDBCDatabaseAdapter {
public:
    JDBCCubridAdapter();
    virtual ~JDBCCubridAdapter() = default;

    JDBCResult prepareAdapterConfig(const JDBCConnectionInfo& connectionInfo, 
                                 JDBCAdapterConfig& config) const override;
    JDBCResult convertResultSetTypes(const std::vector<JDBCColumnInfo>& columns,
                                  const std::vector<std::string>& rawValues,
                                  std::vector<JDBCColumnValue>& convertedValues) const override;

    JDBCResult convertCubridType(int sqlType, const std::string& typeName, 
                              const std::string& rawValue, JDBCColumnValue& result) const;
    JDBCResult handleSetType(const std::string& value, JDBCColumnValue& result) const;
    JDBCResult handleMultisetType(const std::string& value, JDBCColumnValue& result) const;
    JDBCResult handleSequenceType(const std::string& value, JDBCColumnValue& result) const;

    std::string buildConnectionURL(const JDBCConnectionInfo& connectionInfo) const;
    JDBCResult buildConnectionProperties(const JDBCConnectionInfo& connectionInfo,
                                      std::map<std::string, std::string>& properties) const;

private:
    enum CubridTypes {
        CUBRID_SET = 3001,
        CUBRID_MULTISET = 3002,
        CUBRID_SEQUENCE = 3003,
        CUBRID_OBJECT = 3004
    };

    mutable std::unordered_map<std::string, int> m_typeMapping;
    void initializeTypeMapping() const;
};


#ifdef _WIN32
#pragma warning(pop)
#endif