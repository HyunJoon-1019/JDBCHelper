#pragma once

#include "JDBCDefines.h"
#include <jni.h>
#include <string>

namespace JDBCHelper {

// Simple JNI helper functions
class JDBCJNIHelper {
public:
    static std::string jstringToString(JNIEnv* env, jstring jstr);
    static jstring stringToJstring(JNIEnv* env, const std::string& str);
    static bool checkJNIException(JNIEnv* env);
    static void clearJNIException(JNIEnv* env);
};

} // namespace JDBCHelper