#pragma once

#ifdef _WIN32
// Suppress C4251: needs to have dll-interface warning for STL containers
#pragma warning(push)
#pragma warning(disable: 4251)
#endif

#include "adapter/JDBCDatabaseAdapter.h"
#include <unordered_map>

/**
 * SQLite Database Adapter
 * Handles SQLite-specific features including JSON support (3.38.0+)
 * SQLite is a file-based embedded database with no network layer
 */
class JDBC_EXPORT JDBCSQLiteAdapter : public JDBCDatabaseAdapter {
public:
    JDBCSQLiteAdapter();
    virtual ~JDBCSQLiteAdapter() = default;

    // Core methods from base class
    JDBCResult prepareAdapterConfig(const JDBCConnectionInfo& connectionInfo,
                                 JDBCAdapterConfig& config) const override;
    JDBCResult convertResultSetTypes(const std::vector<JDBCColumnInfo>& columns,
                                  const std::vector<std::string>& rawValues,
                                  std::vector<JDBCColumnValue>& convertedValues) const override;

    // SQLite-specific type handlers
    JDBCResult convertSQLiteType(int sqlType, const std::string& typeName,
                              const std::string& rawValue, JDBCColumnValue& result) const;
    JDBCResult handleJSONType(const std::string& value, JDBCColumnValue& result) const;

    // Connection URL building
    std::string buildConnectionURL(const JDBCConnectionInfo& connectionInfo) const;
    JDBCResult buildConnectionProperties(const JDBCConnectionInfo& connectionInfo,
                                      std::map<std::string, std::string>& properties) const;

private:
    // SQLite specific types (SQLite has dynamic typing, these are affinity types)
    enum SQLiteTypes {
        SQLITE_INTEGER = 1,
        SQLITE_REAL = 2,
        SQLITE_TEXT = 3,
        SQLITE_BLOB = 4,
        SQLITE_NULL = 5
    };

    // Type mapping cache
    mutable std::unordered_map<std::string, int> m_typeMapping;

    void initializeTypeMapping() const;
    int getSQLiteTypeCode(const std::string& typeName) const;
    bool isSupportedSQLiteVersion(const std::string& version) const;
    std::string formatSQLiteVersion(int major, int minor, int patch) const;
};

#ifdef _WIN32
#pragma warning(pop)
#endif
