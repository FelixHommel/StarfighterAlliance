#include "Renderer.hpp"

#include "rendering/GenericRenderExecutor.hpp"
#include "rendering/RenderCommand.hpp"
#include "utility/PreCondition.hpp"

#include <glm/glm.hpp>
#include <spdlog/spdlog.h>

#include <stdexcept>
#include <utility>

namespace sfa
{

Renderer::Renderer(RenderExecutor executor) : m_executor{ std::move(executor) } {}

void Renderer::beginFrame(const glm::mat4& projection)
{
    pre::require<std::runtime_error>(!m_inFrame, "Cannot start a new frame. A frame is already active");
    m_inFrame = true;

    m_executor.beginFrame(projection);
}

void Renderer::endFrame()
{
    pre::require<std::runtime_error>(m_inFrame, "Cannot end a frame if no frame is currently being rendered");
    m_inFrame = false;

    m_executor.execute(m_queue.commands());
    m_queue.clear();

    m_executor.endFrame();
}

void Renderer::submit(RenderCommand command)
{
    if(!m_inFrame)
    {
        spdlog::warn(
            "Submitting new commands is only allowed when Renderer::beginFrame(...) was called beforehand. This command will be discarded"
        );
        return;
    }

    m_queue.submit(std::move(command));
}

} // namespace sfa

