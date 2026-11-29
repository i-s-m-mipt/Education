################################################################################################

cmake_minimum_required(VERSION 3.28)

################################################################################################

project(examples VERSION 24.02.06 LANGUAGES CXX)

################################################################################################

set(CMAKE_CXX_STANDARD 23)

set(CMAKE_CXX_STANDARD_REQUIRED True)

set(CMAKE_CXX_EXTENSIONS OFF)

################################################################################################

add_compile_options("$<$<COMPILE_LANGUAGE:CXX>:-Wall;-Wextra;-Wpedantic>")

################################################################################################

set(Boost_USE_STATIC_LIBS    ON)

set(Boost_USE_STATIC_RUNTIME ON)

################################################################################################

find_package(Boost 1.90 REQUIRED COMPONENTS

    filesystem
    locale
    log
    program_options
    python312
    timer
    unit_test_framework
)

################################################################################################

find_package(glog          REQUIRED COMPONENTS)
find_package(GTest         REQUIRED COMPONENTS)
find_package(benchmark     REQUIRED COMPONENTS)
find_package(Python3       REQUIRED COMPONENTS Interpreter Development)
find_package(ICU           REQUIRED COMPONENTS i18n uc)
find_package(nlohmann_json REQUIRED COMPONENTS)
find_package(PDFHummus     REQUIRED COMPONENTS)
find_package(zipper        REQUIRED COMPONENTS)
find_package(libpqxx       REQUIRED COMPONENTS)
find_package(TBB           REQUIRED COMPONENTS)
find_package(OpenSSL       REQUIRED COMPONENTS SSL Crypto)

################################################################################################

set(debug

    01.02
    01.03

    02.01
    02.02
    02.03
    02.04
    02.05
    02.06
    02.07
    02.08
    02.09
    02.10
    02.11
    02.12
    02.13
    02.14
    02.15
    02.16
    02.17
    02.18
    02.19
    02.20
    02.21
    02.22
    02.23
    02.24
    02.25
    02.26
    02.27
    02.28
    02.29
    02.30
    02.31
    02.32
    02.33
    02.34
    02.35
    02.36
    02.37
    02.38
    02.39
    02.40
    02.42
    02.43
    02.44
    02.45

    03.01
    03.02
    03.03
    03.04
    03.05
    03.06
    03.07
    03.08
    03.09
    03.10
    03.11
    03.12
    03.13
    03.14
    03.15
    03.16
    03.17
    03.18
    03.19
    03.20
    03.21
    03.22
    03.24
    03.25
    03.26
    03.27
    03.28
    03.29
    03.30
    03.31
    03.32
    03.33
    03.34
    03.35
    03.36
    03.37

    04.01
    04.02
    04.03
    04.04
    04.05
    04.06
    04.07
    04.08
    04.09
    04.10
    04.11
    04.12
    04.13
    04.14
    04.15
    04.16
    04.17
    04.18
    04.19
    04.20
    04.21
    04.22
    04.23
    04.24
    04.25
    04.26
    04.27
    04.28
    04.29
    04.30
    04.31
    04.32
    04.33
    04.34
    04.35
    04.36
    04.37
    04.38
    04.39
    04.40

    05.01
    05.02
    05.03
    05.04
    05.05
    05.06
    05.07
    05.08
    05.09
    05.10
    05.11
    05.12
    05.13
    05.14
    05.15
    05.16
    05.17
    05.18
    05.19
    05.20

    06.02
    06.03
    06.04
    06.16

    07.01
    07.02
    07.03
    07.04
    07.05
    07.06
    07.07
    07.08
    07.09
    07.10
    07.11
    07.12

    08.01
    08.02
    08.03
    08.04
    08.06
    08.07
    08.09
    08.10
    08.11
    08.13
    08.14
    08.15
    08.16
    08.19
    08.20
    08.21
    08.22
    08.23
    08.24
    08.28
    08.29
    08.30
    08.35
    08.36
    08.37
    08.38

    09.01
    09.02
    09.03
    09.04
    09.05
    09.06
    09.07
    09.08
    09.09
    09.10
    09.11
    09.12
    09.13
    09.14
    09.16
    09.17
    09.18
    09.19
    09.21
    09.22
    09.23
    09.24
    09.26
    09.27
    09.28
    09.34
    09.35

    10.01
    10.02
    10.03
    10.04
    10.05
    10.06
    10.07
    10.08
    10.09
    10.10
    10.12
    10.13
    10.14
    10.15
    10.16
    10.17
    10.18
    10.19
    10.20
    10.21
    10.22
    10.23
    10.24
    10.25
    10.26
    10.27
    10.28
    10.30
    10.33
    10.34
    10.38
    10.40
    10.41
    10.43
    10.44
    10.45
    10.46

    11.01
    11.02
    11.03
    11.04
    11.05
    11.06
    11.07
    11.08
    11.10
    11.11
    11.12
    11.13
    11.14
    11.15
    11.16
    11.17
    11.18
    11.19
    11.20
    11.21
    11.22
    11.23
    11.24
    11.25
    11.26
    11.27
    11.28
    11.29
    11.30
    11.31
    11.32

    12.01
    12.02
    12.03
    12.05
    12.06
    12.07
    12.08
    12.09
    12.10
    12.12
    12.13
    12.14
    12.15
    12.16
    12.17
    12.18
    12.19
    12.20
    12.21
    12.22
    12.23
    12.24
    12.25
    12.26

    13.02
    13.03
    13.04
    13.05
    13.06
    13.07
    13.08
    13.09
    13.10
    13.11
    13.12
    13.13
    13.14
    13.15
    13.16
    13.17
    13.18
    13.19

    14.02
    14.03
    14.04
    14.05
    14.06
    14.07
    14.08
    14.09
    14.10
    14.11
    14.12
    14.13
    14.15
    14.16
    14.17
    14.18
    14.19
    14.20
    14.21
    14.22
    14.23
    14.24
    14.25
    14.26
    14.27
    14.36
    14.39
    14.40
    14.42
    14.43
    14.44
    14.47
    14.49
    14.51
    14.52
    14.53
    14.54
    14.56
    14.57
    14.58
    14.59
    14.60

    15.08
    15.09
    15.10
    15.12
    15.17
)

################################################################################################

foreach(entry IN LISTS debug)

    add_executable         (${entry} source/${entry}.cpp)

    target_compile_options (${entry} PRIVATE -O0)

    target_link_libraries  (${entry} PRIVATE Boost::headers TBB::tbb)

endforeach()

################################################################################################

add_executable             (02.41 source/02.41.cpp)

target_compile_options     (02.41 PRIVATE -O0 -m32)

target_link_options        (02.41 PRIVATE -m32)

################################################################################################

add_executable             (06.11 source/06.10.cpp source/06.11.cpp)

target_compile_options     (06.11 PRIVATE -O0)

################################################################################################

add_executable             (06.17 source/06.17.cpp)

target_include_directories (06.17 PRIVATE ${CMAKE_SOURCE_DIR}/../library_v1/source/)

target_compile_options     (06.17 PRIVATE -O0)

target_link_libraries      (06.17 PRIVATE ${CMAKE_SOURCE_DIR}/../../libraries/libstatic.a)

target_link_libraries      (06.17 PRIVATE Boost::headers Boost::filesystem)

################################################################################################

add_executable             (07.13 source/07.13.cpp)

target_compile_options     (07.13 PRIVATE -O0 -fno-omit-frame-pointer -g)

target_link_libraries      (07.13 PRIVATE stdc++exp)

################################################################################################

add_executable             (07.14 source/07.14.cpp)

target_compile_options     (07.14 PRIVATE -O0 -fno-omit-frame-pointer -ggdb)

################################################################################################

add_executable             (07.15.01 source/07.15.cpp)

target_compile_options     (07.15.01 PRIVATE -O0 -fno-omit-frame-pointer -g -fsanitize=address)

target_link_options        (07.15.01 PRIVATE -fsanitize=address)

################################################################################################

add_executable             (07.15.02 source/07.15.cpp)

target_compile_options     (07.15.02 PRIVATE -O0 -fno-omit-frame-pointer)

################################################################################################

add_executable             (07.19 source/07.19.cpp)

target_compile_options     (07.19 PRIVATE -O0)

target_link_libraries      (07.19 PRIVATE Boost::log)

################################################################################################

add_executable             (07.20 source/07.20.cpp)

target_compile_options     (07.20 PRIVATE -O0)

target_link_libraries      (07.20 PRIVATE glog::glog)

################################################################################################

add_executable             (07.21 source/07.21.cpp)

target_compile_options     (07.21 PRIVATE -O0)

target_link_libraries      (07.21 PRIVATE Boost::unit_test_framework)

################################################################################################

add_executable             (07.22 source/07.22.cpp)

target_compile_options     (07.22 PRIVATE -O0)

target_link_libraries      (07.22 PRIVATE GTest::gtest_main)

################################################################################################

add_executable             (08.18 source/08.18.cpp)

target_compile_options     (08.18 PRIVATE -O0)

target_link_libraries      (08.18 PRIVATE Boost::python312 Python3::Python)

################################################################################################

add_executable             (09.15 source/09.15.cpp)

target_compile_options     (09.15 PRIVATE -O0)

target_compile_definitions (09.15 PRIVATE _GLIBCXX_DEBUG)

################################################################################################

add_executable             (12.04 source/12.04.cpp)

target_compile_options     (12.04 PRIVATE -O0)

target_link_libraries      (12.04 PRIVATE Boost::locale ICU::i18n ICU::uc)

################################################################################################

add_executable             (13.20 source/13.20.cpp)

target_compile_options     (13.20 PRIVATE -O0)

target_link_libraries      (13.20 PRIVATE nlohmann_json::nlohmann_json)

################################################################################################

add_executable             (13.21 source/13.21.cpp)

target_compile_options     (13.21 PRIVATE -O0)

target_link_libraries      (13.21 PRIVATE PDFHummus::PDFWriter)

################################################################################################

add_executable             (13.22 source/13.22.cpp)

target_compile_options     (13.22 PRIVATE -O0)

target_link_libraries      (13.22 PRIVATE zipper::zipper)

################################################################################################

add_executable             (13.23 source/13.23.cpp)

target_compile_options     (13.23 PRIVATE -O0)

target_link_libraries      (13.23 PRIVATE libpqxx::pqxx)

################################################################################################

add_executable             (14.37 source/14.37.cpp)

target_compile_options     (14.37 PRIVATE -O0)

target_link_libraries      (14.37 PRIVATE TBB::tbb /usr/lib/gcc/x86_64-linux-gnu/16/libatomic.a)

################################################################################################

add_executable             (14.55 source/14.55.cpp)

target_compile_options     (14.55 PRIVATE -O0)

target_link_libraries      (14.55 PRIVATE Boost::program_options)

################################################################################################

add_executable             (15.18 source/15.18.cpp)

target_compile_options     (15.18 PRIVATE -O0)

target_link_libraries      (15.18 PRIVATE OpenSSL::SSL OpenSSL::Crypto)

################################################################################################

add_executable             (15.19 source/15.19.cpp)

target_compile_options     (15.19 PRIVATE -O0)

target_link_libraries      (15.19 PRIVATE OpenSSL::SSL OpenSSL::Crypto)

################################################################################################

set(release

    07.23

    08.05
    08.08
    08.25
    08.26
    08.27
    08.31
    08.33

    09.20
    09.25
    09.29
    09.30
    09.31
    09.32
    09.33
    09.36

    10.11
    10.29
    10.31
    10.32
    10.35
    10.36
    10.37
    10.39

    11.09

    12.11

    14.14
    14.41
    14.45
    14.46
    14.48
    14.50
)

################################################################################################

foreach(entry IN LISTS release)

    add_executable         (${entry} source/${entry}.cpp)

    target_compile_options (${entry} PRIVATE -O3)

    target_link_libraries  (${entry} PRIVATE Boost::headers benchmark::benchmark TBB::tbb)

endforeach()

################################################################################################

add_executable             (07.16 source/07.16.cpp)

target_compile_options     (07.16 PRIVATE -O3 -fno-omit-frame-pointer -g)

################################################################################################

add_executable             (07.17 source/07.17.cpp)

target_compile_options     (07.17 PRIVATE -O3 -fno-omit-frame-pointer -g)

################################################################################################

add_executable             (08.32 source/08.32.cpp)

target_compile_options     (08.32 PRIVATE -O3)

target_link_libraries      (08.32 PRIVATE Boost::timer)

################################################################################################

add_executable             (10.42 source/10.42.cpp)

target_compile_options     (10.42 PRIVATE -O3)

target_link_libraries      (10.42 PRIVATE Boost::python312 Python3::Python)

################################################################################################

add_executable             (14.38 source/14.38.cpp)

target_compile_options     (14.38 PRIVATE -O3)

target_link_libraries      (14.38 PRIVATE benchmark::benchmark)

target_link_libraries      (14.38 PRIVATE TBB::tbb /usr/lib/gcc/x86_64-linux-gnu/16/libatomic.a)

################################################################################################