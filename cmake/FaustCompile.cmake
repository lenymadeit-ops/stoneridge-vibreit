# Faust C++ codegen helper for Stoneridge Vibreit.
# Uses pre-generated headers in src/dsp/generated/ by default so CI, WASM,
# and DAW builds succeed without requiring Faust on the machine.
# Enable -DVIBREIT_REGENERATE_FAUST=ON when editing dsp/*.dsp sources.

option(VIBREIT_REGENERATE_FAUST "Regenerate C++ DSP headers from dsp/*.dsp using Faust" OFF)

find_program(FAUST_EXECUTABLE
    NAMES faust faust.exe
    HINTS
        "$ENV{LOCALAPPDATA}/Faust/bin"
        "C:/Program Files/Faust/bin"
        "${CMAKE_CURRENT_LIST_DIR}/../tools/faust/bin"
)

set(VIBREIT_FAUST_MODE "-scal" CACHE STRING "Faust codegen mode (-scal recommended for MSVC)")

function(add_faust_dsp)
    cmake_parse_arguments(ARG "" "NAME;DSP;OUT_HEADER" "" ${ARGN})
    if(NOT ARG_NAME OR NOT ARG_DSP OR NOT ARG_OUT_HEADER)
        message(FATAL_ERROR "add_faust_dsp requires NAME, DSP, and OUT_HEADER")
    endif()

    set(_checked_in "${CMAKE_CURRENT_SOURCE_DIR}/src/dsp/generated/${ARG_NAME}.h")

    if(NOT VIBREIT_REGENERATE_FAUST AND EXISTS "${_checked_in}")
        set(${ARG_OUT_HEADER} "${_checked_in}" PARENT_SCOPE)
        return()
    endif()

    if(NOT FAUST_EXECUTABLE)
        message(FATAL_ERROR
            "Missing pre-generated ${_checked_in} and Faust compiler (faust.exe) was not found. "
            "Install Faust 2.88.0+ or restore src/dsp/generated/*.h.")
    endif()

    get_filename_component(_dsp_abs "${CMAKE_CURRENT_SOURCE_DIR}/${ARG_DSP}" ABSOLUTE)
    set(_gen_dir "${CMAKE_CURRENT_BINARY_DIR}/generated")
    file(MAKE_DIRECTORY "${_gen_dir}")
    set(_out_h "${_gen_dir}/${ARG_NAME}.h")

    set(_mode_flags ${VIBREIT_FAUST_MODE})
    if(VIBREIT_FAUST_MODE STREQUAL "-vec")
        list(APPEND _mode_flags -lv 1 -vs 32)
    endif()

    add_custom_command(
        OUTPUT "${_out_h}"
        COMMAND "${FAUST_EXECUTABLE}"
            -lang cpp
            -cn "${ARG_NAME}"
            ${_mode_flags}
            -ftz 0
            -I "${CMAKE_CURRENT_SOURCE_DIR}/dsp/lib"
            -o "${_out_h}"
            "${_dsp_abs}"
        DEPENDS
            "${_dsp_abs}"
            "${CMAKE_CURRENT_SOURCE_DIR}/dsp/lib/bio_common.lib"
        COMMENT "Faust compiling ${ARG_NAME} from ${ARG_DSP} (${VIBREIT_FAUST_MODE})"
        VERBATIM
    )

    set(${ARG_OUT_HEADER} "${_out_h}" PARENT_SCOPE)
endfunction()
