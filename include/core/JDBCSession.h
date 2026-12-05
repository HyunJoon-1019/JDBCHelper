#pragma once

/**
 * @file JDBCSession.h
 * @brief JDBC session header
 */

#ifndef JDBCSESSION_H
#define JDBCSESSION_H

#include "common/JDBCDefines.h"
#include "common/JDBCStructs.h"

class JDBCSession {
public:
    explicit JDBCSession(const JDBCConnectionInfo& connInfo);
    ~JDBCSession();

    JDBCResult Connect(JDBCErrorInfo& errorInfo);
    JDBCResult Disconnect();
    JDBCBool IsConnected() const;
    JDBCSessionHandle GetSessionHandle() const;
    JDBCResult TestConnection(JDBCErrorInfo& errorInfo);

    // Parameter management
    JDBCVariant* GetParameterArray() { return m_parameters; }
    void ClearParameters();

    // Connection state management
    void SetConnected(bool connected) { m_connected = connected; }

private:
    JDBCConnectionInfo m_connectionInfo;
    bool m_connected;
    JDBCSessionHandle m_sessionHandle;
    JDBCVariant m_parameters[256];  // Internal parameter array
};

#endif // JDBCSESSION_H