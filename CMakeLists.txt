cmake_minimum_required(VERSION 3.22)

# Static runtime: no Visual C++ redistributable needed on the target PC
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

project(ArpTest VERSION 0.1.0)

include(FetchContent)
FetchContent_Declare(JUCE
  GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
  GIT_TAG 8.0.4
  GIT_SHALLOW TRUE)
FetchContent_MakeAvailable(JUCE)

# One source, two plugin "personalities" so we can test which one Studio One accepts:
#  - ArpTestFx   : declared as an EFFECT with MIDI in/out  (for the Insert slot)
#  - ArpTestInst : declared as an INSTRUMENT with MIDI out (for its own track)
function(add_arp target product code is_synth)
  juce_add_plugin(${target}
    PRODUCT_NAME "${product}"
    COMPANY_NAME "MyPlugins"
    PLUGIN_MANUFACTURER_CODE Mypl
    PLUGIN_CODE ${code}
    FORMATS VST3
    IS_SYNTH ${is_synth}
    NEEDS_MIDI_INPUT TRUE
    NEEDS_MIDI_OUTPUT TRUE
    IS_MIDI_EFFECT FALSE
    COPY_PLUGIN_AFTER_BUILD FALSE)

  target_sources(${target} PRIVATE Source/PluginProcessor.cpp)

  target_compile_definitions(${target} PUBLIC
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0)

  target_link_libraries(${target}
    PRIVATE juce::juce_audio_utils
    PUBLIC juce::juce_recommended_config_flags
           juce::juce_recommended_warning_flags)
endfunction()

add_arp(ArpTestFx   "Arp Test FX"   ArFx FALSE)
add_arp(ArpTestInst "Arp Test Inst" ArIn TRUE)
