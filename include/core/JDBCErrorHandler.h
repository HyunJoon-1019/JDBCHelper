#pragma once

#include <string>
#include <mutex>
#include <chrono>
#include "common/JDBCDefines.h"
#include "common/JDBCEnums.h"
#include "common/JDBCStructs.h"

class JDBCErrorHandler {
public:
    JDBCErrorHandler();
    ~JDBCErrorHandler();

    // Error setting methods
    void SetError(JDBCResult errorCode, const JDBCChar* errorMessage);
    void SetError(JDBCResult errorCode, const JDBCChar* errorMessage, const JDBCChar* sqlState);
    void SetError(JDBCResult errorCode, const JDBCChar* errorMessage, const JDBCChar* sqlState, JDBCInt32 nativeErrorCode);
    void SetErrorFromException(JDBCResult errorCode, const std::string& exceptionMessage);
    
    // Error retrieval
    JDBCResult GetLastError(JDBCErrorInfo* errorInfo);
    JDBCResult GetErrorCode() const { return m_lastError.errorCode; }
    const JDBCChar* GetErrorMessage() const { return m_lastError.errorMessage; }
    const JDBCChar* GetSQLState() const { return m_lastError.sqlState; }
    
    // Error status
    bool HasError() const { return m_lastError.errorCode != JDBC_SUCCESS; }
    void ClearError();
    
    // Static utility methods
    static JDBCResult GetErrorMessage(JDBCResult resultCode, JDBCChar* errorMessage, JDBCSize bufferSize);
    static const JDBCChar* GetResultCodeName(JDBCResult resultCode);
    static const JDBCChar* GetErrorCategory(JDBCResult resultCode);
    
    // Connection ID management
    void SetConnectionId(const JDBCChar* connectionId);
    const JDBCChar* GetConnectionId() const { return m_lastError.connectionId; }

private:
    void InitializeError();
    void CopyString(JDBCChar* dest, const JDBCChar* src, JDBCSize maxLength);
    std::string ConvertToWVString(const std::string& str);

private:
    mutable std::mutex m_mutex;
    JDBCErrorInfo m_lastError;
    
    struct ErrorCodeInfo {
        JDBCResult code;
        const JDBCChar* name;
        const JDBCChar* defaultMessage;
        const JDBCChar* category;
    };
    
    static const ErrorCodeInfo ERROR_CODE_TABLE[];
    static const JDBCSize ERROR_CODE_COUNT;
};