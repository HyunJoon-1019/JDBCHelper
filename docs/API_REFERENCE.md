# JDBCHelper API Reference

> **버전**: 1.0.0 | **최종 업데이트**: 2026-05-11  
> **총 API 함수**: 254개 | **모듈**: 9개

---

## 1. Core API (47개) — `JDBCHelper_API.h`

### JVM 관리

| 함수 | 반환 | 설명 |
|------|------|------|
| `JDBC_InitializeJVM` | `JDBCBool` | JVM 초기화 (번들 JRE 경로 지정) |
| `JDBC_DestroyJVM` | `JDBCBool` | JVM 종료 |
| `JDBC_GetLibraryVersion` | `const JDBCChar*` | 라이브러리 버전 문자열 (정적, free 불필요) |

### 연결 관리

| 함수 | 반환 | 설명 |
|------|------|------|
| `JDBC_CreateConnection` | `JDBCBool` | DB 연결 생성, 세션 핸들 반환 |
| `JDBC_CloseSession` | `JDBCBool` | 세션 종료 (핸들 맵, GlobalRef 자동 정리) |
| `JDBC_GetDatabaseMetadata` | `JDBCResultSetHandle` | DB 메타데이터 ResultSet 반환 |

### Statement 생성

| 함수 | 반환 | 설명 |
|------|------|------|
| `JDBC_CreateStatement` | `JDBCBool` | Statement 생성 |
| `JDBC_CreatePreparedStatement` | `JDBCBool` | PreparedStatement 생성 |
| `JDBC_CreateCallableStatement` | `JDBCBool` | CallableStatement 생성 |
| `JDBC_CloseStatement` | `JDBCBool` | Statement 닫기 |
| `JDBC_ClosePreparedStatement` | `JDBCBool` | PreparedStatement 닫기 |

### 세션 파라미터

| 함수 | 반환 | 설명 |
|------|------|------|
| `JDBC_SetSessionParameterAutoInt` | `JDBCBool` | 세션 파라미터 정수 설정 |
| `JDBC_SetSessionParameterAutoString` | `JDBCBool` | 세션 파라미터 문자열 설정 |
| `JDBC_SetSessionParameterAutoBlob` | `JDBCBool` | 세션 파라미터 BLOB 설정 |

### Adapter/페이지네이션

| 함수 | 반환 | 설명 |
|------|------|------|
| `JDBC_CreateAdapter` | `JDBCBool` | DB Adapter 생성 |
| `JDBC_DestroyAdapter` | `JDBCBool` | Adapter 해제 |
| `JDBC_ConfigureResultSetForPagination` | `JDBCBool` | ResultSet 페이지네이션 설정 |
| `JDBC_CreateStreamingHandler` | `JDBCBool` | 스트리밍 핸들러 생성 |
| `JDBC_ProcessStreamingChunk` | `JDBCInt32` | 스트리밍 청크 처리 |
| `JDBC_GetFetchSizeRecommendations` | `JDBCChar*` | Fetch 크기 추천 (caller가 `free()`) |
| `JDBC_CheckOffsetSupport` | `JDBCBool` | OFFSET 지원 여부 확인 |

### 리소스 추적

| 함수 | 반환 | 설명 |
|------|------|------|
| `JDBC_GetOpenStatementCount` | `JDBCInt32` | 열린 Statement 수 |
| `JDBC_GetOpenResultSetCount` | `JDBCInt32` | 열린 ResultSet 수 |
| `JDBC_GetOpenStatementHandles` | `JDBCBool` | Statement 핸들 배열 반환 |
| `JDBC_GetOpenResultSetHandles` | `JDBCBool` | ResultSet 핸들 배열 반환 |
| `JDBC_HasUnclosedResources` | `JDBCBool` | 미닫힌 리소스 존재 여부 |
| `JDBC_GetSessionResourceStatus` | `const JDBCChar*` | 리소스 상태 문자열 (caller가 `free()`) |

---

## 2. ResultSet API (52개) — `JDBCHelper_ResultSet_API.h`

### 커서 네비게이션

| 함수 | 설명 |
|------|------|
| `JDBC_ResultSetNext` | 다음 행 |
| `JDBC_ResultSetFirst` | 첫 행 |
| `JDBC_ResultSetLast` | 마지막 행 |
| `JDBC_ResultSetPrevious` | 이전 행 |
| `JDBC_ResultSetBeforeFirst` | 첫 행 이전 |
| `JDBC_ResultSetAfterLast` | 마지막 행 이후 |
| `JDBC_ResultSetAbsolute` | 절대 위치 (1-based) |
| `JDBC_ResultSetRelative` | 상대 이동 |
| `JDBC_ResultSetIsBeforeFirst` | 첫 행 이전인지 |
| `JDBC_ResultSetIsAfterLast` | 마지막 이후인지 |
| `JDBC_ResultSetIsEmpty` | 빈 결과인지 |
| `JDBC_ResultSetIsFirst` | 첫 행인지 |
| `JDBC_ResultSetIsLast` | 마지막 행인지 |
| `JDBC_ResultSetGetRow` | 현재 행 번호 |

### 데이터 조회 (인덱스)

| 함수 | 반환 타입 | 설명 |
|------|----------|------|
| `JDBC_GetString` | 문자열 | VARCHAR, CHAR 등 |
| `JDBC_GetInt` | JDBCInt32 | INTEGER |
| `JDBC_GetLong` | JDBCInt64 | BIGINT |
| `JDBC_GetDouble` | double | DOUBLE, DECIMAL |
| `JDBC_GetFloat` | float | FLOAT, REAL |
| `JDBC_GetBool` | JDBCBool | BOOLEAN |
| `JDBC_GetTimestamp` | JDBCTimestamp | TIMESTAMP, DATE |
| `JDBC_GetBlob` | JDBCByte* | BLOB, BINARY |
| `JDBC_GetStringAuto` | 문자열 | 모든 타입 → 문자열 자동 변환 |
| `JDBC_IsNull` | JDBCBool | NULL 여부 |

### 데이터 조회 (이름)

`JDBC_GetStringByName`, `JDBC_GetIntByName`, `JDBC_GetLongByName`, `JDBC_GetDoubleByName`, `JDBC_GetFloatByName`, `JDBC_GetBoolByName`, `JDBC_IsNullByName`, `JDBC_GetStringAutoByName`, `JDBC_GetTimestampByName`, `JDBC_GetBlobByName`

### 메타데이터

| 함수 | 설명 |
|------|------|
| `JDBC_GetColumnCount` | 컬럼 수 |
| `JDBC_GetColumnName` | 컬럼 이름 |
| `JDBC_GetColumnType` | 컬럼 타입 정보 |
| `JDBC_GetColumnInfo` | 상세 컬럼 정보 (JDBCColumnInfo) |
| `JDBC_IsNumericColumn` | 숫자형 컬럼 여부 |
| `JDBC_GetStringLength` | 문자열 바이트 길이 (버퍼 사전 할당용) |
| `JDBC_GetBlobSize` | BLOB 크기 |
| `JDBC_CloseResultSet` | ResultSet 닫기 |

---

## 3. Statement API (19개) — `JDBCHelper_Statement_API.h`

| 함수 | 반환 | 설명 |
|------|------|------|
| `JDBC_ExecuteQuery` | `JDBCResultSetHandle` | SELECT 실행 |
| `JDBC_ExecuteUpdate` | `JDBCInt32` | INSERT/UPDATE/DELETE (영향 행 수) |
| `JDBC_Execute` | `JDBCBool` | 범용 SQL 실행 |
| `JDBC_ExecuteDDL` | `JDBCBool` | CREATE/ALTER/DROP |
| `JDBC_ExecutePLSQL` | `JDBCBool` | Oracle PL/SQL 블록 |
| `JDBC_ExecuteTSQL` | `JDBCBool` | SQL Server T-SQL 배치 |
| `JDBC_ExecuteBulkInsert` | `JDBCInt32` | 대량 INSERT |
| `JDBC_ExecuteMultipleResults` | `JDBCInt32` | 다중 결과셋 |
| `JDBC_ExecuteDatabaseFunction` | `JDBCBool` | DB 고유 함수 실행 |
| `JDBC_BeginTransaction` | `JDBCBool` | 트랜잭션 시작 |
| `JDBC_Commit` | `JDBCBool` | 커밋 |
| `JDBC_Rollback` | `JDBCBool` | 롤백 |
| `JDBC_SetAutoCommit` | `JDBCBool` | 자동 커밋 설정 |
| `JDBC_AddBatch` | `JDBCBool` | 배치에 SQL 추가 |
| `JDBC_ExecuteBatch` | `JDBCInt32` | 배치 실행 |
| `JDBC_ClearBatch` | `JDBCBool` | 배치 초기화 |
| `JDBC_GetDatabaseMetadata` | `JDBCResultSetHandle` | 메타데이터 |
| `JDBC_SetDatabaseProperty` | `JDBCBool` | DB 속성 설정 |
| `JDBC_GetDatabaseProperty` | `JDBCBool` | DB 속성 조회 |

---

## 4. Callable API (37개) — `JDBCHelper_Callable_API.h`

Stored Procedure/Function 호출 전용.

**파라미터 설정**: `JDBC_SetCallableParameterString`, `Int`, `Long`, `Double`, `Float`, `Bool`, `Date`, `Timestamp`, `Blob`, `Null` 등

**OUT 파라미터**: `JDBC_RegisterOutParameter`로 등록 후 `JDBC_GetCallableString`, `Int`, `Long`, `Double` 등으로 조회

---

## 5. Prepared API (16개) — `JDBCHelper_Prepared_API.h`

PreparedStatement 파라미터 바인딩 및 실행.

**바인딩**: `JDBC_SetPreparedString`, `Int`, `Long`, `Double`, `Timestamp`, `Blob`, `Null` 등

**실행**: `JDBC_ExecutePreparedQuery`, `JDBC_ExecutePreparedUpdate`, `JDBC_ExecuteBatchPrepared`

---

## 6. Parameter API (32개) — `JDBCHelper_Parameter_API.h`

세션 레벨 파라미터 관리. `JDBC_SetParameterAutoInt`, `String`, `Long`, `Double`, `Timestamp`, `Blob` 등 타입별 설정.

---

## 7. Utility API (14개) — `JDBCHelper_Utility_API.h`

| 함수 | 설명 |
|------|------|
| `JDBC_SetLogLevel` / `JDBC_GetLogLevel` | 로그 레벨 설정/조회 |
| `JDBC_LogInfo` / `JDBC_LogError` / `JDBC_LogDebug` / `JDBC_LogWarning` | 레벨별 로깅 |
| `JDBC_LogMessage` | 사용자 정의 레벨 로깅 |
| `JDBC_Trim` / `JDBC_TrimLeft` / `JDBC_TrimRight` | 문자열 공백 제거 |
| `JDBC_ParseDate` / `JDBC_ParseTime` / `JDBC_ParseTimestamp` | 날짜/시간 파싱 |
| `JDBC_FreeVariant` | JDBCVariant 메모리 해제 |

---

## 8. MongoDB API (30개) — `JDBCMongoDB_API.h`

### 모니터링

`JDBC_Mongo_GetConnectionStatus`, `GetServerStatus`, `GetCurrentOperations`, `GetLongRunningOperations`, `GetWaitingForLockOperations`, `GetWaitEventSummary`, `GetSessionCount`, `GetSessionsByUser`, `GetReplicaSetStatus`, `GetProcessInfo`, `GetPerformanceInfo`

### 세션/작업 관리

`JDBC_Mongo_KillOperation`, `JDBC_Mongo_KillSession`, `JDBC_Mongo_KillSessionsByUser`

### 문서 검증

`JDBC_ValidateMongoDocumentEx`, `JDBC_ValidateMongoDocumentStrict`, `JDBC_ValidateMongoDocumentStrictEx`, `JDBC_ValidateMongoDocumentAllErrors`, `JDBC_FreeMongoValidationErrors`

### 쿼리 옵션

`JDBC_SetMongoQuerySort`, `JDBC_SetMongoQueryProjection`, `JDBC_SetMongoQueryLimit`, `JDBC_SetMongoQuerySkip`, `JDBC_ClearMongoQueryOptions`, `JDBC_GetSupportedMongoExtendedJsonTypes`
