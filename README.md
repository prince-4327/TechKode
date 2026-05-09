# ⚙️ FusionX Engine (Expanded Core)

FusionX Engine is a large-scale concept that targets:
- no-code beginners,
- hybrid-code indie teams,
- high-performance AAA workflows.

> Note: a full Unreal/Unity-scale engine is a multi-year effort. This repo now provides a much larger foundation to accelerate that path.

## Implemented C++ Core Modules

- `Engine` runtime orchestration
- `ECSWorld` (entities, transforms, rigidbodies)
- `Scene` node hierarchy
- `Renderer` with high-fidelity/lightweight path flags
- `PhysicsSystem` with gravity and ground bounce step
- `ScriptRuntime` + `EventGraph` primitives
- `AssetRegistry` with typed asset records
- shared logging and timing utilities

## Run

```bash
./scripts/run_engine.sh
```

## Build manually

```bash
cmake -S cpp -B build
cmake --build build
./build/fusionx_engine
```

## Where to extend next

1. Visual graph editor and no-code UI
2. Renderer backends (Vulkan/DirectX/Metal)
3. Animation, audio, networking, and AI stacks
4. Editor toolchain and package/export workflows

See `docs/FUSIONX_PRODUCT_SPEC.md` and `docs/FEATURE_ROADMAP.md`.
