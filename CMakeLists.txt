cmake_minimum_required(VERSION 3.22)
project(DocArtStudioPro VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)
FetchContent_Declare(
    JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG 8.0.6
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(JUCE)

juce_add_gui_app(DocArtStudioPro
    PRODUCT_NAME "DOC ART STUDIO PRO"
    COMPANY_NAME "DOC ART"
    BUNDLE_ID "com.docart.studiopro"
    VERSION ${PROJECT_VERSION}
)

target_sources(DocArtStudioPro PRIVATE
    Source/Main.cpp
    Source/MainComponent.cpp
)

target_compile_definitions(DocArtStudioPro PRIVATE
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_APPLICATION_NAME_STRING="$<TARGET_PROPERTY:DocArtStudioPro,JUCE_PRODUCT_NAME>"
    JUCE_APPLICATION_VERSION_STRING="$<TARGET_PROPERTY:DocArtStudioPro,JUCE_VERSION>"
)

target_link_libraries(DocArtStudioPro PRIVATE
    juce::juce_gui_extra
    juce::juce_audio_utils
    juce::juce_recommended_config_flags
    juce::juce_recommended_lto_flags
    juce::juce_recommended_warning_flags
)

if(APPLE)
    set_target_properties(DocArtStudioPro PROPERTIES
        MACOSX_BUNDLE TRUE
        XCODE_ATTRIBUTE_MACOSX_DEPLOYMENT_TARGET "11.0"
        XCODE_ATTRIBUTE_CODE_SIGNING_ALLOWED "NO"
    )
endif()
