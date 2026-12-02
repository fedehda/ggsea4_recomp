---
name: ggsea4-visual-debug
description: >-
  Repeatable visual debugging and draw-call bisection runbook for Metal Gear Solid:
  The Twin Snakes (GGSEA4) static recompilation. Use when reproducing, isolating,
  or verifying visual glitches, corrupted textures, EFB/FPV overlays, or regressions
  in ggsea4_gfx_runtime.exe.
---

# GGSEA4 Visual Glitch & Draw-Call Isolation Runbook

Use this workflow instead of guessing from code alone whenever a visual artifact
(corrupted texture, overlay, wrong shading, flickering) needs root-cause proof.

## 1. Pre-Flight & Safe Build

1. Check whether the user already has the game running before linking:
   ```powershell
   Get-Process -Name "ggsea4_gfx_runtime" -ErrorAction SilentlyContinue
   ```
   If running, ask the user to close it; never kill user-launched instances silently.
2. Build from `D:\Documents\VSCode\gc-recomp-workspace`:
   ```powershell
   cmake --build tools/ModernGekko/build --config Release -j 8
   cmake --build module_build/build --config Release --target ggsea4_gfx_runtime -j 8
   ```

## 2. Reproduce the Target Scene Deterministically

- **Always** pass `--max-seconds <N>` and redirect stdout/stderr to `$env:TEMP\*.log`.
- **MemCard isolation:** Pass `--memcard scratch\empty_mc.raw` for clean New Game / **Cargo Dock (`area01a`, gameplay ~`f=2100`)** tests so `memcardA.raw` is untouched.
- **Capture exact frames:** Use `--dump-range <start> <end>` (writes `scratch/dump_frame_<N>.bmp`) and inspect visually with `read_file` ("eye wins").

### MGS:TTS GameCube PAD Bitmask Cheatsheet (temporary env-gated repros only)

| Button | Bitmask | MGS:TTS Action |
|---|---|---|
| `Z` | `0x0010` | First-Person View (FPV) |
| `R` | `0x0020` | Weapon Menu |
| `L` | `0x0040` | Item Menu |
| `A` | `0x0100` | Confirm / Punch / Action |
| `B` | `0x0200` | Cancel / Choke |
| `X` | `0x0400` | Crouch / Prone / Dive Underwater |
| `Y` | `0x0800` | Action / Climb |
| `START` | `0x1000` | Pause / Skip (`0x1100` = Codec in-game) |

## 3. Bisect the Exact Offending Draw Call

1. Capture mid-frame EFB snapshots using **`SaveRawEfbToBmp("scratch/snap_<f>_d<idx>.bmp")`** after `FlushPendingBatch()` (do NOT use `SaveEfbToBmp` mid-frame — it reads the previous completed frame).
2. Log unmasked `td.address` vs masked `phys_addr`, dimensions, format, `mode0`, `tmem_even`, `bp[0xC0..0xC1]`, `bp[0x28]`, `cp[0x50]`/`cp[0x60]`, and first 32 bytes at the resolved pointer.
3. Verify address-space classification:
   - `0x00000000..0x017FFFFF` → MEM1 (24 MB)
   - `0x03000000..0x03FFFFFF` → 21-bit truncated `mgso.rel` (`0x7Fxxxxxx` via `GXInitTexObj`)
   - `0x1F000000..0x1FFFFFFF` → 24-bit `mgso.rel` (`VmBpBase` via `BP 0x64`/`0x60`/`0x4B`)
   - `0x10000000..0x13FFFFFF` → Wii `Mem2Base` (garbage upper nibble on GC — must NOT hit `m_mem2` for MEM1 data)

## 4. Trace Callers in Recompiled Chunks

- Chunks live in `module_build/src/generated/chunks/` (`chunk_*.c` for `main.dol`, `rel_chunk_*.c` for `mgso.rel`).
- Search calls using `ctx->pc = 0x<ADDR>u;` or `// <ADDR>:` (not `fn_<ADDR>`).

## 5. Mandatory Cleanup & Verification

1. Visually verify the fixed frame with `read_file`.
2. Remove all temporary debug prints and `GGSEA4_TEST_*` input hooks, rebuild cleanly, and delete `scratch/dump_frame_*.bmp`, `scratch/snap_*.bmp`, `scratch/empty_mc.raw`.
