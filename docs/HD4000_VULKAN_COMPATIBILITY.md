# Intel HD 4000 Vulkan compatibility notes

This branch targets legacy Vulkan implementations such as Mesa's Ivy Bridge driver. The goal is to keep unsupported optional features from disqualifying the device while using existing shader-recompiler fallbacks where their semantics are preserved.

## Current compatibility paths

| Capability | Current behavior | Status |
|---|---|---|
| `vertexPipelineStoresAndAtomics` | Classified as optional during device suitability checks. Graphics pipeline creation rejects a pre-fragment shader that writes storage resources if the feature is absent. | Safe rejection, not emulation |
| 8-bit storage-buffer access | The SPIR-V storage access path widens to 32-bit accesses when the required 8-bit and descriptor-aliasing capabilities are not all present. | Existing fallback; needs game testing |
| 16-bit storage-buffer access | Same wider 32-bit access path when native 16-bit storage access is unavailable. | Existing fallback; needs game testing |
| Non-uniform descriptor indexing | Non-uniform decorations are emitted only when the corresponding feature is reported. | Partial only; genuinely divergent descriptor-array indexing is not emulated |
| Floating-point storage atomics | The SPIR-V backend already emits compare/exchange loops for supported FP32 and FP16x2 add/min/max operations. | Existing CAS path; driver feature validation still required |
| 64-bit storage atomics | Current fallback performs a non-atomic read/modify/write when native Int64 atomics are absent. | Not race-safe; warning added |
| Unsupported formats | Existing format-alternative table is used when the requested format is unavailable. | Existing fallback; format/channel correctness needs testing |
| Extended dynamic state | Dynamic-state subfeatures are checked individually; unsupported states can remain static pipeline state. | Existing fallback |

## Important limitations

A missing non-uniform indexing feature cannot be fixed by simply removing the SPIR-V `NonUniform` decoration: that is only valid when the descriptor index is dynamically uniform. A correct fallback for divergent indices needs shader lowering that preserves opaque image/sampler operations. This branch does not claim to implement that lowering.

Likewise, moving vertex-stage storage writes to another stage is not generally equivalent: ordering, invocation identity, atomics, and visibility must be preserved. The current behavior deliberately rejects affected pipelines instead of silently producing incorrect results.

The 64-bit atomic fallback is explicitly not atomic. Games that rely on concurrent 64-bit updates may render or simulate incorrectly on devices without native support.

## Test priorities on HD 4000

1. Start the AppImage and capture the Vulkan device and compatibility warnings.
2. Run games that exercise ordinary 8/16-bit storage-buffer loads and stores.
3. Test games using texture arrays and record shader compilation failures involving non-uniform descriptor indexing.
4. Test compute and graphics workloads using FP32/FP16x2 atomics.
5. Record any pipeline rejected because of pre-fragment storage writes; those cases need a semantics-preserving execution strategy rather than a feature-bit override.
