cmake_minimum_required(VERSION 3.22)
project(RebelsRig VERSION 0.1.0 LANGUAGES C CXX)
set(CMAKE_CXX_STANDARD 17)
option(RIG_BUILD_TESTS "Build the headless DSP test" OFF)
include(FetchContent)
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/JUCE/CMakeLists.txt")
  add_subdirectory(JUCE)
else()
  FetchContent_Declare(JUCE GIT_REPOSITORY https://github.com/juce-framework/JUCE.git GIT_TAG 8.0.12 GIT_SHALLOW TRUE)
  FetchContent_MakeAvailable(JUCE)
endif()
set(formats VST3 Standalone)
if(APPLE)
  list(APPEND formats AU)
endif()
juce_add_plugin(RebelsRig
  COMPANY_NAME "Rebels Under Rain"
  BUNDLE_ID com.rebelsunderrain.rig
  PLUGIN_MANUFACTURER_CODE Rbur
  PLUGIN_CODE Rbrg
  FORMATS ${formats}
  PRODUCT_NAME "REBELS Rig"
  IS_SYNTH FALSE
  NEEDS_MIDI_INPUT FALSE
  NEEDS_MIDI_OUTPUT FALSE
  MICROPHONE_PERMISSION_ENABLED TRUE
  MICROPHONE_PERMISSION_TEXT "Audio input for bass processing")
juce_add_binary_data(RigAssets SOURCES Assets/logo.png)
target_sources(RebelsRig PRIVATE Source/RigProcessor.cpp Source/RigEditor.cpp)
target_compile_definitions(RebelsRig PUBLIC JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0 JUCE_VST3_CAN_REPLACE_VST2=0)
target_link_libraries(RebelsRig
  PRIVATE RigAssets juce::juce_audio_utils juce::juce_dsp
  PUBLIC juce::juce_recommended_config_flags juce::juce_recommended_warning_flags)

if(RIG_BUILD_TESTS)
  juce_add_console_app(RigTest PRODUCT_NAME "RigTest")
  target_sources(RigTest PRIVATE tests/RigTest.cpp Source/RigProcessor.cpp Source/RigEditor.cpp)
  target_include_directories(RigTest PRIVATE Source)
  target_compile_definitions(RigTest PUBLIC JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0 JUCE_STANDALONE_APPLICATION=0 JUCE_MODAL_LOOPS_PERMITTED=1)
  target_link_libraries(RigTest PRIVATE RigAssets juce::juce_audio_utils juce::juce_dsp juce::juce_recommended_config_flags)
endif()
