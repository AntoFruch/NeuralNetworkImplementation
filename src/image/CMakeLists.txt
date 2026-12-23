include(FetchContent)

FetchContent_Declare(stb
        GIT_REPOSITORY https://github.com/nothings/stb.git
        GIT_TAG master
        GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(stb)

add_library(image STATIC ImageToPixels.cpp ImageToPixels.h)
target_include_directories(image PUBLIC ${CMAKE_CURRENT_SOURCE_DIR} PRIVATE ${stb_SOURCE_DIR})
