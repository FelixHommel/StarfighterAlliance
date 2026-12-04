#ifndef SFA_SRC_ENGINE_RENDERING_RENDER_EXECUTOR_HPP
#define SFA_SRC_ENGINE_RENDERING_RENDER_EXECUTOR_HPP

#include "rendering/RenderCommand.hpp"
#include "rendering/pipelines/IRenderPipeline.hpp"

#include <glm/glm.hpp>

#include <span>
#include <tuple>
#include <variant>

namespace sfa
{

template<typename CommandVariant>
class GenericRenderExecutor;

/// \brief Executes render commands by dispatching every alternative of the command variant to its own pipeline.
///
/// \tparam Submissions The submission type, one per \ref IRenderPipeline
///
/// \author Felix Hommel
/// \date 11/28/2026
template<typename... Submissions>
class GenericRenderExecutor<std::variant<Submissions...>>
{
public:
    using Command = std::variant<Submissions...>;

    /// \brief Create a new executor. One pipeline per submission type, in the order of the variant alternatives.
    explicit GenericRenderExecutor(IRenderPipeline<Submissions>&... pipelines) : m_pipelines(pipelines...) {}
    ~GenericRenderExecutor() = default;

    GenericRenderExecutor(const GenericRenderExecutor&) = default;
    GenericRenderExecutor& operator=(const GenericRenderExecutor&) = delete;
    GenericRenderExecutor(GenericRenderExecutor&&) noexcept = default;
    GenericRenderExecutor& operator=(GenericRenderExecutor&&) noexcept = delete;

    /// \brief Forward the start of a new frame to every pipeline.
    ///
    /// \param projection The projection matrix
    void beginFrame(const glm::mat4& projection) const
    {
        forEachPipeline([&projection](auto& pipeline) { pipeline.beginFrame(projection); });
    }

    /// \brief Forward the end of a frame to every pipeline.
    void endFrame() const
    {
        forEachPipeline([](auto& pipeline) { pipeline.endFrame(); });
    }

    /// \brief Execute a collection of \ref RenderCommand using rendering pipelines.
    ///
    /// \param commands The collection of \ref RenderCommand
    void execute(std::span<const Command> commands) const
    {
        for(const auto& command : commands)
            std::visit([this](const auto& submission) { this->pipelineFor(submission).draw(submission); }, command);
    }

private:
    std::tuple<IRenderPipeline<Submissions>&...> m_pipelines;

    template<typename Fn>
    void forEachPipeline(Fn&& fn) const
    {
        std::apply([&fn](auto&... pipelines) { (fn(pipelines), ...); }, m_pipelines);
    }

    template<typename Submission>
    [[nodiscard]] IRenderPipeline<Submission>& pipelineFor([[maybe_unused]] const Submission& typeTag) const
    {
        return std::get<IRenderPipeline<Submission>&>(m_pipelines);
    }
};

using RenderExecutor = GenericRenderExecutor<RenderCommand>;

} // namespace sfa

#endif // !SFA_SRC_ENGINE_RENDERING_RENDER_EXECUTOR_HPP

