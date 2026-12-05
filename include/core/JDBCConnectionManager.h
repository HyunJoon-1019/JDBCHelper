/**
 * @file JDBCConnectionManager.h
 * @brief Connection manager header
 */

#pragma once

#ifndef JDBCCONNECTIONMANAGER_H
#define JDBCCONNECTIONMANAGER_H

#include "common/JDBCDefines.h"
#include "common/JDBCStructs.h"
#include <map>
#include <mutex>

class JDBCConnectionManager {
public:
    static JDBCConnectionManager& getInstance();
    
    JDBCResult Initialize();
    void Cleanup();
    
    JDBCConnectionHandle CreateConnection(const JDBCConnectionInfo& connInfo, JDBCErrorInfo& errorInfo);
    JDBCBool CloseConnection(JDBCConnectionHandle handle, JDBCErrorInfo& errorInfo);
    JDBCBool IsValidConnection(JDBCConnectionHandle handle);
    JDBCInt32 GetActiveConnectionCount();

private:
    JDBCConnectionManager();
    ~JDBCConnectionManager();
    JDBCConnectionManager(const JDBCConnectionManager&) = delete;
    JDBCConnectionManager& operator=(const JDBCConnectionManager&) = delete;
    
    bool m_initialized;
    mutable std::mutex m_mutex;  // H-03: Thread safety for m_connections
    std::map<JDBCConnectionHandle, JDBCConnectionInfo> m_connections;
};

#endif // JDBCCONNECTIONMANAGER_H