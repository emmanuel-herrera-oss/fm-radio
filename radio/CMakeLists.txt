add_library(radio STATIC fir_filter.cpp radio.cpp seek.cpp
    seek.h filters.h fir_filter.h radio.h
    sound.h sound.cpp
    constants.h

)
target_include_directories(radio PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_compile_features(radio PRIVATE cxx_std_20)
target_link_libraries(radio PRIVATE rtlsdr)
