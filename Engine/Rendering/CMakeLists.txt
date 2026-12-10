add_library(johtoengine_rendering)

target_sources(johtoengine_rendering
    PRIVATE
        src/Renderer.cpp
        src/Shader.cpp
        src/VertexArray.cpp
        src/VertexBuffer.cpp
        src/IndexBuffer.cpp
        src/Transform.cpp
        src/Camera.cpp
)

target_include_directories(johtoengine_rendering
    PUBLIC
        include
)

target_link_libraries(johtoengine_rendering
    PUBLIC
        ${GLAD_TARGET}
        ${GLM_TARGET}
)

target_compile_options(johtoengine_rendering
    PRIVATE
        $<$<CXX_COMPILER_ID:MSVC>:/W4 /permissive->
        $<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-Wall -Wextra -Wpedantic>
)