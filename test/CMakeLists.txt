include(FetchContent)

FetchContent_Declare(
    Catch2
    GIT_REPOSITORY https://github.com/catchorg/Catch2
    GIT_TAG v3.15.0
    GIT_SHALLOW ON
    FIND_PACKAGE_ARGS
)
FetchContent_MakeAvailable(Catch2)

include(CTest)

function(morsel_add_test test_name)
    set(target_name morsel_${test_name}_test)
    add_executable(${target_name} ${test_name}.cpp)
    target_link_libraries(${target_name} PRIVATE morsel::morsel Catch2::Catch2WithMain)
    add_test(NAME ${target_name} COMMAND ${target_name})
endfunction()

morsel_add_test(basic)
