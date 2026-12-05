#pragma once

/**
 * @file JDBCHelper_Lob_API.h
 * @brief LOB (Large Object) Streaming API declarations
 *
 * Provides incremental read access to BLOB and CLOB columns without
 * loading the entire value into memory at once.
 *
 * Usage pattern:
 *   1. Position ResultSet cursor on the target row (JDBC_ResultSetNext etc.)
 *   2. JDBC_OpenBlobStream / JDBC_OpenClobStream to open a streaming handle
 *   3. JDBC_ReadBlobChunk / JDBC_ReadClobChunk in a loop until bytesRead == 0
 *   4. JDBC_CloseBlobStream / JDBC_CloseClobStream to release resources
 *
 * IMPORTANT: Close the LOB stream BEFORE moving the ResultSet cursor.
 * Moving the cursor while a LOB stream is open may invalidate it
 * (behavior is driver-dependent).
 *
 * Existing JDBC_GetBlob / JDBC_GetBlobByName remain unchanged (full-read).
 * These streaming APIs are pure additions with zero side effects.
 */

#ifndef JDBC_JDBC_LOB_API_H
#define JDBC_JDBC_LOB_API_H

#include "../common/JDBCDefines.h"
#include "../common/JDBCStructs.h"
#include "../common/JDBCEnums.h"

#ifdef __cplusplus
extern "C" {
#endif

// ============================================================================
// BLOB Streaming APIs
// ============================================================================

/**
 * @brief Open a BLOB stream for incremental reading
 * @param resultSetHandle ResultSet handle (cursor must be on the target row)
 * @param columnIndex 1-based column index
 * @param errorInfo Error information structure
 * @return LOB stream handle on success, 0 on failure
 */
JDBC_EXPORT JDBCLobHandle JDBC_CALL JDBC_OpenBlobStream(JDBCResultSetHandle resultSetHandle,
                                                  JDBCInt32 columnIndex,
                                                  JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Read the next chunk from a BLOB stream
 * @param lobHandle LOB stream handle
 * @param buffer Output buffer to receive bytes
 * @param bufferSize Size of the output buffer in bytes
 * @param bytesRead [out] Actual number of bytes read (0 at end-of-stream)
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful (check bytesRead for end-of-stream), JDBC_FALSE on error
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_ReadBlobChunk(JDBCLobHandle lobHandle,
                                           JDBCByte* buffer,
                                           JDBCInt32 bufferSize,
                                           JDBCInt32* bytesRead,
                                           JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Close a BLOB stream and release associated resources
 * @param lobHandle LOB stream handle
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_CloseBlobStream(JDBCLobHandle lobHandle,
                                              JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

// ============================================================================
// CLOB Streaming APIs
// ============================================================================

/**
 * @brief Open a CLOB stream for incremental reading
 * @param resultSetHandle ResultSet handle (cursor must be on the target row)
 * @param columnIndex 1-based column index
 * @param errorInfo Error information structure
 * @return LOB stream handle on success, 0 on failure
 */
JDBC_EXPORT JDBCLobHandle JDBC_CALL JDBC_OpenClobStream(JDBCResultSetHandle resultSetHandle,
                                                  JDBCInt32 columnIndex,
                                                  JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Read the next chunk from a CLOB stream as UTF-8 string
 * @param lobHandle LOB stream handle
 * @param buffer Output buffer to receive UTF-8 characters
 * @param bufferSize Size of the output buffer in bytes
 * @param charsRead [out] Actual number of characters read (0 at end-of-stream)
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful (check charsRead for end-of-stream), JDBC_FALSE on error
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_ReadClobChunk(JDBCLobHandle lobHandle,
                                            JDBCChar* buffer,
                                            JDBCInt32 bufferSize,
                                            JDBCInt32* charsRead,
                                            JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

/**
 * @brief Close a CLOB stream and release associated resources
 * @param lobHandle LOB stream handle
 * @param errorInfo Error information structure
 * @return JDBC_TRUE if successful, JDBC_FALSE on failure
 */
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_CloseClobStream(JDBCLobHandle lobHandle,
                                              JDBCErrorInfo* errorInfo) JDBC_NOTHROW;

#ifdef __cplusplus
}
#endif

#endif // JDBC_JDBC_LOB_API_H
