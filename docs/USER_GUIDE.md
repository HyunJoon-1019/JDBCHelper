# JDBCHelper 사용자 가이드

> **버전**: 1.0.0 | **최종 업데이트**: 2026-05-11

---

## 1. 라이브러리 소개

JDBCHelper는 C/C++ 애플리케이션에서 JDBC를 통해 26종 데이터베이스에 접속할 수 있게 하는 네이티브 라이브러리입니다. JDK 21이 내장 배포되어 별도 Java 설치 없이 사용 가능합니다.

### 1.1 주요 기능

- 26종 데이터베이스 통합 접속 (Oracle, MySQL, PostgreSQL, SQL Server, MongoDB 등)
- Statement, PreparedStatement, CallableStatement 지원
- 배치 처리 (Batch Processing)
- 트랜잭션 관리 (Commit, Rollback, AutoCommit)
- ResultSet 데이터 조회 및 커서 네비게이션
- MongoDB 전용 CRUD/모니터링 API (30개 함수)
- Adapter 패턴 기반 페이지네이션/스트리밍
- 리소스 추적 (미닫힌 Statement/ResultSet 감지)
- 로깅/유틸리티 (LogBack 기반)

### 1.2 헤더 파일

```c
#include "JDBCHelper_API.h"
// 이 헤더 하나만 include하면 모든 API(254개 함수) 사용 가능
// 내부적으로 하위 7개 모듈 헤더를 자동 포함
```

---

## 2. 기본 타입 및 상수

### 2.1 기본 타입

| 타입 | C 정의 | 용도 |
|------|--------|------|
| `JDBCBool` | `int` | 논리값 (`JDBC_TRUE=1`, `JDBC_FALSE=0`) |
| `JDBCChar` | `char` | 문자/문자열 |
| `JDBCByte` | `unsigned char` | 바이너리 데이터 |
| `JDBCInt8` | `int8_t` | 8비트 정수 |
| `JDBCInt16` | `int16_t` | 16비트 정수 |
| `JDBCInt32` | `int32_t` | 32비트 정수 |
| `JDBCInt64` | `int64_t` | 64비트 정수 |

### 2.2 핸들 타입 (모두 `JDBCInt64`)

| 핸들 | 용도 |
|------|------|
| `JDBCSessionHandle` | 세션 식별 |
| `JDBCStatementHandle` | Statement 식별 |
| `JDBCResultSetHandle` | ResultSet 식별 |
| `JDBCCallableHandle` | CallableStatement 식별 |
| `JDBCAdapterHandle` | Adapter 식별 |
| `JDBCPaginationCursorHandle` | 페이지네이션 커서 |
| `JDBCStreamingHandlerHandle` | 스트리밍 핸들러 |

### 2.3 주요 상수

| 상수 | 값 | 용도 |
|------|-----|------|
| `JDBC_MAX_STRING_LENGTH` | 1024 | 일반 문자열 버퍼 |
| `JDBC_MAX_URL_LENGTH` | 2048 | JDBC URL |
| `JDBC_MAX_PATH_LENGTH` | 512 | 파일 경로 |
| `JDBC_MAX_ERROR_MESSAGE_LENGTH` | 1024 | 에러 메시지 |
| `JDBC_MAX_SQL_LENGTH` | 8192 | SQL 문 |
| `JDBC_MAX_COLUMN_NAME_LENGTH` | 256 | 컬럼 이름 |
| `JDBC_MAX_ADDITIONAL_PROPERTIES` | 32 | 추가 연결 속성 수 |
| `JDBC_DEFAULT_CONNECTION_TIMEOUT` | 30 | 기본 연결 타임아웃(초) |
| `JDBC_DEFAULT_QUERY_TIMEOUT` | 300 | 기본 쿼리 타임아웃(초) |
| `JDBC_DEFAULT_FETCH_SIZE` | 100 | 기본 fetch 크기 |

---

## 3. 빠른 시작

### 3.1 기본 사용 흐름

```c
#include "JDBCHelper_API.h"

int main() {
    JDBCErrorInfo err = {0};

    // 1. JVM 초기화
    JDBC_InitializeJVM("./jre", NULL);

    // 2. 연결 정보 설정
    JDBCConnectionInfo connInfo = {0};
    connInfo.databaseType = JDBC_DB_ORACLE;  // 또는 JDBC_DB_MYSQL, JDBC_DB_POSTGRESQL 등
    strcpy(connInfo.host, "localhost");
    connInfo.port = 1521;
    strcpy(connInfo.database, "ORCL");
    strcpy(connInfo.username, "user");
    strcpy(connInfo.password, "pass");
    connInfo.autoCommit = JDBC_TRUE;

    // 3. 연결
    JDBCSessionHandle session = 0;
    JDBC_CreateConnection(&connInfo, &session, &err);

    // 4. Statement 생성 및 실행
    JDBCStatementHandle stmt = 0;
    JDBC_CreateStatement(session, &stmt, &err);

    JDBCResultSetHandle rs = 0;
    JDBC_Execute(stmt, "SELECT empno, ename FROM emp", &rs, &err);

    // 5. 결과 조회
    while (JDBC_ResultSetNext(rs, &err)) {
        JDBCInt32 empno = 0;
        JDBC_GetInt(rs, 1, &empno, &err);

        JDBCChar name[256] = {0};
        JDBC_GetString(rs, 2, name, sizeof(name), &err);

        printf("EmpNo: %d, Name: %s\n", empno, name);
    }

    // 6. 정리
    JDBC_CloseResultSet(rs, &err);
    JDBC_CloseStatement(stmt, &err);
    JDBC_CloseSession(session, &err);
    JDBC_DestroyJVM();
    return 0;
}
```

### 3.2 Generic JDBC 연결

```c
JDBCConnectionInfo connInfo = {0};
connInfo.databaseType = JDBC_DB_GENERIC;
strcpy(connInfo.jdbcUrl, "jdbc:custom://host:port/db");
strcpy(connInfo.driverClass, "com.custom.jdbc.Driver");
strcpy(connInfo.driverJarPath, "/path/to/custom-driver.jar");
```

---

## 4. 에러 처리

### 4.1 JDBCErrorInfo 구조체

```c
typedef struct {
    JDBCInt32  errorCode;                              // 에러 코드
    JDBCChar   errorMessage[JDBC_MAX_ERROR_MESSAGE_LENGTH]; // 에러 메시지
    JDBCChar   sqlState[JDBC_MAX_SQL_STATE_LENGTH];      // SQL State (5자리)
    JDBCInt32  nativeErrorCode;                        // DB 네이티브 에러 코드
    JDBCChar   category[JDBC_MAX_CATEGORY_LENGTH];       // 에러 카테고리
    JDBCInt64  timestamp;                              // 발생 시각
    JDBCChar   connectionId[JDBC_MAX_CONNECTION_ID_LENGTH]; // 연결 ID
} JDBCErrorInfo;
```

### 4.2 에러 코드 전체 목록

| 코드 | 상수 | 설명 |
|:----:|------|------|
| 0 | `JDBC_SUCCESS` | 성공 |
| -1 | `JDBC_ERROR_GENERAL` | 일반 에러 |
| -2 | `JDBC_ERROR_INVALID_PARAMETER` | 잘못된 파라미터 |
| -3 | `JDBC_ERROR_OUT_OF_MEMORY` | 메모리 부족 |
| -4 | `JDBC_ERROR_INVALID_HANDLE` | 유효하지 않은 핸들 |
| -5 | `JDBC_ERROR_CONNECTION_FAILED` | 연결 실패 |
| -6 | `JDBC_ERROR_STATEMENT_FAILED` | Statement 실패 |
| -7 | `JDBC_ERROR_RESULT_SET_CLOSED` | ResultSet 닫힘 |
| -8 | `JDBC_ERROR_TRANSACTION_FAILED` | 트랜잭션 실패 |
| -9 | `JDBC_ERROR_DRIVER_NOT_FOUND` | JDBC 드라이버 없음 |
| -10 | `JDBC_ERROR_METADATA_NOT_AVAILABLE` | 메타데이터 불가 |
| -11 | `JDBC_ERROR_UNSUPPORTED_OPERATION` | 미지원 기능 |
| -12 | `JDBC_ERROR_TIMEOUT` | 타임아웃 |
| -13 | `JDBC_ERROR_INTERNAL_ERROR` | 내부 에러 |
| -14 | `JDBC_ERROR_JVM_NOT_INITIALIZED` | JVM 미초기화 |
| -15 | `JDBC_ERROR_JNI_ERROR` | JNI 에러 |
| -16 | `JDBC_ERROR_CLASS_NOT_FOUND` | Java 클래스 없음 |
| -17 | `JDBC_ERROR_METHOD_NOT_FOUND` | Java 메서드 없음 |
| -18 | `JDBC_ERROR_SESSION_NOT_FOUND` | 세션 없음 |
| -19 | `JDBC_ERROR_CONNECTION_NOT_FOUND` | 연결 없음 |
| -20 | `JDBC_ERROR_BUFFER_TOO_SMALL` | 버퍼 크기 부족 |
| -21 | `JDBC_ERROR_NOT_IMPLEMENTED` | 미구현 |
| -22 | `JDBC_ERROR_TYPE_CONVERSION` | 타입 변환 에러 |
| -23 | `JDBC_ERROR_SQL_EXECUTION` | SQL 실행 에러 |
| -24 | `JDBC_ERROR_UNKNOWN` | 알 수 없는 에러 |
| -25 | `JDBC_ERROR_JVM_NOT_AVAILABLE` | JVM 사용 불가 |
| -26 | `JDBC_ERROR_JAVA_EXCEPTION` | Java 예외 발생 |
| -27 | `JDBC_ERROR_JNI_INIT_FAILED` | JNI 초기화 실패 |
| -28 | `JDBC_ERROR_ADAPTER_CREATION_FAILED` | Adapter 생성 실패 |
| -29 | `JDBC_ERROR_PAGINATION_CONFIG_FAILED` | 페이지네이션 설정 실패 |
| -30 | `JDBC_ERROR_VALUE_OUT_OF_RANGE` | 값 범위 초과 |
| -31 | `JDBC_ERROR_CURSOR_CREATION_FAILED` | 커서 생성 실패 |
| -32 | `JDBC_ERROR_NULL_RESULT` | null 결과 |
| -33 | `JDBC_ERROR_STRING_CONVERSION` | 문자열 변환 에러 |
| -34 | `JDBC_ERROR_INVALID_FORMAT` | 잘못된 형식 |
| -35 | `JDBC_ERROR_MONGODB_VALIDATION_FAILED` | MongoDB 문서 검증 실패 |
| -36 | `JDBC_ERROR_MONGODB_INVALID_EXTENDED_JSON` | MongoDB Extended JSON 무효 |
| -37 | `JDBC_ERROR_MONGODB_INVALID_BSON_TYPE` | MongoDB BSON 타입 무효 |

---

## 5. 메모리 관리 규칙

| 반환 타입 | 해제 방법 | 예시 |
|----------|----------|------|
| `JDBCChar*` (malloc 반환) | `free()` | `JDBC_GetFetchSizeRecommendations` |
| `const JDBCChar*` (정적) | 해제 불필요 | `JDBC_GetLibraryVersion` |
| `JDBCVariant` 내부 데이터 | `JDBC_FreeVariant()` | `JDBC_GetValue` 반환 |
| 세션 핸들/리소스 | `JDBC_CloseSession()` 자동 정리 | 세션 종료 시 |
| ResultSet | `JDBC_CloseResultSet()` | 사용 후 |
| Statement | `JDBC_CloseStatement()` | 사용 후 |

---

## 6. 지원 데이터베이스 (26종)

| ID | 열거값 | DB | 비고 |
|:--:|--------|-----|------|
| 1 | `JDBC_DB_ORACLE` | Oracle | ServiceName/SID 지원 |
| 2 | `JDBC_DB_SQLSERVER` | SQL Server | |
| 3 | `JDBC_DB_MYSQL` | MySQL | |
| 4 | `JDBC_DB_POSTGRESQL` | PostgreSQL | |
| 5 | `JDBC_DB_DB2` | IBM DB2 | |
| 6 | `JDBC_DB_SYBASE_ASE` | Sybase ASE | |
| 7 | `JDBC_DB_SYBASE_IQ` | Sybase IQ | |
| 8 | `JDBC_DB_TERADATA` | Teradata | |
| 9 | `JDBC_DB_ALTIBASE` | Altibase | |
| 10 | `JDBC_DB_TIBERO` | Tibero | |
| 11 | `JDBC_DB_CUBRID` | CUBRID | |
| 12 | `JDBC_DB_GOLDILOCKS` | Goldilocks | |
| 13 | `JDBC_DB_MARIADB` | MariaDB | |
| 14 | `JDBC_DB_GREENPLUM` | Greenplum | |
| 15 | `JDBC_DB_TDV` | TDV | |
| 16 | `JDBC_DB_SUNDB` | SUNDB | |
| 17 | `JDBC_DB_APACHE_HIVE` | Apache Hive | |
| 18 | `JDBC_DB_SNOWFLAKE` | Snowflake | |
| 19 | `JDBC_DB_CASSANDRA` | Cassandra | |
| 20 | `JDBC_DB_MONGODB` | MongoDB | 전용 API 30개 |
| 21 | `JDBC_DB_SAP_HANA` | SAP HANA | |
| 22 | `JDBC_DB_VERTICA` | Vertica | |
| 23 | `JDBC_DB_SQLITE` | SQLite | |
| 24 | `JDBC_DB_REDSHIFT` | Amazon Redshift | PostgreSQL 호환 |
| 25 | `JDBC_DB_BIGQUERY` | Google BigQuery | Simba JDBC |
| 99 | `JDBC_DB_GENERIC` | Generic | 사용자 정의 JDBC URL |

---

## 7. JDBCConnectionInfo 구조체

```c
typedef struct {
    JDBCInt32  databaseType;            // JDBC_DB_* 열거값
    JDBCChar   host[1024];
    JDBCInt32  port;
    JDBCChar   database[1024];
    JDBCChar   username[1024];
    JDBCChar   password[1024];
    JDBCChar   jdbcUrl[2048];           // Generic 사용 시 직접 지정
    JDBCChar   driverClass[1024];       // Generic 사용 시 드라이버 클래스명
    JDBCChar   driverJarPath[512];      // JDBC 드라이버 JAR 경로
    JDBCInt32  connectionTimeout;       // 기본 30초
    JDBCInt32  queryTimeout;            // 기본 300초
    JDBCBool   autoCommit;              // 자동 커밋
    JDBCChar   serviceName[1024];       // Oracle ServiceName
    JDBCChar   sid[1024];               // Oracle SID
    JDBCBool   useServiceName;          // Oracle: ServiceName 사용 여부
    JDBCInt32  maxPoolSize;             // 최대 풀 크기 (기본 10)
    JDBCInt32  minPoolSize;             // 최소 풀 크기 (기본 1)
    JDBCChar   appName[1024];           // 애플리케이션 이름
    JDBCChar   additionalProperties[32][1024]; // 추가 JDBC 속성 (key=value)
    JDBCInt32  additionalPropertyCount;        // 추가 속성 수
} JDBCConnectionInfo;
```
