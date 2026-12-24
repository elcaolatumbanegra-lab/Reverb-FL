cmake_minimum_required(VERSION 3.22)
project(ReverbFL VERSION 1.0.0 LANGUAGES C CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
if(DEFINED JUCE_DIR_LOCAL)
  add_subdirectory(${JUCE_DIR_LOCAL} JUCE)
else()
  include(FetchContent)
  FetchContent_Declare(JUCE GIT_REPOSITORY https://github.com/juce-framework/JUCE.git GIT_TAG 8.0.6 GIT_SHALLOW TRUE)
  FetchContent_MakeAvailable(JUCE)
endif()
juce_add_plugin(ReverbFL
  PRODUCT_NAME "Reverb FL" COMPANY_NAME "ReverbFL"
  PLUGIN_MANUFACTURER_CODE Rvfl PLUGIN_CODE Rvb1
  FORMATS VST3 VST3_CATEGORIES Fx Reverb
  IS_SYNTH FALSE NEEDS_MIDI_INPUT FALSE)
target_sources(ReverbFL PRIVATE Source/PluginProcessor.cpp Source/PluginEditor.cpp)
target_compile_definitions(ReverbFL PUBLIC JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0 JUCE_VST3_CAN_REPLACE_VST2=0)
target_link_libraries(ReverbFL PRIVATE juce::juce_audio_utils juce::juce_dsp
  PUBLIC juce::juce_recommended_config_flags)
option(BUILD_TESTS "Pruebas" OFF)
if(BUILD_TESTS)
  juce_add_console_app(Test)
  target_sources(Test PRIVATE Test.cpp)
  target_link_libraries(Test PRIVATE ReverbFL)
  target_include_directories(Test PRIVATE Source $<TARGET_PROPERTY:ReverbFL,INCLUDE_DIRECTORIES>)
  target_compile_definitions(Test PRIVATE $<TARGET_PROPERTY:ReverbFL,COMPILE_DEFINITIONS>)
endif()
