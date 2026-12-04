#include "core/Shader.hpp"
#include "rendering/GenericRenderExecutor.hpp"
#include "rendering/Renderer.hpp"
#include "rendering/pipelines/BasicSpritePipeline.hpp"
#include "rendering/pipelines/BasicTextPipeline.hpp"
#include "screens/GameSession.hpp"
#include "screens/MenuScreen.hpp"
#include "screens/ScreenCommand.hpp"
#include "screens/ScreenStack.hpp"
#include "utility/GLFWWindow.hpp"
#include "utility/userInput/InputController.hpp"
#include "utility/userInput/InputEvent.hpp"

#include <GLFW/glfw3.h>
#include <glad/gl.h>

#include <filesystem>
#include <fstream>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>

namespace
{

constexpr auto WINDOW_WIDTH{ 900 };
constexpr auto WINDOW_HEIGHT{ 700 };

std::string loadTextFile(const std::filesystem::path& path)
{
    std::ifstream file{ path };
    if(!file.is_open())
        throw std::runtime_error("Failed to open file: " + path.string());

    std::ostringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}


} // namespace

// NOLINTBEGIN(bugprone-*, readability-*):
int main()
{
    using namespace sfa;

    GLFWWindow window{ "Starfighter Alliance", WINDOW_WIDTH, WINDOW_HEIGHT };

    InputController input{};
    window.attachInputController(&input);

    glViewport(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    const auto spriteVertSrc{ loadTextFile(SFA_ROOT "resources/shaders/button.vert") };
    const auto spriteFragSrc{ loadTextFile(SFA_ROOT "resources/shaders/button.frag") };
    const auto textVertSrc{ loadTextFile(SFA_ROOT "resources/shaders/text.vert") };
    const auto textFragSrc{ loadTextFile(SFA_ROOT "resources/shaders/text.frag") };

    auto spriteShader{ std::make_shared<Shader>(spriteVertSrc.c_str(), spriteFragSrc.c_str()) };
    auto textShader{ std::make_shared<Shader>(textVertSrc.c_str(), textFragSrc.c_str()) };

    auto spriteRenderer{ std::make_unique<BasicSpritePipeline>(spriteShader) };
    auto textRenderer{ std::make_unique<BasicTextPipeline>(textShader) };
    // TODO: Create a FontMap object instead
    // textRenderer->load(SFA_ROOT "resources/fonts/prstart.ttf", 18);
    Renderer renderer{
        RenderExecutor{ *spriteRenderer, *textRenderer }
    };

    ScreenStack screens{};
    GameSession session{};
    screens.enqueueCommand(
        {
            .type = ScreenCommand::Type::Push,
            .screen = std::make_unique<MenuScreen>(screens, window, session),
        }
    );
    screens.processCommands();

    float lastTime{ static_cast<float>(glfwGetTime()) };

    while(!window.shouldClose())
    {
        const float now{ static_cast<float>(glfwGetTime()) };
        const float dt{ now - lastTime };
        lastTime = now;

        input.processEventQueue();
        screens.processCommands();

        if(input.isKeyPressed(Key::Esc) == InputAction::Press)
            glfwSetWindowShouldClose(glfwGetCurrentContext(), GLFW_TRUE);

        glClearColor(0.08f, 0.08f, 0.12f, 1.f);
        glClear(GL_COLOR_BUFFER_BIT);

        screens.update(dt, input);
        screens.render({ .window = window, .renderer = renderer });

        glfwSwapBuffers(glfwGetCurrentContext());
        glfwPollEvents();
    }

    return 0;
}

// NOLINTEND(bugprone-*, readability-*):

