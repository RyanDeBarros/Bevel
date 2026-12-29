function(unique_keygen)
    set(options)
    set(oneValueArgs
        INPUT_JSON
        KEYS_H
        OUTPUT_H
        OUTPUT_CPP
        NAMESPACE
        KEY_TYPE
        OUTPUT_INCLUDE
    )
    set(multiValueArgs)

    cmake_parse_arguments(
        PARSE_ARGV 0
        UNIQUE_KEYGEN
        "${options}"
        "${oneValueArgs}"
        "${multiValueArgs}"
    )
    
    set(UNIQUE_KEYGEN_SCRIPT "${CMAKE_SOURCE_DIR}/tools/unique_keygen.py")

    execute_process(
        COMMAND "${Python3_EXECUTABLE}"
                "${UNIQUE_KEYGEN_SCRIPT}"
                --input-json "${UNIQUE_KEYGEN_INPUT_JSON}"
                --keys-h "${UNIQUE_KEYGEN_KEYS_H}"
                --output-h "${UNIQUE_KEYGEN_OUTPUT_H}"
                --output-cpp "${UNIQUE_KEYGEN_OUTPUT_CPP}"
                --namespace "${UNIQUE_KEYGEN_NAMESPACE}"
                --key-type "${UNIQUE_KEYGEN_KEY_TYPE}"
                --output-include "${UNIQUE_KEYGEN_OUTPUT_INCLUDE}"

        WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"

        RESULT_VARIABLE UNIQUE_KEYGEN_RESULT
        OUTPUT_VARIABLE UNIQUE_KEYGEN_OUTPUT
        ERROR_VARIABLE UNIQUE_KEYGEN_ERROR
    )

    if(NOT UNIQUE_KEYGEN_RESULT EQUAL 0)
        message(FATAL_ERROR "Unique key generation failed:\n${UNIQUE_KEYGEN_ERROR}")
    endif()
endfunction()
