set(NAME "StarfighterAllianceEngine")
include(${PROJECT_SOURCE_DIR}/cmake/StaticAnalyzers.cmake)

add_library(
    ${NAME}
    ./concurrency/ThreadPool.cpp
    ./core/FontMap.cpp
    ./core/ParticleGenerator.cpp
    ./core/Shader.cpp
    ./core/Texture.cpp
    ./external/stb_image_impl.cpp
    ./physics/Intersections.cpp
    ./rendering/Renderer.cpp
    ./rendering/RenderQueue.cpp
    ./rendering/pipelines/BasicSpritePipeline.cpp
    ./rendering/pipelines/BasicTextPipeline.cpp
    ./resourceManagement/ResourceContext.cpp
    ./resourceManagement/ResourceLoader.cpp
    ./screens/MenuScreen.cpp
    ./screens/ScreenStack.cpp
    ./screens/SelectionScreen.cpp
    ./utility/GLFWWindow.cpp
    ./utility/json/JsonReader.cpp
    ./utility/userInput/InputController.cpp
)

target_sources(
    ${NAME}
    PRIVATE
        FILE_SET HEADERS
            FILES
                ./concurrency/AsyncValue.hpp
                ./concurrency/BlockingQueue.hpp
                ./concurrency/ThreadPool.hpp
                ./concurrency/Threading.hpp
                ./config/SpaceshipColor.hpp
                ./config/SpaceshipType.hpp
                ./core/FontMap.hpp
                ./core/ParticleGenerator.hpp
                ./core/Shader.hpp
                ./core/ServiceView.hpp
                ./core/Texture.hpp
                ./core/TextureView.hpp
                ./core/Utility.hpp
                ./entities/components/Transform.hpp
                ./entities/interfaces/ICollidable.hpp
                ./entities/interfaces/IRenderable.hpp
                ./entities/interfaces/IUpdateable.hpp
                ./physics/Intersections.hpp
                ./physics/Shape.hpp
                ./rendering/IRenderSubmitter.hpp
                ./rendering/SpriteAppearance.hpp
                ./rendering/Renderer.hpp
                ./rendering/RenderCommand.hpp
                ./rendering/RenderContext.hpp
                ./rendering/RenderExecutor.hpp
                ./rendering/RenderQueue.hpp
                ./rendering/pipelines/IRenderPipeline.hpp
                ./rendering/pipelines/ISpritePipeline.hpp
                ./rendering/pipelines/ITextPipeline.hpp
                ./rendering/pipelines/BasicSpritePipeline.hpp
                ./rendering/pipelines/BasicTextPipeline.hpp
                ./resourceManagement/BlockingResourceLoader.hpp
                ./resourceManagement/IntermediateResourceData.hpp
                ./resourceManagement/ResourceCache.hpp
                ./resourceManagement/ResourceContext.hpp
                ./resourceManagement/ResourceError.hpp
                ./resourceManagement/ResourceHandle.hpp
                ./resourceManagement/ResourceLoader.hpp
                ./resourceManagement/ResourceRequest.hpp
                ./resourceManagement/ResourceTicket.hpp
                ./resourceManagement/interfaces/IBlockingResourceRequester.hpp
                ./resourceManagement/interfaces/IResourceRequester.hpp
                ./screens/GameSession.hpp
                ./screens/IScreen.hpp
                ./screens/IScreenContext.hpp
                ./screens/MenuScreen.hpp
                ./screens/ScreenCommand.hpp
                ./screens/ScreenStack.hpp
                ./screens/SelectionScreen.hpp
                ./utility/GLFWWindow.hpp
                ./utility/IWindow.hpp
                ./utility/PreCondition.hpp
                ./utility/concepts/ParameterPackContains.hpp
                ./utility/concepts/ParameterPackUniqueTypes.hpp
                ./utility/concepts/ResourceRequest.hpp
                ./utility/concepts/VariantAlternative.hpp
                ./utility/exceptions/Exception.hpp
                ./utility/exceptions/ResourceUnavailableException.hpp
                ./utility/exceptions/WindowCreationException.hpp
                ./utility/json/JsonError.hpp
                ./utility/json/JsonReader.hpp
                ./utility/json/ValidationError.hpp
                ./utility/json/ValidationResult.hpp
                ./utility/userInput/InputController.hpp
                ./utility/userInput/InputEvent.hpp
)

target_compile_features(${NAME} PRIVATE cxx_std_23)

if(MSVC)
    target_compile_options(
        ${NAME}
        PRIVATE /external:W0 /external:anglebrackets /external:templates-
    )
endif()

target_compile_options(
    ${NAME}
    INTERFACE $<$<COMPILE_LANGUAGE:CXX>:${PROJECT_WARNINGS}>
)

target_link_libraries(
    ${NAME}
    PUBLIC Glad2CMake::glad2cmake glfw glm::glm spdlog::spdlog
    PRIVATE
        OpenGL::GL
        SQLiteCpp
        Freetype::Freetype
        nlohmann_json::nlohmann_json
        valijson
        fmt::fmt
)
target_include_directories(
    ${NAME}
    PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}
    PRIVATE ${Stb_INCLUDE_DIR}
)
