#pragma once

/**
 * @file JDBCSQLTypes.h
 * @brief SQL type constants and utilities
 */

#ifndef JDBCSQLTYPES_H
#define JDBCSQLTYPES_H

#include "JDBCDefines.h"

#ifdef __cplusplus
extern "C" {
#endif

// SQL Type constants (matching java.sql.Types)
#define JDBC_SQL_NULL            0
#define JDBC_SQL_CHAR            1
#define JDBC_SQL_NUMERIC         2
#define JDBC_SQL_DECIMAL         3
#define JDBC_SQL_INTEGER         4
#define JDBC_SQL_SMALLINT        5
#define JDBC_SQL_FLOAT           6
#define JDBC_SQL_REAL            7
#define JDBC_SQL_DOUBLE          8
#define JDBC_SQL_VARCHAR         12
#define JDBC_SQL_LONGVARCHAR     -1
#define JDBC_SQL_BOOLEAN         16
#define JDBC_SQL_DATE            91
#define JDBC_SQL_TIME            92
#define JDBC_SQL_TIMESTAMP       93
#define JDBC_SQL_BINARY          -2
#define JDBC_SQL_VARBINARY       -3
#define JDBC_SQL_LONGVARBINARY   -4
#define JDBC_SQL_BIGINT          -5
#define JDBC_SQL_TINYINT         -6
#define JDBC_SQL_BIT             -7
#define JDBC_SQL_CLOB            2005
#define JDBC_SQL_BLOB            2004
#define JDBC_SQL_ARRAY           2003
#define JDBC_SQL_STRUCT          2002
#define JDBC_SQL_REF             2006
#define JDBC_SQL_JAVA_OBJECT     2000
#define JDBC_SQL_SQLXML          2009

// Extended SQL type constants
#define JDBC_SQL_NCHAR           -15
#define JDBC_SQL_NVARCHAR        -9
#define JDBC_SQL_NCLOB           2011
#define JDBC_SQL_ROWID           -8
#define JDBC_SQL_JSON            -16
#define JDBC_SQL_OTHER           1111
#define JDBC_SQL_TIMESTAMP_WITH_TIMEZONE 2014
#define JDBC_SQL_INTERVAL_YEAR_TO_MONTH  -103
#define JDBC_SQL_INTERVAL_DAY_TO_SECOND  -104

// Database-specific type constants
#define JDBC_SQL_ORACLE_CURSOR   -10
#define JDBC_SQL_ORACLE_BFILE    -13
#define JDBC_SQL_ORACLE_ROWID    -8
#define JDBC_SQL_REF_CURSOR      -10

#ifdef __cplusplus
}
#endif

#endif // JDBCSQLTYPES_H