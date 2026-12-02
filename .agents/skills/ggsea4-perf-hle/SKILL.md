---
name: ggsea4-perf-hle
description: >-
  Performance profiling and native HLE optimization runbook for Metal Gear Solid:
  The Twin Snakes (GGSEA4) static recompilation. Use when diagnosing FPS drops,
  profiling CPU vs GX/GL bottlenecks, adding O(1) HLE hooks in os_gx_hooks.cpp,
  or wiring intra-chunk ppc_host_call sites in GGSEA4.dll.
---

# GGSEA4 60 FPS Profiling & HLE Optimization Runbook

## 1. Measure True Uncapped FPS First

- Run with `--turbo --max-seconds <N>` and inspect `[PERF-PROF f=...] FPS=... Total=...ms | Draws/f=... GLDraws/f=... WG/f=...`.
- **Do NOT** set `GGSEA4_PERF_DETAIL=1` when measuring final uncapped FPS — per-WGPipe-write `QueryPerformanceCounter` adds ~3+ ms of profiler tax on heavy scenes (75k+ WGPipe writes/f).
- Use `GGSEA4_PERF_DETAIL=1` **only** when you need the `CPU+Other` vs `GX-Dec` vs `GL-Other` breakdown.

## 2. Identify Top CPU Hotspots (PC & LR Sampling)

- If `CPU+Other` dominates (> 50% of frame time), temporarily sample `cpu.pc & ~3u` in `main_loop.cpp` (gated behind an env var) over the slow frame window and print the top 20 PCs + `blocks/f`.
- If a leaf HLE function (e.g., `0x7F114508` `RowVec4_MultMtx44`) is still #1, temporarily histogram `cpu->lr` inside its `os_gx_hooks.cpp` case to find the exact enclosing loop.

## 3. Implement Native HLE Safely

1. Add the address to `kHookedAddrs` and the top O(1) `switch (address)` fast-path in `module_build/src/runtime/os_gx_hooks.cpp`.
2. Verify the exact PPC disassembly in `module_build/src/generated/chunks/` and check **all live registers** after the hooked function/loop returns.
3. For GX WGPipe-emitting loops, pack vertices into a contiguous big-endian buffer and submit once via `rctx->gx_cp->WriteBytes(...)` when `!rctx->dl_active` (fall back to `return false` or `host_mmio_write` when `dl_active`).
4. **Intra-chunk check:** If the caller is in the **same** generated chunk (`goto label_<ADDR>;`), `host_call_hook` will NOT fire until you add:
   ```c
   if (__builtin_expect(ppc_host_call(ctx, 0x<ADDR>u), 1)) {
       goto label_<NEXT>;
   }
   ```
   and incrementally rebuild `GGSEA4.dll`:
   ```powershell
   cmake --build module_build/build --target ggsea4_gfx_runtime GGSEA4 -j 8
   ```

## 4. Visual & Regression Verification + Cleanup

1. Capture and visually inspect (`read_file`) the optimized scene (`--dump-range`) to confirm zero visual or physics regressions.
2. Run the 4,500-frame Codec regression test (`--frames 4500 --turbo --auto-skip --test-codec --max-seconds 45`).
3. Remove all temporary profiling/sampling code, rebuild cleanly, and delete temporary files in `scratch/`.
