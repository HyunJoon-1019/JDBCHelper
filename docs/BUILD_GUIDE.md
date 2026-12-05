# JDBCHelper 빌드 가이드

> **버전**: 1.0.0 | **최종 업데이트**: 2026-05-11  
> **빌드 상태**: Debug 0 errors/0 warnings, Release 0 errors/0 warnings

---

## 1. 개요

JDBCHelper는 C/C++ 애플리케이션에서 JNI를 통해 JDBC로 데이터베이스에 접속하는 크로스플랫폼 네이티브 라이브러리(DLL/SO/DYLIB)입니다.

## 2. 필수 의존성

| 구성 요소 | 버전 | 비고 |
|----------|------|------|
| CMake | 3.16 이상 | 빌드 시스템 |
| Visual Studio | 2019 이상 | Windows (2022 권장) |
| GCC | 8.0 이상 | Linux |
| Clang | 10.0 이상 | macOS |
| Python3 | (선택) | Windows DEF 심볼 자동 추출 |

> **JDK는 별도 설치 불필요.** `portable/jdk-21-*` 디렉토리에 JDK 21이 플랫폼별로 번들 포함되어 있으며, 빌드 시 자동으로 사용됩니다.

### 2.1 번들 JDK 경로

| 플랫폼 | 경로 |
|--------|------|
| Windows x64 | `portable/jdk-21-windows-x64` |
| macOS ARM64 | `portable/jdk-21-macos-aarch64` |
| macOS x64 | `portable/jdk-21-macos-x64` |
| Linux x64 | `portable/jdk-21-linux-x64` |

### 2.2 외부 C++ 라이브러리

`external/cpp_libs/` (Windows) 또는 `external/cpp_libs_macos_*/` (macOS) 디렉토리에 번들 포함:

| 라이브러리 | 용도 |
|-----------|------|
| iconv | 문자 인코딩 변환 |
| OpenSSL | 암호화/SSL 통신 |
| zlib | 압축 |

### 2.3 외부 Java 라이브러리

`external/java_libs/` 디렉토리에 번들 포함:

| 라이브러리 | 버전 | 용도 |
|-----------|------|------|
| slf4j-api | 1.7.36 | 로깅 인터페이스 |
| logback-core | 1.2.12 | 로깅 구현 |
| logback-classic | 1.2.12 | 로깅 구현 |
| bson | 4.11.1 | MongoDB BSON 처리 |
| mongodb-driver-core | 4.11.1 | MongoDB 드라이버 |
| mongodb-driver-sync | 4.11.1 | MongoDB 동기 드라이버 |

---

## 3. 빌드 방법

### 3.1 Windows

```powershell
# CMake 구성
cmake -S . -B build/windows_local

# Debug 빌드
cmake --build build/windows_local --config Debug

# Release 빌드
cmake --build build/windows_local --config Release

# Clean 재빌드
cmake --build build/windows_local --config Debug --clean-first
```

### 3.2 macOS

```bash
mkdir -p build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
make -j$(sysctl -n hw.ncpu)
```

> Apple Silicon(M1/M2/M3)과 Intel 모두 자동 감지됩니다 (`uname -m` 기반).

### 3.3 Linux

```bash
mkdir -p build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
make -j$(nproc)
```

> Linux에서는 `dl`, `pthread`, `iconv`, `crypto`, `ssl` 시스템 라이브러리가 필요합니다.

---

## 4. 빌드 파이프라인

CMake 빌드는 다음 순서로 실행됩니다:

```
1. ExtractSymbols (Windows만)
   → Python 스크립트로 API 심볼 추출 → DEF 파일 생성

2. C++ 컴파일
   → 9개 API 모듈 + adapter/core/jni/common/session 컴파일
   → 공유 라이브러리(DLL/SO/DYLIB) 링크

3. CompileJava
   → portable JDK의 javac로 Java 소스 컴파일
   → logback.xml 복사

4. CreateJAR
   → 컴파일된 .class → JDBCHelper.jar (Debug: JDBCHelperD.jar) 생성

5. Post-Build 복사
   → include 헤더, JRE, JAR 라이브러리, OpenSSL DLL, 문서 → 출력 디렉토리
```

### 4.1 소스 수집 구조

```cmake
file(GLOB_RECURSE CORE_SOURCES    "src/cpp/core/*.cpp")     # JVM, DLL, InternalState
file(GLOB_RECURSE API_SOURCES     "src/cpp/api/*.cpp")      # 9개 API 모듈
file(GLOB_RECURSE COMMON_SOURCES  "src/cpp/common/*.cpp")   # Logger, Thread
file(GLOB_RECURSE JNI_SOURCES     "src/cpp/jni/*.cpp")      # JNI 인프라
file(GLOB_RECURSE ADAPTER_SOURCES "src/cpp/adapter/*.cpp")  # 29개 DB Adapter
file(GLOB_RECURSE MONITOR_SOURCES "src/cpp/monitor/*.cpp")  # 모니터링
file(GLOB_RECURSE SESSION_SOURCES "src/cpp/session/*.cpp")  # 세션 (deprecated 제외)
file(GLOB         MAIN_SOURCES    "src/cpp/*.cpp")          # DLLMain 등
```

### 4.2 Deprecated 파일 제외

```cmake
list(REMOVE_ITEM CORE_SOURCES    ".../JDBCConnectionManager.cpp")
list(REMOVE_ITEM CORE_SOURCES    ".../JDBCErrorHandler.cpp")
list(REMOVE_ITEM SESSION_SOURCES ".../JDBCSession.cpp")
list(REMOVE_ITEM SESSION_SOURCES ".../JDBCSessionManager.cpp")
```

### 4.3 심볼 Export (Windows)

Windows에서는 DEF 파일을 통해 심볼을 export합니다:
- Debug: `symbols/JDBCHelperD.def`
- Release: `symbols/JDBCHelper.def`

Python 스크립트 `symbols/ExtractExports.py`가 헤더에서 `JDBC_EXPORT` 함수를 자동 추출하여 DEF 파일을 갱신합니다.

macOS/Linux에서는 `__attribute__((visibility("default")))` + `CXX_VISIBILITY_PRESET hidden`으로 처리합니다.

---

## 5. 빌드 출력 구조

### 5.1 출력 경로

| 플랫폼 | Debug | Release |
|--------|-------|---------|
| Windows | `bin/C++/Debug/` | `bin/C++/Release/` |
| macOS ARM64 | `bin/macos_arm64/debug/` | `bin/macos_arm64/release/` |
| macOS x64 | `bin/macos_x64/debug/` | `bin/macos_x64/release/` |
| Linux | `bin/linux/debug/` | `bin/linux/release/` |

> Debug 빌드 출력물에는 `D` 접미사가 붙습니다 (예: `JDBCHelperD.dll`, `JDBCHelperD.jar`)

### 5.2 배포 디렉토리 구조

빌드 후 출력 디렉토리에 자동 복사되는 파일:

```
bin/C++/{Debug,Release}/
├── JDBCHelper.dll          # (또는 .so / .dylib)
├── JDBCHelper.jar          # Java 브릿지
├── logback.xml                  # SLF4J 로깅 설정
├── libcrypto-3-x64.dll          # OpenSSL (Windows)
├── libssl-3-x64.dll             # OpenSSL (Windows)
├── include/                     # C++ 헤더 파일
│   ├── api/                     # 공개 API 헤더
│   ├── common/                  # 공통 정의
│   └── thirdparty/              # jni.h, jni_md.h
├── jre/                         # 번들 JDK 21 런타임
│   ├── bin/
│   ├── lib/
│   ├── conf/
│   └── legal/
├── lib/                         # Java 라이브러리
│   ├── slf4j-api-1.7.36.jar
│   ├── logback-core-1.2.12.jar
│   ├── logback-classic-1.2.12.jar
│   └── jdbc/mongodb/            # MongoDB 드라이버
└── docs/                        # 문서
```

---

## 6. 컴파일러 설정

### 6.1 C++ 표준

- **C++14** (`CMAKE_CXX_STANDARD 14`)

### 6.2 Windows 컴파일러 플래그

| 플래그 | 용도 |
|--------|------|
| `/utf-8` | 소스 파일 UTF-8 인코딩 |
| `/W3` | 경고 레벨 3 |
| `/permissive-` | 표준 준수 모드 |
| `/sdl` | Security Development Lifecycle |
| `/Zi` (Release) | Release에서도 PDB 생성 |

### 6.3 경고 억제 (`/wd`)

| 경고 ID | 내용 |
|---------|------|
| C4267 | size_t → int 변환 |
| C4018 | signed/unsigned 비교 |
| C4100 | 미사용 매개변수 |
| C4996 | deprecated 함수 |
| C4127 | 조건식 상수 |
| C4512 | 대입 연산자 생성 불가 |
| C4701 | 미초기화 지역 변수 |

### 6.4 macOS/Linux

- `-fvisibility=hidden`: 기본 심볼 숨김 (명시적 export만 노출)
- `-Wall`: 모든 경고 활성화

---

## 7. 빌드 문제 해결

| 증상 | 원인 | 해결 |
|------|------|------|
| `Portable JDK not found` | portable JDK 디렉토리 누락 | `portable/jdk-21-*` 배치 확인 |
| `javac cannot handle spaces` | 프로젝트 경로에 공백 | 공백 없는 경로로 이동 |
| `Python not found` | DEF 추출 불가 | Python3 설치 또는 DEF 수동 관리 |
| macOS 아키텍처 불일치 | ARM64/x64 라이브러리 | `uname -m` 확인, 해당 external 배치 |
| Linux 링크 에러 | 시스템 라이브러리 없음 | `apt install libssl-dev` 등 |

---

## 8. 크로스플랫폼 매크로 (JDBCDefines.h)

| 매크로 | Windows | POSIX |
|--------|---------|-------|
| `JDBC_STRCPY_S(dst, size, src)` | `strcpy_s` | `strncpy` + null-term |
| `JDBC_STRNCPY_S(dst, size, src, n)` | `strncpy_s` | `strncpy` + null-term |
| `JDBC_SPRINTF_S(dst, size, fmt, ...)` | `sprintf_s` | `snprintf` |
| `JDBC_ITOA_S(val, buf, size, radix)` | `_itoa_s` | `snprintf("%d")` |
| `JDBC_I64TOA_S(val, buf, size, radix)` | `_i64toa_s` | `snprintf("%lld")` |
| `JDBC_STRICMP(s1, s2)` | `_stricmp` | `strcasecmp` |
| `JDBC_EXPORT` | `__declspec(dllexport)` | `__attribute__((visibility("default")))` |
| `JDBC_CALL` | `__stdcall` | (없음) |
| `JDBC_NOTHROW` | `noexcept` | `noexcept` |
