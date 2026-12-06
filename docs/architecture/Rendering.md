# StarfighterAlliance - Rendering

## Problem

The problem is the current rendering implementation. There is a renderer for each specific renderable, which while
being functional is not really convenient to use neither very maintainable. 

## Solution

A better approach would be to implement rendering using a render queue system. The render queue system would not only
make it more convenient to interact with the rendering API but also would allow for easier addition of new renderables.
In the long term it also provides a better chance for extensibility and performance scaling because of techniques like
batching and render passes.

## Architecture

```mermaid
classDiagram
  namespace Rendering{
    class SpriteAppearance{
        <<variant>>
        TextureView
        vec3
    }

    class SpriteSubmission{
      +SpriteAppearance appearance

      +unsigned int renderLayer
      +vec2 position
      +vec2 scale
      +float rotation
    }

    class TextSubmission{
      +FontMap font
      +string text

      +vec4 color
      +unsigned int renderLayer

      +vec2 poition
      +vec2 scale
    }

    class RenderCommand{
      <<variant>>
      SpriteSubmission
      TextSubmission
    }

    class IRenderPipeline~DrawParamT~{
        +beginFrame(projection: mat4) void*
        +endFrame() void*

        +draw(submission: DrawParamT) void*
    }

    class ISpritePipeline
    class BasicSpritePipeline

    class ITextPipeline
    class BasicTextPipeline

    class RenderQueue{
      -vector~RenderCommand~ commands

      +commands() span~const RenderCommand~
      +submit(cmd: RenderCommand) void
      +clear() void
    }

    class GenericRenderExecutor~Submissions~{
      -tuple~IRenderPipeline~Submissions~~ pipelines

      +beginFrame(projection: mat4) void
      +endFrame() void
      +execute(commands: span~const Command~ void
    }

    class IRenderSubmitter{
        +submit(command: RenderCommand) void*
    }

    class Renderer{
      -RenderQueue queue
      -GenericRenderExecutor~RenderCommand~ executor

      +beginFrame(projection: mat4) void
      +endFrame() void
      +submit(command: RenderCommand) void
    }
  }

  Renderer --|> IRenderSubmitter
  Renderer "1" *-- "1" RenderQueue
  Renderer "1" *-- "1" GenericRenderExecutor
  Renderer ..> RenderCommand : submits

  RenderQueue "1" *-- "n" RenderCommand : stores

  GenericRenderExecutor "1" *-- "n" IRenderPipeline
  GenericRenderExecutor ..> RenderCommand : executes

  ISpritePipeline --|> IRenderPipeline
  ISpritePipeline ..> SpriteSubmission : processes
  BasicSpritePipeline --|> ISpritePipeline

  ITextPipeline --|> IRenderPipeline
  ITextPipeline ..> TextSubmission : processes
  BasicTextPipeline --|> ITextPipeline

  RenderCommand ..> SpriteSubmission
  RenderCommand ..> TextSubmission

  SpriteSubmission *-- SpriteAppearance
```

## Adding New Renderables

Assuming the new renderable is called `Foo`, one adds the renderable to the system by:

1. Create `FooSubmission` containing all the data to render a `Foo` and add it to the `RenderCommand` variant
2. Derive `IFooPipeline` from `IRenderPipeline` and implement `IFooPipeline` i.e., `BasicFooPipeline`
3. Instantiate a `IFooPipeline` implementation and pass it to the `RenderExecutor` at its point of construction before it is passed to the `Renderer` constructor
