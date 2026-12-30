function(keygen)
    set(options)
    set(oneValueArgs
        INPUT_JSON
        KEYS_H
        OUTPUT_H
        OUTPUT_CPP
        QRC_PATH
        NAMESPACE
        KEY_TYPE
        VALUE_TYPE
        VALUE_DECLARATION
        OUTPUT_INCLUDE
        VALUE_CTOR
    )
    set(multiValueArgs
        CPP_INCLUDES
    )

    cmake_parse_arguments(
        PARSE_ARGV 0
        KEYGEN
        "${options}"
        "${oneValueArgs}"
        "${multiValueArgs}"
    )
    
    set(KEYGEN_SCRIPT "${CMAKE_SOURCE_DIR}/tools/keygen.py")

    execute_process(
        COMMAND "${Python3_EXECUTABLE}"
                "${KEYGEN_SCRIPT}"
                --input-json "${KEYGEN_INPUT_JSON}"
                --keys-h "${KEYGEN_KEYS_H}"
                --output-h "${KEYGEN_OUTPUT_H}"
                --output-cpp "${KEYGEN_OUTPUT_CPP}"
                --qrc-path "${KEYGEN_QRC_PATH}"
                --namespace "${KEYGEN_NAMESPACE}"
                --key-type "${KEYGEN_KEY_TYPE}"
                --value-type "${KEYGEN_VALUE_TYPE}"
                --value-declaration "${KEYGEN_VALUE_DECLARATION}"
                --output-include "${KEYGEN_OUTPUT_INCLUDE}"
                --cpp-includes ${KEYGEN_CPP_INCLUDES}
                --value-ctor "${KEYGEN_VALUE_CTOR}"

        WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"

        RESULT_VARIABLE KEYGEN_RESULT
        OUTPUT_VARIABLE KEYGEN_OUTPUT
        ERROR_VARIABLE KEYGEN_ERROR
    )

    if(NOT KEYGEN_RESULT EQUAL 0)
        message(FATAL_ERROR "Key generation failed:\n${KEYGEN_ERROR}")
    endif()
endfunction()
