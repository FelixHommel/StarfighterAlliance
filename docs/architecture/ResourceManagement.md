# StarfighterAlliance - Resource Management

## Problem

During the implementation of the current system, the focus wasn't on usability or architecture but on getting the
multithreading right. This has caused the usability and overall architecture to suffer. While functional, the resource
management API is terrible to use and does some things in a very suboptimal way, hiding information from callers
and is unnecessary complex in places.
All this prompts a refactor and redesign of the entire module.

## Architecture

Not all parts of the existing module are bad. The split into resource decoding on any thread and upload on the OpenGL
thread are good and therefore to be kept.

Functionality is to be kept behind interfaces (ISP) which allows passing focused units around in i.e., a `ServiceView`.

```mermaid
classDiagram
  namespace ResourceManagement{
    class IResourceLoader{
      <<interface>>

      +request~Request~(request: Request) ResourceTicket~R.Resource~*
    }

    class IBlockingResourceLoader{
      <<interface>>

      +load~Request~(request: Request) Expected~ResourceHandle, ResourceError~*
    }

    class IUploadPump{
      <<interface>>

      +pump(budget: size_t) size_t*
      +pending() size_t*
    }

    class IResourceProvider~T~{
      <<interface>>

      +find(key: string) ResourceHandle~T~*
      +contains(key: string) bool*
    }

    class IResourceDecoder~Request, Source~{
      <<interface>>

      +decode(request: T) Expected~Source, ResourceError~*
    }

    class IGpuUploader~Source, Resource~{
      <<interface>>

      +upload(Source) Expected~GpuHandle, ResourceError~*
    }

    class ILoadExecutor{
      <<interface>>

      +post(Job) void*
    }

    class ResourceService{
        +add~Request, Resource~(decoder, uploader, cache) void
    }

    class ResourceCache
    class InlineExecutor
    class ThreadPoolExecutor
  }

  ResourceCache --|> IResourceProvider

  InlineExecutor --|> ILoadExecutor
  ThreadPoolExecutor --|> ILoadExecutor

  ResourceService ..|> IUploadPump
  ResourceService ..|> IResourceLoader
  ResourceService ..|> IBlockingResourceLoader
  ResourceService ..> ResourceCache
  ResourceService ..> ILoadExecutor
  ResourceService ..> IResourceDecoder
  ResourceService ..> IGpuUploader
```

### Intermediate Data Formats

There are 3 intermediate data formats that are used to get from resource request to loaded resource.

1. `Request`: Describe what to load and where to find it
2. `Source`: Describes decoded data that is till located in CPU memory and is ready to be uploaded to the GPU
3. `Resource`: Describes the handle to the GPU object that was created from `Source` data.
