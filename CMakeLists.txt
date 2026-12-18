cmake_minimum_required(VERSION 3.22)
project(Fantasy VERSION 1.0.0)
set(CMAKE_CXX_STANDARD 17)
# static runtime: no VC++ redistributable needed on the target PC
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
include(FetchContent)
FetchContent_Declare(JUCE GIT_REPOSITORY https://github.com/juce-framework/JUCE.git GIT_TAG 7.0.12 GIT_SHALLOW ON)
FetchContent_MakeAvailable(JUCE)
juce_add_plugin(Fantasy
  COMPANY_NAME "Fantasy" PLUGIN_MANUFACTURER_CODE Fntz PLUGIN_CODE Fnt1
  FORMATS VST3 Standalone IS_SYNTH TRUE NEEDS_MIDI_INPUT TRUE
  PRODUCT_NAME "Fantasy" COPY_PLUGIN_AFTER_BUILD FALSE)
target_sources(Fantasy PRIVATE Source/PluginProcessor.cpp Source/PluginEditor.cpp)
# target Windows 7 API level (WINVER 0x0601)
target_compile_definitions(Fantasy PUBLIC JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0 JUCE_VST3_CAN_REPLACE_VST2=0 JUCE_USE_MP3AUDIOFORMAT=1 JUCE_USE_OGGVORBIS=1 _WIN32_WINNT=0x0601 WINVER=0x0601)
target_link_libraries(Fantasy PRIVATE juce::juce_audio_utils juce::juce_dsp
  juce::juce_recommended_config_flags juce::juce_recommended_warning_flags)
