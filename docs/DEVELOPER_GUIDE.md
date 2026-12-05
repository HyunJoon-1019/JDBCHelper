# JDBCHelper 개발자 가이드

> **버전**: 1.0.0 | **최종 업데이트**: 2026-05-11

---

## 1. 아키텍처

```
┌──────────────────────────────────────┐
│          C++ Application             │
├──────────────────────────────────────┤
│    JDBCHelper C++ API (254)     │  ← include/api/*.h
├───────────┬──────────────────────────┤
│ Internal  │   Adapter Layer (26 DB)  │  ← src/cpp/adapter/
│  State    │                          │
├───────────┼──────────────────────────┤
│         JNI Bridge                   │  ← src/cpp/jni/
├──────────────────────────────────────┤
│        Java JDBC Layer               │  ← src/java/
├──────────────────────────────────────┤
│        JDBC Driver (jar)             │
├──────────────────────────────────────┤
│           Database                   │
└──────────────────────────────────────┘
```

### 1.1 API 모듈 구성 (9개)

| 모듈 | 파일 | 함수 | 역할 |
|------|------|:----:|------|
| Core | `JDBCHelper_API.cpp` | 47 | JVM, 연결, 세션, 트랜잭션 |
| ResultSet | `JDBCHelper_ResultSet_API.cpp` | 52 | 데이터 조회, 커서, 타입별 Get |
| MongoDB | `JDBCMongoDB_API.cpp` | 30 | MongoDB CRUD/모니터링 |
| Callable | `JDBCHelper_Callable_API.cpp` | 37 | Stored Procedure |
| Adapter | `JDBCHelper_Adapter_API.cpp` | 14 | 페이지네이션, 스트리밍 |
| Statement | `JDBCHelper_Statement_API.cpp` | 19 | SQL 실행, 배치, DDL |
| Prepared | `JDBCHelper_Prepared_API.cpp` | 16 | PreparedStatement |
| Parameter | `JDBCHelper_Parameter_API.cpp` | 32 | 세션 파라미터 관리 |
| Utility | `JDBCHelper_Utility_API.cpp` | 14 | 로깅, 파싱, 트림 |

### 1.2 전역 상태 — `GlobalState` / `JDBCInternalState.h`

Meyers' Singleton 패턴으로 구현. 세션/핸들/메모리를 중앙 관리합니다.

```cpp
// include/internal/JDBCInternalState.h
struct GlobalState {
    std::mutex sessionMutex;
    std::map<JDBCSessionHandle, std::unique_ptr<JDBCSession>> activeSessions;
    std::map<JDBCSessionHandle, std::unique_ptr<SessionParameterStorage>> sessionParameters;
    std::vector<std::string> jdbcDriverPaths;
    std::atomic<uint64_t> nextSessionId{1};
    std::atomic<bool> jvmInitialized{false};
    std::atomic<bool> jvmHealthy{false};

    JDBCSessionHandle createSessionId();
};

GlobalState& getGlobalState();  // Meyers' Singleton

// Adapter별 리소스 관리
namespace JDBCHelper {
    struct AdapterInfo {
        jobject adapterManager;
        std::map<JDBCSessionHandle, jobject> sessions;
        std::map<JDBCResultSetHandle, jobject> resultSets;
        std::map<JDBCStatementHandle, jobject> statements;
        std::map<JDBCCallableHandle, jobject> callables;
    };
}
```

---

## 2. 지원 데이터베이스 (26종)

| ID | 열거값 | DB | Adapter |
|:--:|--------|-----|---------|
| 1 | `JDBC_DB_ORACLE` | Oracle | JDBCOracleAdapter |
| 2 | `JDBC_DB_SQLSERVER` | SQL Server | JDBCSQLServerAdapter |
| 3 | `JDBC_DB_MYSQL` | MySQL | JDBCMySQLAdapter |
| 4 | `JDBC_DB_POSTGRESQL` | PostgreSQL | JDBCPostgreSQLAdapter |
| 5 | `JDBC_DB_DB2` | IBM DB2 | JDBCDB2Adapter |
| 6 | `JDBC_DB_SYBASE_ASE` | Sybase ASE | JDBCSybaseASEAdapter |
| 7 | `JDBC_DB_SYBASE_IQ` | Sybase IQ | JDBCSybaseIQAdapter |
| 8 | `JDBC_DB_TERADATA` | Teradata | JDBCTeradataAdapter |
| 9 | `JDBC_DB_ALTIBASE` | Altibase | JDBCAltibaseAdapter |
| 10 | `JDBC_DB_TIBERO` | Tibero | JDBCTiberoAdapter |
| 11 | `JDBC_DB_CUBRID` | CUBRID | JDBCCubridAdapter |
| 12 | `JDBC_DB_GOLDILOCKS` | Goldilocks | JDBCGoldilocksAdapter |
| 13 | `JDBC_DB_MARIADB` | MariaDB | JDBCMariaDBAdapter |
| 14 | `JDBC_DB_GREENPLUM` | Greenplum | JDBCGreenplumAdapter |
| 15 | `JDBC_DB_TDV` | TDV | JDBCTDVAdapter |
| 16 | `JDBC_DB_SUNDB` | SUNDB | JDBCSUNDBAdapter |
| 17 | `JDBC_DB_APACHE_HIVE` | Apache Hive | JDBCApacheHiveAdapter |
| 18 | `JDBC_DB_SNOWFLAKE` | Snowflake | JDBCSnowflakeAdapter |
| 19 | `JDBC_DB_CASSANDRA` | Cassandra | JDBCCassandraAdapter |
| 20 | `JDBC_DB_MONGODB` | MongoDB | JDBCMongoDBAdapter |
| 21 | `JDBC_DB_SAP_HANA` | SAP HANA | JDBCSAPHanaAdapter |
| 22 | `JDBC_DB_VERTICA` | Vertica | JDBCVerticaAdapter |
| 23 | `JDBC_DB_SQLITE` | SQLite | JDBCSQLiteAdapter |
| 24 | `JDBC_DB_REDSHIFT` | Amazon Redshift | JDBCRedshiftAdapter |
| 25 | `JDBC_DB_BIGQUERY` | Google BigQuery | JDBCBigQueryAdapter |
| 99 | `JDBC_DB_GENERIC` | Generic JDBC | JDBCGenericAdapter |

---

## 3. 코딩 규칙

### 3.1 JNI 안전성 — 3대 필수 패턴

```cpp
// 1) GetMethodID → 반드시 null check + ExceptionClear
jmethodID mid = env->GetMethodID(cls, "name", "()V");
if (!mid) { env->ExceptionClear(); return JDBC_FALSE; }

// 2) CallMethod → 반드시 ExceptionCheck
env->CallVoidMethod(obj, mid, args);
if (env->ExceptionCheck()) { env->ExceptionClear(); }

// 3) FindClass → null check
jclass cls = env->FindClass("com/example/Class");
if (!cls) { if (env->ExceptionCheck()) env->ExceptionClear(); return JDBC_FALSE; }
```

### 3.2 크로스플랫폼 문자열

MSVC 전용 함수를 **절대 직접 사용하지 마세요**:

| ❌ 금지 | ✅ 사용 |
|---------|---------|
| `strcpy_s` | `JDBC_STRCPY_S` |
| `strncpy_s` | `JDBC_STRNCPY_S` |
| `sprintf_s` | `JDBC_SPRINTF_S` |
| `_itoa_s` | `JDBC_ITOA_S` |
| `_i64toa_s` | `JDBC_I64TOA_S` |

### 3.3 에러 핸들링 표준 패턴

```cpp
JDBC_EXPORT JDBCBool JDBC_CALL JDBC_SomeFunction(..., JDBCErrorInfo* errorInfo) JDBC_NOTHROW {
    try {
        // 핵심 로직
    } catch (const std::exception& e) {
        if (errorInfo) {
            errorInfo->errorCode = JDBC_ERROR_UNKNOWN;
            JDBC_STRCPY_S(errorInfo->errorMessage, JDBC_MAX_ERROR_MESSAGE_LENGTH, e.what());
        }
        return JDBC_FALSE;
    } catch (...) {
        JDBCLogger_Error("Unexpected exception caught");
        if (errorInfo) {
            errorInfo->errorCode = JDBC_ERROR_UNKNOWN;
            JDBC_STRCPY_S(errorInfo->errorMessage, JDBC_MAX_ERROR_MESSAGE_LENGTH, "Unknown exception");
        }
        return JDBC_FALSE;
    }
}
```

### 3.4 스레드 안전성

전역 상태 접근 시 **반드시 RAII lock** 사용:

```cpp
auto& state = JDBCInternalState::getInstance();
std::lock_guard<std::mutex> lock(state.sessionMutex);
// 안전한 맵 접근
```

### 3.5 메모리 관리

| 할당 방식 | 해제 방식 | 용도 |
|----------|----------|------|
| `malloc` | caller가 `free()` | API 반환 문자열 |
| `malloc` → tracker 등록 | `JDBC_FreeVariant` | JDBCVariant 내부 데이터 |
| `NewGlobalRef` | `JDBC_CloseSession`에서 자동 | JNI 객체 참조 |
| `LocalRef` | 함수 내 `DeleteLocalRef` | 임시 JNI 참조 |

---

## 4. 레거시 코드 정리 이력

아래 파일들은 `JDBCInternalState` / `GlobalState`로 완전히 대체되어 **삭제 완료** (2026-05-12):

| 삭제된 파일 | 대체 모듈 |
|------------|----------|
| `JDBCConnectionManager.cpp/.h` | `GlobalState` (세션 관리 통합) |
| `JDBCSession.cpp/.h` | `GlobalState` + `JDBCSession` |
| `JDBCSessionManager.cpp/.h` | `GlobalState` (핸들 생성/관리 통합) |
| `JDBCErrorHandler.cpp/.h` | `JDBCLogger` + `extractSQLExceptionInfo` |
| `JDBCHelper.cpp` | `#if 0` 비활성화 (legacy stub) |
| `JDBCHelper.h` | `api/JDBCHelper_API.h`로 redirect |

---

## 5. 품질 지표 (2026-05-12 기준)

| 지표 | 값 |
|------|------|
| C++ 소스 디렉토리 | 5개 (adapter, api, core, common, jni) |
| API 함수 | 247개 (+ 7 void) = 254 export |
| Doxygen 커버리지 | 100% (@brief 268, @param 816, @return 236) |
| RAII lock_guard | 79개, raw lock 0 |
| 빌드 경고 | 0 (Debug + Release) |
