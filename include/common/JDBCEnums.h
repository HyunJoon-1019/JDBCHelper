#pragma once

#ifndef JDBCENUMS_H
#define JDBCENUMS_H

#ifdef __cplusplus
extern "C" {
#endif

// ============================================================================
// Result Codes
// ============================================================================
typedef enum {
    JDBC_SUCCESS     = 0,
    JDBC_ERROR_GENERAL             = -1,
    JDBC_ERROR_INVALID_PARAMETER   = -2,
    JDBC_ERROR_OUT_OF_MEMORY       = -3,
    JDBC_ERROR_INVALID_HANDLE      = -4,
    JDBC_ERROR_CONNECTION_FAILED   = -5,
    JDBC_ERROR_STATEMENT_FAILED    = -6,
    JDBC_ERROR_RESULT_SET_CLOSED   = -7,
    JDBC_ERROR_TRANSACTION_FAILED  = -8,
    JDBC_ERROR_DRIVER_NOT_FOUND    = -9,
    JDBC_ERROR_METADATA_NOT_AVAILABLE = -10,
    JDBC_ERROR_UNSUPPORTED_OPERATION = -11,
    JDBC_ERROR_TIMEOUT_EXCEEDED    = -12,
    JDBC_ERROR_TIMEOUT             = -12,
    JDBC_ERROR_INTERNAL_ERROR      = -13,
    JDBC_ERROR_JVM_NOT_INITIALIZED = -14,
    JDBC_ERROR_JNI_ERROR          = -15,
    JDBC_ERROR_CLASS_NOT_FOUND    = -16,
    JDBC_ERROR_METHOD_NOT_FOUND   = -17,
    JDBC_ERROR_SESSION_NOT_FOUND  = -18,
    JDBC_ERROR_CONNECTION_NOT_FOUND = -19,
    JDBC_ERROR_BUFFER_TOO_SMALL   = -20,
    JDBC_ERROR_NOT_IMPLEMENTED    = -21,
    JDBC_ERROR_TYPE_CONVERSION    = -22,
    JDBC_ERROR_SQL_EXECUTION      = -23,
    JDBC_ERROR_UNKNOWN            = -24,
    JDBC_ERROR_JVM_NOT_AVAILABLE  = -25,
    JDBC_ERROR_JAVA_EXCEPTION     = -26,
    JDBC_ERROR_JNI_INIT_FAILED    = -27,
    JDBC_ERROR_ADAPTER_CREATION_FAILED = -28,
    JDBC_ERROR_PAGINATION_CONFIG_FAILED = -29,
    JDBC_ERROR_VALUE_OUT_OF_RANGE = -30,
    JDBC_ERROR_CURSOR_CREATION_FAILED = -31,
    JDBC_ERROR_NULL_RESULT        = -32,
    JDBC_ERROR_STRING_CONVERSION  = -33,
    JDBC_ERROR_INVALID_FORMAT     = -34,
    JDBC_ERROR_MONGODB_VALIDATION_FAILED = -35,
    JDBC_ERROR_MONGODB_INVALID_EXTENDED_JSON = -36,
    JDBC_ERROR_MONGODB_INVALID_BSON_TYPE = -37,
    JDBC_WARNING_BUFFER_TOO_SMALL = 1,
    JDBC_WARNING_DATA_TRUNCATED   = 2,
    JDBC_WARNING_PRECISION_LOST   = 3
} JDBCResult;

// ============================================================================
// SQL Data Types for CallableStatement
// ============================================================================
typedef enum {
    JDBC_SQL_UNKNOWN     = 0,
    JDBC_SQL_VARCHAR     = 12,
    JDBC_SQL_INTEGER     = 4,
    JDBC_SQL_BIGINT      = -5,
    JDBC_SQL_FLOAT       = 6,
    JDBC_SQL_DOUBLE      = 8,
    JDBC_SQL_DECIMAL     = 3,
    JDBC_SQL_DATE        = 91,
    JDBC_SQL_TIME        = 92,
    JDBC_SQL_TIMESTAMP   = 93,
    JDBC_SQL_BLOB        = 2004,
    JDBC_SQL_CLOB        = 2005,
    JDBC_SQL_BOOLEAN     = 16
} JDBCSqlType;

// ============================================================================
// Database Metadata Types
// ============================================================================
typedef enum {
    JDBC_META_TABLES           = 1,
    JDBC_META_COLUMNS          = 2,
    JDBC_META_PRIMARY_KEYS     = 3,
    JDBC_META_FOREIGN_KEYS     = 4,
    JDBC_META_INDEXES          = 5,
    JDBC_META_PROCEDURES       = 6,
    JDBC_META_FUNCTIONS        = 7,
    JDBC_META_SCHEMAS          = 8,
    JDBC_META_CATALOGS         = 9,
    JDBC_META_TABLE_TYPES      = 10,
    JDBC_META_TYPE_INFO        = 11,
    JDBC_META_DATABASE_INFO    = 12,
    JDBC_META_CURRENT_SCHEMA   = 13,  /* getCatalog() + getSchema() — current connection context */
    JDBC_META_VIEWS            = 14   /* getTables with type "VIEW" */
} JDBCMetadataType;

// ============================================================================
// Database Types (26 supported databases)
// ============================================================================
typedef enum {
    JDBC_DB_UNKNOWN               = 0,

    // Commercial Database Systems (1-8)
    JDBC_DB_ORACLE                = 1,
    JDBC_DB_SQLSERVER            = 2,
    JDBC_DB_MYSQL                = 3,
    JDBC_DB_POSTGRESQL           = 4,
    JDBC_DB_DB2                  = 5,
    JDBC_DB_SYBASE_ASE          = 6,
    JDBC_DB_SYBASE_IQ           = 7,
    JDBC_DB_TERADATA            = 8,

    // Korean Domestic Database Systems (9-12)
    JDBC_DB_ALTIBASE            = 9,
    JDBC_DB_TIBERO              = 10,
    JDBC_DB_CUBRID              = 11,
    JDBC_DB_GOLDILOCKS          = 12,

    // Open Source Database Systems (13-14)
    JDBC_DB_MARIADB             = 13,
    JDBC_DB_GREENPLUM           = 14,

    // Analytical Database Systems (15-16)
    JDBC_DB_TDV                 = 15,
    JDBC_DB_SUNDB               = 16,

    // Big Data Systems (17-18)
    JDBC_DB_APACHE_HIVE         = 17,
    JDBC_DB_SNOWFLAKE           = 18,

    // NoSQL Systems (19-20)
    JDBC_DB_CASSANDRA           = 19,
    JDBC_DB_MONGODB             = 20,

    // SAP Systems (21)
    JDBC_DB_SAP_HANA            = 21,

    // HPE Systems (22)
    JDBC_DB_VERTICA             = 22,

    // Embedded Database Systems (23)
    JDBC_DB_SQLITE              = 23,

    // Cloud Data Warehouse (24-25)
    JDBC_DB_REDSHIFT            = 24,   /* Amazon Redshift - PostgreSQL-compatible */
    JDBC_DB_BIGQUERY            = 25,   /* Google BigQuery - Simba JDBC */

    // Embedded/Analytical Database (26)
    JDBC_DB_DUCKDB              = 26,   /* DuckDB - In-process analytical database */

    // Time-Series Database (27)
    JDBC_DB_MACHBASE            = 27,   /* Machbase - Time-series database */

    // Search Engine Systems (28-29)
    JDBC_DB_ELASTICSEARCH       = 28,   /* Elasticsearch - Distributed search/analytics engine */
    JDBC_DB_OPENSEARCH          = 29,   /* OpenSearch - AWS fork of Elasticsearch */

    // Generic / User-defined JDBC driver (99)
    JDBC_DB_GENERIC             = 99,   /* User provides driverClassName + jdbcUrl */

    // Count of named databases (excludes GENERIC)
    JDBC_DB_TYPE_COUNT          = 30
} JDBCDatabaseType;

// ============================================================================
// Data Types
// ============================================================================
typedef enum {
    JDBC_DATA_TYPE_UNKNOWN           = 0,
    JDBC_DATA_TYPE_NULL              = 1,
    JDBC_DATA_TYPE_BOOLEAN           = 2,
    JDBC_DATA_TYPE_TINYINT           = 3,
    JDBC_DATA_TYPE_SMALLINT          = 4,
    JDBC_DATA_TYPE_INTEGER           = 5,
    JDBC_DATA_TYPE_BIGINT            = 6,
    JDBC_DATA_TYPE_FLOAT             = 7,
    JDBC_DATA_TYPE_DOUBLE            = 8,
    JDBC_DATA_TYPE_DECIMAL           = 9,
    JDBC_DATA_TYPE_NUMERIC           = 10,
    JDBC_DATA_TYPE_CHAR              = 11,
    JDBC_DATA_TYPE_VARCHAR           = 12,
    JDBC_DATA_TYPE_LONGVARCHAR       = 13,
    JDBC_DATA_TYPE_NCHAR             = 14,
    JDBC_DATA_TYPE_NVARCHAR          = 15,
    JDBC_DATA_TYPE_LONGNVARCHAR      = 16,
    JDBC_DATA_TYPE_BINARY            = 17,
    JDBC_DATA_TYPE_VARBINARY         = 18,
    JDBC_DATA_TYPE_LONGVARBINARY     = 19,
    JDBC_DATA_TYPE_DATE              = 20,
    JDBC_DATA_TYPE_TIME              = 21,
    JDBC_DATA_TYPE_TIMESTAMP         = 22,
    JDBC_DATA_TYPE_CLOB              = 23,
    JDBC_DATA_TYPE_BLOB              = 24,
    JDBC_DATA_TYPE_NCLOB             = 25,
    JDBC_DATA_TYPE_ARRAY             = 26,
    JDBC_DATA_TYPE_STRUCT            = 27,
    JDBC_DATA_TYPE_REF               = 28,
    JDBC_DATA_TYPE_JAVA_OBJECT       = 29,
    JDBC_DATA_TYPE_SQLXML            = 30,
    
    // Oracle-specific extended types (31-50)
    JDBC_DATA_TYPE_ROWID             = 31,
    JDBC_DATA_TYPE_UROWID            = 32,
    JDBC_DATA_TYPE_BFILE             = 33,
    JDBC_DATA_TYPE_XMLTYPE           = 34,
    JDBC_DATA_TYPE_REF_CURSOR        = 35,
    JDBC_DATA_TYPE_INTERVAL_YM       = 36,
    JDBC_DATA_TYPE_INTERVAL_DS       = 37,
    JDBC_DATA_TYPE_TIMESTAMP_TZ      = 38,
    JDBC_DATA_TYPE_TIMESTAMP_LTZ     = 39,
    JDBC_DATA_TYPE_OBJECT            = 40,
    JDBC_DATA_TYPE_VARRAY            = 41,
    JDBC_DATA_TYPE_NESTED_TABLE      = 42,
    JDBC_DATA_TYPE_RAW               = 43,
    JDBC_DATA_TYPE_LONG_RAW          = 44,
    JDBC_DATA_TYPE_JSON              = 45,
    JDBC_DATA_TYPE_GEOMETRY          = 46,
    JDBC_DATA_TYPE_INTERVAL          = 47,
    JDBC_DATA_TYPE_HIERARCHYID       = 48,
    JDBC_DATA_TYPE_VARIANT           = 49,
    JDBC_DATA_TYPE_ROWVERSION        = 50,

    // Additional database-specific types needed by adapters
    JDBC_DATA_TYPE_UUID              = 51,
    JDBC_DATA_TYPE_MONEY             = 52,
    JDBC_DATA_TYPE_SMALLMONEY        = 53,
    JDBC_DATA_TYPE_TEXT              = 54,
    JDBC_DATA_TYPE_NTEXT             = 55,
    JDBC_DATA_TYPE_IMAGE             = 56,
    JDBC_DATA_TYPE_REAL              = 57,
    JDBC_DATA_TYPE_UNIQUEIDENTIFIER  = 58,
    JDBC_DATA_TYPE_DATETIMEOFFSET    = 59,
    JDBC_DATA_TYPE_DATETIME2         = 60,
    JDBC_DATA_TYPE_SMALLDATETIME     = 61,
    JDBC_DATA_TYPE_ENUM              = 62,
    JDBC_DATA_TYPE_SET               = 63,
    JDBC_DATA_TYPE_MEDIUMTEXT        = 64,
    JDBC_DATA_TYPE_LONGTEXT          = 65,
    JDBC_DATA_TYPE_MEDIUMBLOB        = 66,
    JDBC_DATA_TYPE_LONGBLOB          = 67,
    JDBC_DATA_TYPE_TINYTEXT          = 68,
    JDBC_DATA_TYPE_TINYBLOB          = 69,
    JDBC_DATA_TYPE_YEAR              = 70,
    JDBC_DATA_TYPE_BIT               = 71,
    JDBC_DATA_TYPE_JSONB             = 72,
    JDBC_DATA_TYPE_HSTORE            = 73,
    JDBC_DATA_TYPE_NETWORK           = 74,
    JDBC_DATA_TYPE_RANGE             = 75,
    JDBC_DATA_TYPE_TEXT_SEARCH       = 76,
    JDBC_DATA_TYPE_CURSOR            = 77,
    JDBC_DATA_TYPE_SDO_GEOMETRY      = 78,

    // Additional missing constants from adapters
    JDBC_DATA_TYPE_QUEUE             = 79,
    JDBC_DATA_TYPE_NIBBLE            = 80,
    JDBC_DATA_TYPE_XML               = 81,
    JDBC_DATA_TYPE_COLLECTION        = 82,
    JDBC_DATA_TYPE_GEOGRAPHY         = 83,

    // MongoDB-specific BSON types (1001+)
    // Using 1001+ range to avoid conflicts with java.sql.Types (DATE=91, TIME=92, TIMESTAMP=93)
    JDBC_DATA_TYPE_OBJECTID          = 1001,  // MongoDB ObjectId (12-byte unique identifier)
    JDBC_DATA_TYPE_DECIMAL128        = 1002,  // MongoDB Decimal128 (128-bit decimal, 34 digits precision)
    JDBC_DATA_TYPE_BSON_TIMESTAMP    = 1003,  // MongoDB internal Timestamp (for replication/sharding, different from Date)
    JDBC_DATA_TYPE_BSON_REGEX        = 1004,  // BSON Regular Expression (pattern + options)
    JDBC_DATA_TYPE_JAVASCRIPT        = 1005,  // JavaScript code (executable)
    JDBC_DATA_TYPE_JAVASCRIPT_WITH_SCOPE = 1006, // JavaScript code with scope variables
    JDBC_DATA_TYPE_MINKEY            = 1007,  // BSON MinKey (for comparison operations)
    JDBC_DATA_TYPE_MAXKEY            = 1008,  // BSON MaxKey (for comparison operations)
    JDBC_DATA_TYPE_DBPOINTER         = 1009,  // DBPointer (deprecated, replaced by DBRef)
    JDBC_DATA_TYPE_BSON_UNDEFINED    = 1010,  // BSON Undefined (deprecated, use Null)
    JDBC_DATA_TYPE_BSON_SYMBOL       = 1011,  // BSON Symbol (deprecated, use String)
    JDBC_DATA_TYPE_BSON_ARRAY        = 1012,  // BSON Array (JSON array)
    JDBC_DATA_TYPE_BSON_DOCUMENT     = 1013,  // BSON Document (embedded document/object)

    // BigQuery-specific types (2001+)
    JDBC_DATA_TYPE_BQ_DATETIME       = 2001,  // BigQuery DATETIME (timezone-less, local time)

} JDBCDataType;

// ============================================================================
// Column Types (unified with JDBCDataType for consistency)
// ============================================================================
// Note: JDBCColumnType is now an alias for JDBCDataType to avoid duplication
typedef JDBCDataType JDBCColumnType;

// ============================================================================
// Column Nullable Types
// ============================================================================
typedef enum {
    JDBC_COLUMN_NO_NULLS        = 0,
    JDBC_COLUMN_NULLABLE        = 1,
    JDBC_COLUMN_NULLABLE_UNKNOWN = 2
} JDBCColumnNullable;

// ============================================================================
// Statement Types
// ============================================================================
typedef enum {
    JDBC_STATEMENT_TYPE_UNKNOWN = 0,
    JDBC_STATEMENT_TYPE_SELECT  = 1,
    JDBC_STATEMENT_TYPE_INSERT  = 2,
    JDBC_STATEMENT_TYPE_UPDATE  = 3,
    JDBC_STATEMENT_TYPE_DELETE  = 4,
    JDBC_STATEMENT_TYPE_CREATE  = 5,
    JDBC_STATEMENT_TYPE_DROP    = 6,
    JDBC_STATEMENT_TYPE_ALTER   = 7,
    JDBC_STATEMENT_TYPE_CALL    = 8,
    JDBC_STATEMENT_TYPE_OTHER   = 9
} JDBCStatementType;

// ============================================================================
// ResultSet Types
// ============================================================================
typedef enum {
    JDBC_RESULTSET_TYPE_FORWARD_ONLY = 1003,
    JDBC_RESULTSET_TYPE_SCROLL_INSENSITIVE = 1004,
    JDBC_RESULTSET_TYPE_SCROLL_SENSITIVE = 1005
} JDBCResultSetType;

// ============================================================================
// ResultSet Concurrency Types
// ============================================================================
typedef enum {
    JDBC_RESULTSET_CONCUR_READ_ONLY = 1007,
    JDBC_RESULTSET_CONCUR_UPDATABLE = 1008
} JDBCResultSetConcurrency;

#ifdef __cplusplus
}
#endif

#endif // JDBCENUMS_H
