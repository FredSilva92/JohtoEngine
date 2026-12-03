add_library(johtoengine_core)

target_sources(johtoengine_core
    PRIVATE
        src/Engine.cpp
        src/Input.cpp
        src/Log.cpp
        src/Time.cpp
        src/Window.cpp
)

target_include_directories(johtoengine_core
    PUBLIC
        include
)

target_link_libraries(johtoengine_core
    PUBLIC
        ${SDL2_TARGET}
        johtoengine_rendering
    PRIVATE
        ${GLAD_TARGET}
        ${GLM_TARGET}
)

target_compile_options(johtoengine_core
    PRIVATE
        $<$<CXX_COMPILER_ID:MSVC>:/W4 /permissive->
        $<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-Wall -Wextra -Wpedantic>
)

target_compile_definitions(johtoengine_core
    PUBLIC
        SDL_MAIN_HANDLED
)