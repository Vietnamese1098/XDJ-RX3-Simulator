plugins {
    id("com.android.application")
}

android {
    namespace = "com.pioneer.xdjrx3"
    compileSdk = 37
    ndkVersion = "31.0.16996043"

    defaultConfig {
        applicationId = "com.pioneer.xdjrx3"
        minSdk = 30
        targetSdk = 37
        versionCode = 1
        versionName = "0.1 Alpha"

        ndk {
            abiFilters += "arm64-v8a"
        }

        externalNativeBuild {
            cmake {
                cppFlags += "-std=c++20"
            }
        }
    }

    externalNativeBuild {
        cmake {
            path = file("../../engine/CMakeLists.txt")
        }
    }

    buildTypes {
        debug {
            applicationIdSuffix = ".debug"
        }

        release {
            isMinifyEnabled = false
        }
    }

    compileOptions {
        sourceCompatibility = JavaVersion.VERSION_17
        targetCompatibility = JavaVersion.VERSION_17
    }
}
