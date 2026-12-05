#pragma once

#ifdef _WIN32
// Suppress C4251: needs to have dll-interface warning for STL containers
#pragma warning(push)
#pragma warning(disable: 4251)
#endif

#include "adapter/JDBCDatabaseAdapter.h"


class JDBC_EXPORT JDBCSUNDBAdapter : public JDBCDatabaseAdapter {
public:
    JDBCSUNDBAdapter();
    virtual ~JDBCSUNDBAdapter() = default;

    JDBCResult prepareAdapterConfig(const JDBCConnectionInfo& connectionInfo, 
                                 JDBCAdapterConfig& config) const override;
    JDBCResult convertResultSetTypes(const std::vector<JDBCColumnInfo>& columns,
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
};


#ifdef _WIN32
#pragma warning(pop)
#endif