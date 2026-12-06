# JDBCHelper

[![Headers](https://github.com/HyunJoon-1019/JDBCHelper/actions/workflows/headers.yml/badge.svg)](https://github.com/HyunJoon-1019/JDBCHelper/actions/workflows/headers.yml)
[![Docs](https://github.com/HyunJoon-1019/JDBCHelper/actions/workflows/docs.yml/badge.svg)](https://github.com/HyunJoon-1019/JDBCHelper/actions/workflows/docs.yml)

> **포트폴리오 공개 저장소** — 공개 API 헤더, 문서, 테스트, 샘플만 포함합니다.
> 구현부(`src/`)는 공개하지 않으므로 이 저장소만으로는 빌드되지 않습니다.
> 코드 리뷰나 상세 내용이 필요하시면 연락 주세요.

**C/C++에서 29종 데이터베이스에 접속하는 크로스플랫폼 네이티브 라이브러리**

JVM이 내장되어 있어 사용자 PC에 Java를 설치할 필요가 없습니다. JDBC 드라이버 생태계 전체를 단일 C ABI로 노출합니다.

```
Windows · macOS (Intel/Apple Silicon) · Linux    │    C ABI · 320 functions · noexcept
```

---

## 왜 만들었나

C++ 데이터베이스 도구를 만들 때 DB마다 네이티브 클라이언트를 붙이는 건 지옥입니다. Oracle은 OCI, PostgreSQL은 libpq, SQL Server는 ODBC… 각각 설치 방식도, 타입 체계도, 에러 처리도 다릅니다. 국산 DB는 클라이언트 라이브러리 구하기부터 일입니다.

Java 진영은 이 문제를 JDBC로 20년 전에 풀었습니다. **그 생태계를 C++에서 그대로 쓰자**는 것이 이 라이브러리입니다.

| 접근 | 신규 DB 추가 비용 | 배포 |
|---|---|---|
| DB별 네이티브 클라이언트 | 수 주 (API마다 전부 다름) | DB별 런타임 설치 필요 |
| **JDBCHelper** | **드라이버 JAR 1개 + 어댑터 1개** | **JRE 내장, 설치 불필요** |

---

## 아키텍처

```
┌─────────────────────────────────────────────────────────┐
│   C  ·  C++  ·  C# (P/Invoke)  ·  Python (ctypes)       │
└────────────────────────┬────────────────────────────────┘
                         │  C ABI — 핸들 기반, 예외 없음
┌────────────────────────▼────────────────────────────────┐
│                      JDBCHelper                          │
│   Session · Statement · ResultSet · Adapter · Pagination │
├─────────────────────────────────────────────────────────┤
│                     JNI Bridge                           │
├─────────────────────────────────────────────────────────┤
│            Embedded JVM — Azul Zulu OpenJDK 21           │
├──────────────────────────┬──────────────────────────────┤
│   JDBC Drivers           │   Native Java Clients         │
│   Oracle · Tibero · ...  │   MongoDB · OpenSearch REST   │
└──────────────────────────┴──────────────────────────────┘
```

C++ 경계에서 예외가 넘어가지 않도록 모든 공개 함수가 `noexcept`이고, 객체 포인터 대신 **64비트 핸들**을 반환합니다. 덕분에 C#·Python 바인딩이 추가 래퍼 없이 바로 붙습니다.

---

## 빠른 시작

```c
#include "JDBCHelper_API.h"

int main(void) {
    JDBCErrorInfo err = {0};

    // 1. 내장 JVM 기동
    JDBC_InitializeJVM("./jre", NULL);

    // 2. 연결 정보
    JDBCConnectionInfo conn = {0};
    conn.databaseType = JDBC_DB_ORACLE;
    strcpy(conn.host,     "localhost");
    conn.port =           1521;
    strcpy(conn.database, "ORCL");
    strcpy(conn.username, "scott");
    strcpy(conn.password, "tiger");
    conn.autoCommit = JDBC_TRUE;

    JDBCSessionHandle session = 0;
    JDBC_CreateConnection(&conn, &session, &err);

    // 3. 질의
    JDBCStatementHandle stmt = 0;
    JDBC_CreateStatement(session, &stmt, &err);

    JDBCResultSetHandle rs = 0;
    JDBC_Execute(stmt, "SELECT empno, ename FROM emp", &rs, &err);

    // 4. 결과 순회
    while (JDBC_ResultSetNext(rs, &err)) {
        JDBCInt32 empno = 0;
        JDBCChar  name[256] = {0};

        JDBC_GetInt(rs, 1, &empno, &err);
        JDBC_GetString(rs, 2, name, sizeof(name), &err);

        printf("%d  %s\n", empno, name);
    }

    // 5. 정리
    JDBC_CloseResultSet(rs, &err);
    JDBC_CloseStatement(stmt, &err);
    JDBC_CloseSession(session, &err);
    JDBC_DestroyJVM();
    return 0;
}
```

DB 종류를 바꾸려면 `conn.databaseType` 한 줄만 바꾸면 됩니다. 목록에 없는 DB는 `JDBC_DB_GENERIC`으로 드라이버 클래스와 JAR 경로를 직접 지정합니다.

```c
conn.databaseType = JDBC_DB_GENERIC;
strcpy(conn.jdbcUrl,       "jdbc:custom://host:port/db");
strcpy(conn.driverClass,   "com.custom.jdbc.Driver");
strcpy(conn.driverJarPath, "/path/to/custom-driver.jar");
```

---

## 지원 데이터베이스 (29종 + Generic)

| 분류 | 데이터베이스 |
|---|---|
| **상용 RDBMS** | Oracle · SQL Server · DB2 · Sybase ASE · Sybase IQ · Teradata · SAP HANA |
| **국산 DBMS** | Altibase · Tibero · CUBRID · Goldilocks · SUNDB · Machbase |
| **오픈소스 RDBMS** | MySQL · MariaDB · PostgreSQL · SQLite · Greenplum |
| **클라우드 · DW** | Snowflake · Amazon Redshift · Google BigQuery · Vertica · TDV |
| **NoSQL · 검색** | MongoDB · Cassandra · Elasticsearch · OpenSearch |
| **분석 · 임베디드** | Apache Hive · DuckDB |
| **Generic** | `driverClassName` + `jdbcUrl` 직접 지정 |

각 DB는 `JDBCDatabaseAdapter` 인터페이스를 구현한 전용 어댑터를 갖습니다. 페이지네이션 문법(`ROWNUM` vs `LIMIT` vs `OFFSET FETCH`), 타입 매핑, 메타데이터 질의처럼 DB마다 다른 부분이 어댑터 안으로 격리되어 상위 API는 동일하게 유지됩니다.

---

## API 구성

공개 헤더는 `JDBCHelper_API.h` 하나만 include하면 전부 따라옵니다.

| 모듈 | 함수 수 | 역할 |
|---|---:|---|
| `JDBCHelper_API.h` | 49 | 라이브러리/JVM 수명주기, 세션, 어댑터, 페이지네이션, 스트리밍 |
| `JDBCHelper_ResultSet_API.h` | 52 | 커서 이동, 타입별 값 조회, 메타데이터 |
| `JDBCHelper_Callable_API.h` | 48 | 저장 프로시저, OUT/INOUT 파라미터 |
| `JDBCHelper_Parameter_API.h` | 39 | PreparedStatement 바인딩 |
| `JDBCHelper_Statement_API.h` | 31 | 실행, 배치, 트랜잭션 |
| `JDBCMongoDB_API.h` | 31 | MongoDB 전용 CRUD·모니터링 |
| `JDBCHelper_Prepared_API.h` | 20 | PreparedStatement 수명주기 |
| `JDBCHelper_Utility_API.h` | 15 | 로깅, 리소스 추적, 진단 |
| `JDBCElasticsearch_API.h` | 12 | Elasticsearch 전용 |
| `JDBCOpenSearch_API.h` | 12 | OpenSearch 전용 |
| `JDBCHelper_Lob_API.h` | 6 | BLOB/CLOB 스트리밍 |
| `JDBCHelper_Warning_API.h` | 5 | SQLWarning 체인 |
| **합계** | **320** | |

### 주요 기능

- **Statement / PreparedStatement / CallableStatement** — 저장 프로시저의 OUT·INOUT 파라미터까지 지원
- **배치 처리 · 트랜잭션** — `AutoCommit`, `Commit`, `Rollback`, Savepoint
- **페이지네이션 커서** — DB별 최적 문법을 어댑터가 선택, `JDBC_CheckOffsetSupport`로 지원 여부 사전 확인
- **스트리밍 핸들러** — 대용량 결과를 청크 단위로 처리해 메모리 사용량을 일정하게 유지
- **Fetch size 추천** — `JDBC_GetFetchSizeRecommendations`가 DB·쿼리 특성에 맞는 값을 제안
- **리소스 추적** — 닫히지 않은 Statement/ResultSet을 감지해 누수를 조기에 드러냄
- **구조화된 에러** — `errorCode` · `sqlState` · DB 네이티브 코드 · 카테고리 · 발생 시각을 한 구조체로 반환

---

## SSH 터널링 (SSHTunneling)

운영 DB가 bastion 뒤에 있는 환경을 위해 JSch 기반 포트 포워딩 라이브러리를 함께 제공합니다. 같은 JVM을 공유하므로 추가 프로세스가 없습니다.

```c
JDBCInt32 localPort = JDBC_CreateSSHTunnel(&tunnelInfo, &err);
// localPort로 접속하면 터널 너머 DB에 연결됩니다

conn.port = localPort;
strcpy(conn.host, "127.0.0.1");
JDBC_CreateConnection(&conn, &session, &err);
```

| 함수 | 역할 |
|---|---|
| `JDBC_CreateSSHTunnel` | 터널 생성, 할당된 로컬 포트 반환 |
| `JDBC_IsSSHTunnelAlive` | 생존 확인 |
| `JDBC_ReconnectSSHTunnel` | 끊긴 터널 재연결 |
| `JDBC_TestSSHTunnel` | 접속 전 사전 검증 |
| `JDBC_GetSSHTunnelLocalPort` | 로컬 포트 조회 |
| `JDBC_GetActiveSSHTunnelCount` | 활성 터널 수 |
| `JDBC_CloseSSHTunnel` | 종료 |

로컬 포트를 0으로 두면 사용 가능한 포트를 자동 할당합니다.

---

## 빌드

| 플랫폼 | 컴파일러 | 산출물 |
|---|---|---|
| Windows 10/11 x64 | MSVC 2022 | `JDBCHelper.dll` |
| macOS (Apple Silicon / Intel) | Clang | `libJDBCHelper.dylib` |
| Linux x64 | GCC 11+ | `libJDBCHelper.so` |

```bash
# Windows
Build.bat

# macOS / Linux
./Build.sh
```

빌드에는 포터블 JDK와 Java 의존성이 필요합니다. 용량이 커서 저장소에 포함하지 않으므로 [docs/BUILD_GUIDE.md](docs/BUILD_GUIDE.md)를 먼저 확인하세요.

---

## 문서

| 문서 | 내용 |
|---|---|
| [USER_GUIDE.md](docs/USER_GUIDE.md) | 타입·상수·에러 코드 전체 목록과 사용 흐름 |
| [API_REFERENCE.md](docs/API_REFERENCE.md) | 함수별 레퍼런스 |
| [DEVELOPER_GUIDE.md](docs/DEVELOPER_GUIDE.md) | 내부 구조, 어댑터 추가 방법 |
| [BUILD_GUIDE.md](docs/BUILD_GUIDE.md) | 플랫폼별 빌드 및 의존성 |

---

## 서드파티 구성 요소

| 구성 요소 | 라이선스 |
|---|---|
| Azul Zulu OpenJDK 21 런타임 | GPLv2 with Classpath Exception |
| Jackson, Apache HttpClient/HttpCore, Apache Commons Codec/Logging | Apache License 2.0 |
| MongoDB Java Driver, OpenSearch REST Client | Apache License 2.0 |
| JSch (mwiede fork) | BSD-style |
| SLF4J API | MIT |
| Logback | EPL-1.0 OR LGPL-2.1 |

벤더 JDBC 드라이버(Oracle, DB2, Teradata, Vertica, SAP HANA, SQL Server 등)는 **번들되지 않습니다.** 각 벤더의 라이선스에 따라 사용자가 직접 준비해야 합니다.
