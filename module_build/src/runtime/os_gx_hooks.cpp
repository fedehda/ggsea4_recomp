#include "runtime_context.hpp"

static constexpr auto kHookedAddrs = std::to_array<u32>({
    0x7F0080ECu, 0x7F008174u, 0x7F008210u, 0x7F008330u, 0x7F00A248u, 0x7F00A430u, 0x7F00A8E0u, 0x7F00A968u, 0x7F00F5B8u, 0x7F017838u,
    0x7F017934u, 0x7F01799Cu, 0x7F017DC4u, 0x7F017E90u, 0x7F0185C0u, 0x7F01893Cu, 0x7F030A40u, 0x7F0FCF70u, 0x7F0FD7BCu, 0x7F0FD818u,
    0x7F0FE400u, 0x7F0FEAC4u, 0x7F114508u, 0x7F1156FCu, 0x7F18EE3Cu, 0x7F1905F8u, 0x7F19065Cu, 0x7F28100Cu, 0x7F281650u, 0x7F290DCCu, 0x7F292570u,
    0x7F292C72u, 0x7F29E874u, 0x7F29F4E0u, 0x7F2A0A18u, 0x7F2A1A70u, 0x7F2A1FD8u, 0x7F2A528Cu, 0x7F2DD09Cu,
    0x7F2DD7D8u, 0x7F2DD7ECu, 0x7F2DD844u, 0x7F2DD89Cu, 0x7F2DD8F8u, 0x7F2DD968u, 0x7F2DDA74u, 0x7F2DDBD4u,
    0x7F2DDE00u, 0x7F2DE4E8u, 0x7F2DE618u, 0x7F2DE6E8u, 0x7F2DE850u, 0x7F2DEA5Cu, 0x7F2DEC44u, 0x7F352010u,
    0x7F39A2B8u, 0x7F3B191Cu, 0x7F3C1970u, 0x7F3C1C54u, 0x7F3C2808u, 0x7F3C2B14u, 0x7F3C2F68u, 0x7F3C318Cu, 0x7F3C4AA8u, 0x7F3C7C48u, 0x7F3C7CC8u, 0x7F3C7D9Cu, 0x7F3C8F68u, 0x7F3CC15Cu, 0x7F3CC1ECu,
    0x7F41BF28u, 0x7F41BFC4u, 0x800050B4u, 0x800050E4u, 0x8000519Cu, 0x80005240u, 0x800066F8u, 0x80006958u,
    0x80007204u, 0x8000D478u, 0x8000DA28u, 0x8001258Cu, 0x80018390u, 0x8001878Cu, 0x800189E8u, 0x80018A88u, 0x80018B74u,
    0x80018E84u, 0x80019078u, 0x800192F4u, 0x80019420u, 0x80019AB4u, 0x80019BA8u, 0x80019CC4u, 0x8001BA38u,
    0x8001BE84u, 0x8001BFE8u, 0x8001BFF0u, 0x8001BFF4u, 0x8001D778u, 0x8001D934u, 0x8001DA20u, 0x8001DA4Cu, 0x8001DA7Cu,
    0x8001DAACu, 0x8001DAD8u, 0x8001DB04u, 0x8001E8F8u, 0x8001E978u, 0x8001E980u, 0x80023578u, 0x80023F34u,
    0x80023F70u, 0x800243F8u, 0x800247F0u, 0x800248DCu, 0x8002505Cu, 0x80025090u, 0x8002591Cu, 0x80025A80u, 0x80025B84u, 0x80025FD8u,
    0x80026020u, 0x8002603Cu, 0x800260DCu, 0x80027324u, 0x80027618u, 0x8002768Cu,
    0x80027754u, 0x800278D8u, 0x8002799Cu, 0x80027A8Cu, 0x80027BA4u, 0x8002A0E8u, 0x8002A1C0u, 0x8002B64Cu,
    0x8002C800u, 0x8002C86Cu, 0x8002C8F0u, 0x8002E9DCu, 0x8002EB2Cu, 0x8002EE2Cu, 0x8002EE98u, 0x8002F80Cu, 0x8002F888u,
    0x8002F8CCu, 0x8002F954u, 0x8002F96Cu, 0x8002FC84u, 0x8002FF70u, 0x80030198u, 0x800301D4u, 0x80031ED4u,
    0x800380C4u, 0x80038190u, 0x80039A10u, 0x80039C18u, 0x80039D68u, 0x8003C930u, 0x8003CA50u, 0x8003D2B4u,
    0x8003D2FCu, 0x8003D398u, 0x8003D588u, 0x8003DBE0u, 0x8003DC9Cu, 0x8003E0A8u, 0x8003E1C4u, 0x8003E220u,
    0x8003E570u, 0x8003E8A0u, 0x8003E9E4u, 0x8003ED60u, 0x8003EF5Cu, 0x8003F19Cu, 0x8003F424u, 0x8003F668u, 0x8003F6B0u,
    0x8003FA24u, 0x80042184u, 0x80042974u, 0x800429C0u, 0x80043744u, 0x80045818u, 0x8004585Cu, 0x80045970u, 0x80046420u, 0x80046538u, 0x80046600u, 0x80046744u, 0x800468B8u,
    0x80046C74u, 0x80046D04u, 0x8004B18Cu, 0x8004B8A8u, 0x8004C2F0u, 0x8004C388u, 0x8004DBACu,
    0x8004F270u, 0x8004F318u, 0x800501FCu, 0x80050B54u, 0x80051AA0u, 0x80051AF0u, 0x80051BB0u, 0x80051D14u,
    0x80054EC8u, 0x800569D8u, 0x800569E4u, 0x800569F4u, 0x80056BDCu
});
static constexpr std::array<u64, 64> kHostHookBloom = []() {
    std::array<u64, 64> b{};
    for (u32 a : kHookedAddrs) {
        const u32 h = (a >> 2) ^ (a >> 14);
        b[h & 63u] |= (1ULL << ((h >> 6) & 63u));
    }
    return b;
}();


const u64* get_host_hook_bloom_data() {
    return kHostHookBloom.data();
}

static inline float load_be_f32(const u8* p) {
    u32 raw;
    std::memcpy(&raw, p, 4u);
#if defined(__GNUC__) || defined(__clang__)
    raw = __builtin_bswap32(raw);
#else
    raw = ((raw & 0xFFu) << 24) | ((raw & 0xFF00u) << 8) | ((raw >> 8) & 0xFF00u) | ((raw >> 24) & 0xFFu);
#endif
    float f;
    std::memcpy(&f, &raw, 4u);
    return f;
}

static inline void store_be_f32(u8* p, float f) {
    u32 raw;
    std::memcpy(&raw, &f, 4u);
#if defined(__GNUC__) || defined(__clang__)
    raw = __builtin_bswap32(raw);
#else
    raw = ((raw & 0xFFu) << 24) | ((raw & 0xFF00u) << 8) | ((raw >> 8) & 0xFF00u) | ((raw >> 24) & 0xFFu);
#endif
    std::memcpy(p, &raw, 4u);
}

static inline s16 load_be_s16(const u8* p) {
    u16 raw;
    std::memcpy(&raw, p, 2u);
#if defined(__GNUC__) || defined(__clang__)
    raw = __builtin_bswap16(raw);
#else
    raw = static_cast<u16>((raw >> 8) | (raw << 8));
#endif
    return static_cast<s16>(raw);
}

static inline u32 load_be_u32(const u8* p) {
    u32 raw;
    std::memcpy(&raw, p, 4u);
#if defined(__GNUC__) || defined(__clang__)
    return __builtin_bswap32(raw);
#else
    return ((raw & 0xFFu) << 24) | ((raw & 0xFF00u) << 8) | ((raw >> 8) & 0xFF00u) | ((raw >> 24) & 0xFFu);
#endif
}

static inline void store_be_u32(u8* p, u32 v) {
#if defined(__GNUC__) || defined(__clang__)
    v = __builtin_bswap32(v);
#else
    v = ((v & 0xFFu) << 24) | ((v & 0xFF00u) << 8) | ((v >> 8) & 0xFF00u) | ((v >> 24) & 0xFFu);
#endif
    std::memcpy(p, &v, 4u);
}

static inline void gx_project_native(float x, float y, float z,
                                     const u8* pmtx, const u8* ppm, const u8* pvp,
                                     float* out_sx, float* out_sy, float* out_sz) {
    const float ex = load_be_f32(pmtx +  0u) * x + load_be_f32(pmtx +  4u) * y + load_be_f32(pmtx +  8u) * z + load_be_f32(pmtx + 12u);
    const float ey = load_be_f32(pmtx + 16u) * x + load_be_f32(pmtx + 20u) * y + load_be_f32(pmtx + 24u) * z + load_be_f32(pmtx + 28u);
    const float ez = load_be_f32(pmtx + 32u) * x + load_be_f32(pmtx + 36u) * y + load_be_f32(pmtx + 40u) * z + load_be_f32(pmtx + 44u);
    float f0, px, py, pz;
    if (load_be_f32(ppm + 0u) == 0.0f) {
        f0 = 1.0f / (-ez);
        px = ex * load_be_f32(ppm +  4u) + ez * load_be_f32(ppm +  8u);
        py = ey * load_be_f32(ppm + 12u) + ez * load_be_f32(ppm + 16u);
        pz = ez * load_be_f32(ppm + 20u) + load_be_f32(ppm + 24u);
    } else {
        f0 = 1.0f;
        px = ex * load_be_f32(ppm +  4u) + load_be_f32(ppm +  8u);
        py = ey * load_be_f32(ppm + 12u) + load_be_f32(ppm + 16u);
        pz = ez * load_be_f32(ppm + 20u) + load_be_f32(ppm + 24u);
    }
    const float vp0 = load_be_f32(pvp +  0u);
    const float vp1 = load_be_f32(pvp +  4u);
    const float vp2 = load_be_f32(pvp +  8u);
    const float vp3 = load_be_f32(pvp + 12u);
    const float vp4 = load_be_f32(pvp + 16u);
    const float vp5 = load_be_f32(pvp + 20u);
    if (out_sx) *out_sx = vp0 + vp2 * 0.5f + f0 * (px * vp2 * 0.5f);
    if (out_sy) *out_sy = vp1 + vp3 * 0.5f + f0 * (-py * vp3 * 0.5f);
    if (out_sz) *out_sz = vp5 + f0 * (pz * (vp5 - vp4));
}

bool host_call_hook(CPUState* cpu, u32 address) {
    auto* rctx = static_cast<GfxRuntimeContext*>(cpu->external_user_data);
    if (!rctx) return false;

    if (!rctx->verbose_logging && rctx->reached_mgso_loop && !cpu->host_call_bloom) {
        const u32 h = (address >> 2) ^ (address >> 14);
        if (((kHostHookBloom[h & 63u] >> ((h >> 6) & 63u)) & 1ULL) == 0ULL) {
            return false;
        }
    }

    // 0. Ultra-hot O(1) switch fast-path for leaf OS/PSMTX/PSVEC routines called 100k+/frame
    switch (address) {
    case 0x7F008330u: // mgso.rel: sinf(f1)
        cpu->fpr[1] = static_cast<f64>(static_cast<float>(std::sin(cpu->fpr[1])));
        cpu->pc = cpu->lr;
        return true;

    case 0x80018390u: // main.dol: sin(f1)
        cpu->fpr[1] = std::sin(cpu->fpr[1]);
        cpu->pc = cpu->lr;
        return true;

    case 0x8001DA4Cu: // DCFlushRange (host memory is coherent)
    case 0x8001DA20u: // DCInvalidateRange
    case 0x8001DA7Cu: // DCStoreRange
    case 0x8001DAACu: // DCFlushRangeNoSync
    case 0x8001DAD8u: // DCStoreRangeNoSync
    case 0x8001DB04u: // ICInvalidateRange
        cpu->pc = cpu->lr;
        return true;

    case 0x80025A80u: { // PSMTX44Concat(const Mtx44 a [r3], const Mtx44 b [r4], Mtx44 ab [r5])
        const u8* pa = resolve_guest_ptr(cpu, cpu->gpr[3], 64u);
        const u8* pb = resolve_guest_ptr(cpu, cpu->gpr[4], 64u);
        u8* pd = resolve_guest_ptr(cpu, cpu->gpr[5], 64u);
        if (pa && pb && pd) {
            float a[16], b[16], o[16];
            for (int i = 0; i < 16; ++i) {
                a[i] = load_be_f32(pa + i * 4);
                b[i] = load_be_f32(pb + i * 4);
            }
            for (int r = 0; r < 4; ++r) {
                const float a0 = a[r * 4 + 0], a1 = a[r * 4 + 1], a2 = a[r * 4 + 2], a3 = a[r * 4 + 3];
                o[r * 4 + 0] = a0 * b[0] + a1 * b[4] + a2 * b[ 8] + a3 * b[12];
                o[r * 4 + 1] = a0 * b[1] + a1 * b[5] + a2 * b[ 9] + a3 * b[13];
                o[r * 4 + 2] = a0 * b[2] + a1 * b[6] + a2 * b[10] + a3 * b[14];
                o[r * 4 + 3] = a0 * b[3] + a1 * b[7] + a2 * b[11] + a3 * b[15];
            }
            for (int i = 0; i < 16; ++i) store_be_f32(pd + i * 4, o[i]);
            cpu->pc = cpu->lr;
            return true;
        }
        return false;
    }

    case 0x80025B84u: { // PSMTX44Transpose(const Mtx44 src [r3], Mtx44 dst [r4])
        const u8* ps = resolve_guest_ptr(cpu, cpu->gpr[3], 64u);
        u8* pd = resolve_guest_ptr(cpu, cpu->gpr[4], 64u);
        if (ps && pd) {
            u32 s[16];
            for (int i = 0; i < 16; ++i) std::memcpy(&s[i], ps + i * 4, 4u);
            for (int r = 0; r < 4; ++r) {
                for (int c = 0; c < 4; ++c) {
                    std::memcpy(pd + (r * 4 + c) * 4, &s[c * 4 + r], 4u);
                }
            }
            cpu->pc = cpu->lr;
            return true;
        }
        return false;
    }

    case 0x80045818u: { // GXSetTevColorIn(stage [r3], a [r4], b [r5], c [r6], d [r7])
        const u32 gx_data = mem_read32(cpu, cpu->gpr[2] - 31328u);
        if (gx_data >= 0x80000000u && !rctx->dl_active && rctx->gx_cp) {
            const u32 off = 304u + (cpu->gpr[3] << 2);
            u32 reg = mem_read32(cpu, gx_data + off);
            reg = (reg & 0xFFFF0000u) | ((cpu->gpr[4] & 0xFu) << 12) | ((cpu->gpr[5] & 0xFu) << 8) | ((cpu->gpr[6] & 0xFu) << 4) | (cpu->gpr[7] & 0xFu);
            u8 buf[5] = { 0x61u, static_cast<u8>(reg >> 24), static_cast<u8>(reg >> 16), static_cast<u8>(reg >> 8), static_cast<u8>(reg) };
            if (g_perf.enabled) g_perf.wgpipe_writes += 2u;
            rctx->gx_cp->WriteBytes(std::span<const std::uint8_t>(buf, 5u));
            mem_write32(cpu, gx_data + off, reg);
            mem_write16(cpu, gx_data + 2u, 0u);
            cpu->pc = cpu->lr;
            return true;
        }
        return false;
    }

    case 0x8004585Cu: { // GXSetTevAlphaIn(stage [r3], a [r4], b [r5], c [r6], d [r7])
        const u32 gx_data = mem_read32(cpu, cpu->gpr[2] - 31328u);
        if (gx_data >= 0x80000000u && !rctx->dl_active && rctx->gx_cp) {
            const u32 off = 368u + (cpu->gpr[3] << 2);
            u32 reg = mem_read32(cpu, gx_data + off);
            reg = (reg & 0xFFFF000Fu) | ((cpu->gpr[4] & 0x7u) << 13) | ((cpu->gpr[5] & 0x7u) << 10) | ((cpu->gpr[6] & 0x7u) << 7) | ((cpu->gpr[7] & 0x7u) << 4);
            u8 buf[5] = { 0x61u, static_cast<u8>(reg >> 24), static_cast<u8>(reg >> 16), static_cast<u8>(reg >> 8), static_cast<u8>(reg) };
            if (g_perf.enabled) g_perf.wgpipe_writes += 2u;
            rctx->gx_cp->WriteBytes(std::span<const std::uint8_t>(buf, 5u));
            mem_write32(cpu, gx_data + off, reg);
            mem_write16(cpu, gx_data + 2u, 0u);
            cpu->pc = cpu->lr;
            return true;
        }
        return false;
    }

    case 0x80045970u: { // GXSetTevColor(GXTevRegID id [r3], GXColor* color [r4])
        const u8* pcol = resolve_guest_ptr(cpu, cpu->gpr[4], 4u);
        const u32 gx_data = mem_read32(cpu, cpu->gpr[2] - 31328u);
        if (pcol && gx_data >= 0x80000000u && !rctx->dl_active && rctx->gx_cp) {
            const u32 reg_ra = ((224u + (cpu->gpr[3] << 1)) << 24) | (static_cast<u32>(pcol[3]) << 12) | static_cast<u32>(pcol[0]);
            const u32 reg_bg = ((225u + (cpu->gpr[3] << 1)) << 24) | (static_cast<u32>(pcol[1]) << 12) | static_cast<u32>(pcol[2]);
            u8 buf[20];
            buf[0] = 0x61u; store_be_u32(buf + 1, reg_ra);
            buf[5] = 0x61u; store_be_u32(buf + 6, reg_bg);
            buf[10] = 0x61u; store_be_u32(buf + 11, reg_bg);
            buf[15] = 0x61u; store_be_u32(buf + 16, reg_bg);
            if (g_perf.enabled) g_perf.wgpipe_writes += 8u;
            rctx->gx_cp->WriteBytes(std::span<const std::uint8_t>(buf, 20u));
            mem_write16(cpu, gx_data + 2u, 0u);
            cpu->pc = cpu->lr;
            return true;
        }
        return false;
    }

    case 0x7F00F5B8u: { // mgso.rel: sqrtf(f1) -> returns (f1 > 0) ? (float)sqrt(f1) : f1
        if (cpu->fpr[1] > 0.0) {
            cpu->fpr[1] = static_cast<f64>(static_cast<float>(std::sqrt(cpu->fpr[1])));
        }
        cpu->pc = cpu->lr;
        return true;
    }

    case 0x80042184u: { // GXSetArray(GXAttr attr [r3], const void* base_ptr [r4], u8 stride [r5])
        u32 attr = cpu->gpr[3];
        if (attr == 25u) attr = 10u;
        const u32 idx = attr - 9u;
        const u32 phys_base = cpu->gpr[4] & 0x3FFFFFFFu;
        const u32 stride = cpu->gpr[5] & 0xFFu;
        if (rctx->dl_active) {
            host_mmio_write(cpu, 0xCC008000u, 0x08u, 1u);
            host_mmio_write(cpu, 0xCC008000u, 0xA0u | idx, 1u);
            host_mmio_write(cpu, 0xCC008000u, phys_base, 4u);
            host_mmio_write(cpu, 0xCC008000u, 0x08u, 1u);
            host_mmio_write(cpu, 0xCC008000u, 0xB0u | idx, 1u);
            host_mmio_write(cpu, 0xCC008000u, stride, 4u);
        } else if (rctx->gx_cp) {
            u8 buf[12];
            buf[0] = 0x08u;
            buf[1] = static_cast<u8>(0xA0u | (idx & 0x0Fu));
            buf[2] = static_cast<u8>(phys_base >> 24);
            buf[3] = static_cast<u8>(phys_base >> 16);
            buf[4] = static_cast<u8>(phys_base >> 8);
            buf[5] = static_cast<u8>(phys_base);
            buf[6] = 0x08u;
            buf[7] = static_cast<u8>(0xB0u | (idx & 0x0Fu));
            buf[8] = 0u;
            buf[9] = 0u;
            buf[10] = 0u;
            buf[11] = static_cast<u8>(stride);
            if (g_perf.enabled) g_perf.wgpipe_writes += 6u;
            rctx->gx_cp->WriteBytes(std::span<const std::uint8_t>(buf, 12u));
        }
        const s32 s_idx = static_cast<s32>(idx) - 12;
        if (s_idx >= 0 && s_idx < 4) {
            const u32 gx_data = mem_read32(cpu, cpu->gpr[2] - 31328u);
            if (gx_data >= 0x80000000u) {
                mem_write32(cpu, gx_data + 136u + static_cast<u32>(s_idx) * 4u, phys_base);
                mem_write32(cpu, gx_data + 152u + static_cast<u32>(s_idx) * 4u, stride);
            }
        }
        cpu->pc = cpu->lr;
        return true;
    }

    case 0x7F1156FCu: { // mgso.rel: Vec3Cross(Vec4* dst [r3], const Vec* a [r4], const Vec* b [r5])
        u8* pd = resolve_guest_ptr(cpu, cpu->gpr[3], 16u);
        const u8* pa = resolve_guest_ptr(cpu, cpu->gpr[4], 12u);
        const u8* pb = resolve_guest_ptr(cpu, cpu->gpr[5], 12u);
        if (pd && pa && pb) {
            const float ax = load_be_f32(pa + 0u), ay = load_be_f32(pa + 4u), az = load_be_f32(pa + 8u);
            const float bx = load_be_f32(pb + 0u), by = load_be_f32(pb + 4u), bz = load_be_f32(pb + 8u);
            store_be_f32(pd +  0u, ay * bz - az * by);
            store_be_f32(pd +  4u, az * bx - ax * bz);
            store_be_f32(pd +  8u, ax * by - ay * bx);
            store_be_f32(pd + 12u, 0.0f);
            cpu->pc = cpu->lr;
            return true;
        }
        return false;
    }

    case 0x7F3C2B14u: { // mgso.rel: 8-corner AABB frustum cull test (const Mtx44 m [r3], const AABB* box [r4], Out* out [r5])
        const u8* pm = resolve_guest_ptr(cpu, cpu->gpr[3], 64u);
        const u8* pb = resolve_guest_ptr(cpu, cpu->gpr[4], 28u);
        u8* pout = resolve_guest_ptr(cpu, cpu->gpr[5], 16u);
        const u8* pk = resolve_guest_ptr(cpu, 0x7F46B090u, 12u);
        if (pm && pb && pout && pk) {
            float m[16];
            for (int k = 0; k < 16; ++k) m[k] = load_be_f32(pm + k * 4);
            const float x0 = load_be_f32(pb + 16u), x1 = load_be_f32(pb +  0u);
            const float y0 = load_be_f32(pb + 20u), y1 = load_be_f32(pb +  4u);
            const float z0 = load_be_f32(pb + 24u), z1 = load_be_f32(pb +  8u);
            const float z_thresh = load_be_f32(pk + 0u);
            const float w_in = load_be_f32(pk + 4u);
            const float w_scale = load_be_f32(pk + 8u);
            float sum_w = z_thresh;
            u32 all_out = 0xFFFFFFFFu;
            u32 any_out = 0u;
            for (u32 i = 0; i < 8u; ++i) {
                const float vx = (i & 1u) ? x1 : x0;
                const float vy = (i & 2u) ? y1 : y0;
                const float vz = (i & 4u) ? z1 : z0;
                const float o0 = vx * m[0] + vy * m[4] + vz * m[ 8] + w_in * m[12];
                const float o1 = vx * m[1] + vy * m[5] + vz * m[ 9] + w_in * m[13];
                const float o2 = vx * m[2] + vy * m[6] + vz * m[10] + w_in * m[14];
                const float o3 = vx * m[3] + vy * m[7] + vz * m[11] + w_in * m[15];
                sum_w += o3;
                const float aw = std::fabs(o3);
                u32 mask = 0u;
                if (o0 > aw) mask |= 0x01u;
                if (o0 < -aw) mask |= 0x02u;
                if (o1 > aw) mask |= 0x04u;
                if (o1 < -aw) mask |= 0x08u;
                if (o2 <= o3) mask |= 0x10u;
                if (o2 > z_thresh) mask |= 0x20u;
                all_out &= mask;
                any_out |= mask;
            }
            store_be_f32(pout + 12u, sum_w * w_scale);
            if ((all_out & 0x3Fu) != 0u) {
                cpu->gpr[3] = 2u;
            } else {
                cpu->gpr[3] = ((any_out & 0x3Fu) != 0u) ? 1u : 0u;
            }
            cpu->pc = cpu->lr;
            return true;
        }
        return false;
    }

    case 0x7F3C1C54u: { // mgso.rel: AABB min/max loop (0x7F3C1C58..0x7F3C1D18)
        u8* ps = resolve_guest_ptr(cpu, cpu->gpr[3], 180u);
        if (ps) {
            const s32 rows = static_cast<s32>(load_be_s16(ps + 178u));
            const s32 cols = static_cast<s32>(load_be_s16(ps + 176u));
            const s32 count = rows * cols;
            const s32 start_i = static_cast<s32>(cpu->gpr[7]);
            if (start_i >= count) {
                return true;
            }
            const u32 rem = static_cast<u32>(count - start_i);
            const u8* pv = resolve_guest_ptr(cpu, cpu->gpr[5], rem * 16u);
            if (pv) {
                float minx = load_be_f32(ps + 128u), miny = load_be_f32(ps + 132u), minz = load_be_f32(ps + 136u);
                float maxx = load_be_f32(ps + 144u), maxy = load_be_f32(ps + 148u), maxz = load_be_f32(ps + 152u);
                for (u32 i = 0; i < rem; ++i) {
                    const float x = load_be_f32(pv + 0u);
                    const float y = load_be_f32(pv + 4u);
                    const float z = load_be_f32(pv + 8u);
                    if (!(minx < x)) minx = x;
                    if (!(miny < y)) miny = y;
                    if (!(minz < z)) minz = z;
                    if (!(maxx > x)) maxx = x;
                    if (!(maxy > y)) maxy = y;
                    if (!(maxz > z)) maxz = z;
                    pv += 16u;
                }
                store_be_f32(ps + 128u, minx); store_be_f32(ps + 132u, miny); store_be_f32(ps + 136u, minz);
                store_be_f32(ps + 144u, maxx); store_be_f32(ps + 148u, maxy); store_be_f32(ps + 152u, maxz);
                cpu->gpr[5] += rem * 16u;
                cpu->gpr[7] = static_cast<u32>(count);
                return true;
            }
        }
        return false;
    }

    case 0x7F3C2F68u: { // mgso.rel: water wave surface position + normal + UV generator loop (0x7F3C2F6C..0x7F3C302C)
        const s32 start_i = static_cast<s32>(cpu->gpr[25]);
        const s32 end_i = static_cast<s32>(cpu->gpr[24]);
        if (start_i > end_i) {
            return true;
        }
        const u32 n = static_cast<u32>(end_i - start_i + 1);
        const u32 sp = cpu->gpr[1];
        const u8* pm = resolve_guest_ptr(cpu, sp + 260u, 64u);
        const u8* pa1 = resolve_guest_ptr(cpu, sp + 228u, 12u);
        const u8* pb1 = resolve_guest_ptr(cpu, sp + 164u, 12u);
        const u8* pa2 = resolve_guest_ptr(cpu, sp + 244u, 8u);
        const u8* pb2 = resolve_guest_ptr(cpu, sp + 180u, 8u);
        const u8* pcol = resolve_guest_ptr(cpu, sp + 1724u, 4u);
        u32 addr20 = cpu->gpr[20];
        u32 addr19 = cpu->gpr[19];
        u32 addr27 = cpu->gpr[27];
        const u32 stride = cpu->gpr[31];
        if (pm && pa1 && pb1 && pa2 && pb2 && pcol &&
            resolve_guest_ptr(cpu, addr27, (n - 1u) * 72u + 36u) != nullptr) {
            float m[16];
            for (int k = 0; k < 16; ++k) m[k] = load_be_f32(pm + k * 4);
            const float a1x = load_be_f32(pa1 + 0u), a1y = load_be_f32(pa1 + 4u), a1z = load_be_f32(pa1 + 8u);
            const float d1x = load_be_f32(pb1 + 0u) - a1x;
            const float d1y = load_be_f32(pb1 + 4u) - a1y;
            const float d1z = load_be_f32(pb1 + 8u) - a1z;
            const float a2x = load_be_f32(pa2 + 0u), a2y = load_be_f32(pa2 + 4u);
            const float d2x = load_be_f32(pb2 + 0u) - a2x;
            const float d2y = load_be_f32(pb2 + 4u) - a2y;
            u8 col_bytes[4];
            std::memcpy(col_bytes, pcol, 4u);
            u8* dst = resolve_guest_ptr(cpu, addr27, (n - 1u) * 72u + 36u);
            bool ok = true;
            for (u32 i = 0; i < n; ++i) {
                const u8* p20 = resolve_guest_ptr(cpu, addr20, 16u);
                const u8* p19 = resolve_guest_ptr(cpu, addr19, 16u);
                if (!p20 || !p19) { ok = false; break; }
                const float u0 = load_be_f32(p20 + 0u), u1 = load_be_f32(p20 + 4u), u2 = load_be_f32(p20 + 8u), u3 = load_be_f32(p20 + 12u);
                const float px = u0 * m[0] + u1 * m[4] + u2 * m[ 8] + u3 * m[12];
                const float py = u0 * m[1] + u1 * m[5] + u2 * m[ 9] + u3 * m[13];
                const float pz = u0 * m[2] + u1 * m[6] + u2 * m[10] + u3 * m[14];
                const float v0 = load_be_f32(p19 + 0u), v1 = load_be_f32(p19 + 4u), v2 = load_be_f32(p19 + 8u), v3 = load_be_f32(p19 + 12u);
                const float qx = v0 * m[0] + v1 * m[4] + v2 * m[ 8] + v3 * m[12];
                const float qy = v0 * m[1] + v1 * m[5] + v2 * m[ 9] + v3 * m[13];
                const float qz = v0 * m[2] + v1 * m[6] + v2 * m[10] + v3 * m[14];
                const float l1x = a1x + d1x * u2;
                const float l1y = a1y + d1y * u2;
                const float l1z = a1z + d1z * u2;
                const float nx = -(qy * l1z - qz * l1y);
                const float ny = -(qz * l1x - qx * l1z);
                const float nz = -(qx * l1y - qy * l1x);
                const float l2x = a2x + d2x * u2;
                const float l2y = a2y + d2y * u2;
                store_be_f32(dst +  0u, px);
                store_be_f32(dst +  4u, py);
                store_be_f32(dst +  8u, pz);
                store_be_f32(dst + 12u, nx);
                store_be_f32(dst + 16u, ny);
                store_be_f32(dst + 20u, nz);
                std::memcpy(dst + 24u, col_bytes, 4u);
                store_be_f32(dst + 28u, l2x);
                store_be_f32(dst + 32u, l2y);
                addr20 += stride;
                addr19 += stride;
                dst += 72u;
            }
            if (ok) {
                cpu->gpr[20] = addr20;
                cpu->gpr[19] = addr19;
                cpu->gpr[27] = addr27 + n * 72u;
                cpu->gpr[25] = static_cast<u32>(end_i + 1);
                return true;
            }
        }
        return false;
    }

    case 0x7F3C318Cu: { // mgso.rel: water surface reflection/Fresnel vertex loop (0x7F3C3190..0x7F3C32B4)
        const s32 count = static_cast<s32>(cpu->gpr[23]);
        if (count <= 0) {
            return true;
        }
        const u32 n = static_cast<u32>(count);
        const u8* pm1 = resolve_guest_ptr(cpu, cpu->gpr[29], 48u);
        const u8* pm2 = resolve_guest_ptr(cpu, cpu->gpr[1] + 84u, 48u);
        const u8* py = resolve_guest_ptr(cpu, cpu->gpr[20], 4u);
        const u8* pv = resolve_guest_ptr(cpu, cpu->gpr[1] + 452u, n * 36u);
        const u8* pa_scale = resolve_guest_ptr(cpu, cpu->gpr[1] + 1728u, 8u);
        if (pm1 && pm2 && py && pv && pa_scale && !rctx->dl_active && rctx->gx_cp) {
            float m1[12], m2[12];
            for (int k = 0; k < 12; ++k) {
                m1[k] = load_be_f32(pm1 + k * 4);
                m2[k] = load_be_f32(pm2 + k * 4);
            }
            const float y_const = load_be_f32(py);
            const float k_f29 = static_cast<float>(cpu->fpr[29]);
            const float k_f30 = static_cast<float>(cpu->fpr[30]);
            const float alpha_scale = static_cast<float>(static_cast<double>(load_be_u32(pa_scale + 0u)));
            const double alpha_base = static_cast<double>(load_be_u32(pa_scale + 4u));
            static std::vector<u8> s_water_vtx_buf;
            s_water_vtx_buf.resize(static_cast<size_t>(n) * 24u);
            u8* dst = s_water_vtx_buf.data();
            for (u32 i = 0; i < n; ++i) {
                const float px = load_be_f32(pv +  0u);
                const float py_in = load_be_f32(pv +  4u);
                const float pz = load_be_f32(pv +  8u);
                const float nx_in = load_be_f32(pv + 12u);
                const float ny_in = load_be_f32(pv + 16u);
                const float nz_in = load_be_f32(pv + 20u);
                float vx = m1[0] * px + m1[1] * py_in + m1[2] * pz + m1[3];
                float vy = m1[4] * px + m1[5] * py_in + m1[6] * pz + m1[7];
                float vz = m1[8] * px + m1[9] * py_in + m1[10] * pz + m1[11];
                const float vmag2 = vx * vx + vy * vy + vz * vz;
                if (vmag2 > 0.0f) {
                    const float inv = 1.0f / std::sqrt(vmag2);
                    vx *= inv; vy *= inv; vz *= inv;
                }
                float nx = m2[0] * nx_in + m2[1] * ny_in + m2[2] * nz_in + m2[3];
                float ny = m2[4] * nx_in + m2[5] * ny_in + m2[6] * nz_in + m2[7];
                float nz = m2[8] * nx_in + m2[9] * ny_in + m2[10] * nz_in + m2[11];
                const float nmag2 = nx * nx + ny * ny + nz * nz;
                if (nmag2 > 0.0f) {
                    const float inv = 1.0f / std::sqrt(nmag2);
                    nx *= inv; ny *= inv; nz *= inv;
                }
                const float dot = vx * nx + vy * ny + vz * nz;
                const float f4 = k_f29 * dot;
                const float rx = vx - f4 * nx;
                const float ry = vy - f4 * ny;
                const float u = k_f30 * rx + k_f30;
                const float v = k_f30 * ry + k_f30;
                const float f1 = std::fabs(dot * alpha_scale);
                s32 a = static_cast<s32>(alpha_base + static_cast<double>(f1));
                if (a < 0) a = 0;
                else if (a > 255) a = 255;
                store_be_f32(dst +  0u, px);
                store_be_f32(dst +  4u, y_const);
                store_be_f32(dst +  8u, pz);
                dst[12] = 255u; dst[13] = 255u; dst[14] = 255u; dst[15] = static_cast<u8>(a);
                store_be_f32(dst + 16u, u);
                store_be_f32(dst + 20u, v);
                pv += 36u;
                dst += 24u;
            }
            if (g_perf.enabled) g_perf.wgpipe_writes += static_cast<u64>(n) * 9u;
            rctx->gx_cp->WriteBytes(std::span<const std::uint8_t>(s_water_vtx_buf.data(), s_water_vtx_buf.size()));
            cpu->gpr[28] = n;
            cpu->gpr[19] = n * 36u;
            return true;
        }
        return false;
    }

    case 0x7F030A40u: // mgso.rel: fabsf(f1)
        cpu->fpr[1] = std::fabs(cpu->fpr[1]);
        cpu->pc = cpu->lr;
        return true;

    case 0x7F3C4AA8u: { // mgso.rel: RowVec4_MultMtx44 wrapper with global matrix 0x7F4EF440 & w=0x7F46B36C
        const u8* pm = resolve_guest_ptr(cpu, 0x7F4EF440u, 64u);
        const u8* pw = resolve_guest_ptr(cpu, 0x7F46B36Cu, 4u);
        const u8* ps = resolve_guest_ptr(cpu, cpu->gpr[4], 12u);
        u8* pd = resolve_guest_ptr(cpu, cpu->gpr[3], 16u);
        if (pm && pw && ps && pd) {
            const float v0 = load_be_f32(ps + 0u);
            const float v1 = load_be_f32(ps + 4u);
            const float v2 = load_be_f32(ps + 8u);
            const float v3 = load_be_f32(pw);
            const float o0 = v0 * load_be_f32(pm +  0u) + v1 * load_be_f32(pm + 16u) + v2 * load_be_f32(pm + 32u) + v3 * load_be_f32(pm + 48u);
            const float o1 = v0 * load_be_f32(pm +  4u) + v1 * load_be_f32(pm + 20u) + v2 * load_be_f32(pm + 36u) + v3 * load_be_f32(pm + 52u);
            const float o2 = v0 * load_be_f32(pm +  8u) + v1 * load_be_f32(pm + 24u) + v2 * load_be_f32(pm + 40u) + v3 * load_be_f32(pm + 56u);
            const float o3 = v0 * load_be_f32(pm + 12u) + v1 * load_be_f32(pm + 28u) + v2 * load_be_f32(pm + 44u) + v3 * load_be_f32(pm + 60u);
            store_be_f32(pd +  0u, o0);
            store_be_f32(pd +  4u, o1);
            store_be_f32(pd +  8u, o2);
            store_be_f32(pd + 12u, o3);
            cpu->pc = cpu->lr;
            return true;
        }
        return false;
    }

    case 0x7F3C1970u: { // mgso.rel: transparent polygon centroid Z-sort calculation
        u8* pdesc = resolve_guest_ptr(cpu, cpu->gpr[3], 24u);
        const u8* pinit = resolve_guest_ptr(cpu, 0x7F493230u, 12u);
        const u8* pscale_num = resolve_guest_ptr(cpu, 0x7F46B080u, 8u);
        const u8* pmtx = resolve_guest_ptr(cpu, 0x7F4FD100u, 48u);
        if (pdesc && pinit && pscale_num && pmtx) {
            const u32 n = pdesc[18];
            const u32 verts_addr = load_be_u32(pdesc + 20u);
            if (n > 0u) {
                const u8* pv = resolve_guest_ptr(cpu, verts_addr, n * 16u);
                if (pv) {
                    float sx = load_be_f32(pinit + 0u);
                    float sy = load_be_f32(pinit + 4u);
                    float sz = load_be_f32(pinit + 8u);
                    for (u32 i = 0; i < n; ++i) {
                        sx += load_be_f32(pv + i * 16u + 0u);
                        sy += load_be_f32(pv + i * 16u + 4u);
                        sz += load_be_f32(pv + i * 16u + 8u);
                    }
                    const float inv_n = load_be_f32(pscale_num + 0u) / static_cast<float>(n);
                    sx *= inv_n; sy *= inv_n; sz *= inv_n;
                    const float tx = load_be_f32(pmtx +  0u) * sx + load_be_f32(pmtx +  4u) * sy + load_be_f32(pmtx +  8u) * sz + load_be_f32(pmtx + 12u);
                    const float ty = load_be_f32(pmtx + 16u) * sx + load_be_f32(pmtx + 20u) * sy + load_be_f32(pmtx + 24u) * sz + load_be_f32(pmtx + 28u);
                    const float tz = load_be_f32(pmtx + 32u) * sx + load_be_f32(pmtx + 36u) * sy + load_be_f32(pmtx + 40u) * sz + load_be_f32(pmtx + 44u);
                    if ((cpu->gpr[4] & 0x00000400u) != 0u) {
                        store_be_u32(pdesc, static_cast<u32>(static_cast<s32>(tz)));
                        cpu->pc = cpu->lr;
                        return true;
                    }
                    const u8* pproj_mtx = resolve_guest_ptr(cpu, 0x7F4FAF58u, 48u);
                    const u8* ppm = resolve_guest_ptr(cpu, 0x7F4FAF24u, 28u);
                    const u8* pvp = resolve_guest_ptr(cpu, 0x7F4FAF40u, 24u);
                    if (pproj_mtx && ppm && pvp) {
                        float proj_z = 0.0f;
                        gx_project_native(tx, ty, tz, pproj_mtx, ppm, pvp, nullptr, nullptr, &proj_z);
                        const float mult = load_be_f32(pscale_num + 4u);
                        store_be_u32(pdesc, static_cast<u32>(static_cast<s32>(mult * proj_z)));
                        cpu->pc = cpu->lr;
                        return true;
                    }
                }
            }
        }
        return false;
    }

    case 0x7F3C2808u: { // mgso.rel: billboard/bubble particle quad generator
        const u8* pdesc = resolve_guest_ptr(cpu, cpu->gpr[3], 36u);
        if (pdesc) {
            const u32 count = pdesc[18];
            if (count == 0u) {
                cpu->pc = cpu->lr;
                return true;
            }
            const u32 mtx_addr = load_be_u32(pdesc + 8u) + 64u;
            const u32 centers_addr = load_be_u32(pdesc + 20u);
            const u32 info_addr = load_be_u32(pdesc + 24u);
            const u32 out_pos_addr = load_be_u32(pdesc + 28u);
            const u32 out_uv_addr = load_be_u32(pdesc + 32u);
            const u8* pm = resolve_guest_ptr(cpu, mtx_addr, 48u);
            const u8* pc = resolve_guest_ptr(cpu, centers_addr, count * 16u);
            const u8* pi = resolve_guest_ptr(cpu, info_addr, count * 16u);
            u8* po = resolve_guest_ptr(cpu, out_pos_addr, count * 64u);
            u8* pu = resolve_guest_ptr(cpu, out_uv_addr, count * 16u);
            if (pm && pc && pi && po && pu) {
                float m[12];
                for (int k = 0; k < 12; ++k) m[k] = load_be_f32(pm + k * 4);
                for (u32 i = 0; i < count; ++i) {
                    const float sx = load_be_f32(pc + 0u);
                    const float sy = load_be_f32(pc + 4u);
                    const float sz = load_be_f32(pc + 8u);
                    const float vx = m[0] * sx + m[1] * sy + m[2] * sz + m[3];
                    const float vy = m[4] * sx + m[5] * sy + m[6] * sz + m[7];
                    const float vz = m[8] * sx + m[9] * sy + m[10] * sz + m[11];
                    const float hw = static_cast<float>(load_be_s16(pi + 8u));
                    const float hh = static_cast<float>(load_be_s16(pi + 10u));
                    const float xl = vx - hw, xr = vx + hw;
                    const float yb = vy - hh, yt = vy + hh;
                    store_be_f32(po +  0u, xl); store_be_f32(po + 48u, xl);
                    store_be_f32(po + 16u, xr); store_be_f32(po + 32u, xr);
                    store_be_f32(po +  4u, yb); store_be_f32(po + 20u, yb);
                    store_be_f32(po + 36u, yt); store_be_f32(po + 52u, yt);
                    store_be_f32(po +  8u, vz); store_be_f32(po + 24u, vz);
                    store_be_f32(po + 40u, vz); store_be_f32(po + 56u, vz);
                    std::memcpy(pu +  0u, pi +  4u, 2u); std::memcpy(pu + 12u, pi +  4u, 2u);
                    std::memcpy(pu +  4u, pi + 12u, 2u); std::memcpy(pu +  8u, pi + 12u, 2u);
                    std::memcpy(pu +  2u, pi + 14u, 2u); std::memcpy(pu +  6u, pi + 14u, 2u);
                    std::memcpy(pu + 10u, pi +  6u, 2u); std::memcpy(pu + 14u, pi +  6u, 2u);
                    pc += 16u; pi += 16u; po += 64u; pu += 16u;
                }
                cpu->pc = cpu->lr;
                return true;
            }
        }
        return false;
    }

    case 0x80046744u: { // GXProject(x [f1], y [f2], z [f3], mtx [r3], pm [r4], vp [r5], sx [r6], sy [r7], sz [r8])
        const u8* pmtx = resolve_guest_ptr(cpu, cpu->gpr[3], 48u);
        const u8* ppm = resolve_guest_ptr(cpu, cpu->gpr[4], 28u);
        const u8* pvp = resolve_guest_ptr(cpu, cpu->gpr[5], 24u);
        u8* psx = resolve_guest_ptr(cpu, cpu->gpr[6], 4u);
        u8* psy = resolve_guest_ptr(cpu, cpu->gpr[7], 4u);
        u8* psz = resolve_guest_ptr(cpu, cpu->gpr[8], 4u);
        if (pmtx && ppm && pvp && psx && psy && psz) {
            float sx = 0.0f, sy = 0.0f, sz = 0.0f;
            gx_project_native(static_cast<float>(cpu->fpr[1]), static_cast<float>(cpu->fpr[2]), static_cast<float>(cpu->fpr[3]),
                              pmtx, ppm, pvp, &sx, &sy, &sz);
            store_be_f32(psx, sx);
            store_be_f32(psy, sy);
            store_be_f32(psz, sz);
            cpu->pc = cpu->lr;
            return true;
        }
        return false;
    }

    case 0x8001BFE8u: // OSSystemCall (sc; blr): avoid aborting mod_run_blocks + extra QPC
        cpu->msr |= 0x00002000u;
        cpu->pc = cpu->lr;
        return true;

    case 0x80025FD8u: { // PSVECAdd(const Vec* a [r3], const Vec* b [r4], Vec* ab [r5])
        const u8* pa = resolve_guest_ptr(cpu, cpu->gpr[3], 12u);
        const u8* pb = resolve_guest_ptr(cpu, cpu->gpr[4], 12u);
        u8* pd = resolve_guest_ptr(cpu, cpu->gpr[5], 12u);
        if (pa && pb && pd) {
            const float x = load_be_f32(pa + 0u) + load_be_f32(pb + 0u);
            const float y = load_be_f32(pa + 4u) + load_be_f32(pb + 4u);
            const float z = load_be_f32(pa + 8u) + load_be_f32(pb + 8u);
            store_be_f32(pd + 0u, x);
            store_be_f32(pd + 4u, y);
            store_be_f32(pd + 8u, z);
            cpu->pc = cpu->lr;
            return true;
        }
        return false;
    }

    case 0x8002591Cu: { // PSMTXMultVec(const Mtx m [r3], const Vec* src [r4], Vec* dst [r5])
        const u8* pm = resolve_guest_ptr(cpu, cpu->gpr[3], 48u);
        const u8* ps = resolve_guest_ptr(cpu, cpu->gpr[4], 12u);
        u8* pd = resolve_guest_ptr(cpu, cpu->gpr[5], 12u);
        if (pm && ps && pd) {
            const float sx = load_be_f32(ps + 0u);
            const float sy = load_be_f32(ps + 4u);
            const float sz = load_be_f32(ps + 8u);
            const float dx = load_be_f32(pm +  0u) * sx + load_be_f32(pm +  4u) * sy + load_be_f32(pm +  8u) * sz + load_be_f32(pm + 12u);
            const float dy = load_be_f32(pm + 16u) * sx + load_be_f32(pm + 20u) * sy + load_be_f32(pm + 24u) * sz + load_be_f32(pm + 28u);
            const float dz = load_be_f32(pm + 32u) * sx + load_be_f32(pm + 36u) * sy + load_be_f32(pm + 40u) * sz + load_be_f32(pm + 44u);
            store_be_f32(pd + 0u, dx);
            store_be_f32(pd + 4u, dy);
            store_be_f32(pd + 8u, dz);
            cpu->pc = cpu->lr;
            return true;
        }
        return false;
    }

    case 0x7F114508u: { // mgso.rel: RowVec4_MultMtx44(const Mtx44 m [r3], const Vec4* v [r4], Vec4* dst [r5])
        const u8* pm = resolve_guest_ptr(cpu, cpu->gpr[3], 64u);
        const u8* pv = resolve_guest_ptr(cpu, cpu->gpr[4], 16u);
        u8* pd = resolve_guest_ptr(cpu, cpu->gpr[5], 16u);
        if (pm && pv && pd) {
            const float v0 = load_be_f32(pv +  0u);
            const float v1 = load_be_f32(pv +  4u);
            const float v2 = load_be_f32(pv +  8u);
            const float v3 = load_be_f32(pv + 12u);
            const float o0 = v0 * load_be_f32(pm +  0u) + v1 * load_be_f32(pm + 16u) + v2 * load_be_f32(pm + 32u) + v3 * load_be_f32(pm + 48u);
            const float o1 = v0 * load_be_f32(pm +  4u) + v1 * load_be_f32(pm + 20u) + v2 * load_be_f32(pm + 36u) + v3 * load_be_f32(pm + 52u);
            const float o2 = v0 * load_be_f32(pm +  8u) + v1 * load_be_f32(pm + 24u) + v2 * load_be_f32(pm + 40u) + v3 * load_be_f32(pm + 56u);
            const float o3 = v0 * load_be_f32(pm + 12u) + v1 * load_be_f32(pm + 28u) + v2 * load_be_f32(pm + 44u) + v3 * load_be_f32(pm + 60u);
            store_be_f32(pd +  0u, o0);
            store_be_f32(pd +  4u, o1);
            store_be_f32(pd +  8u, o2);
            store_be_f32(pd + 12u, o3);
            cpu->pc = cpu->lr;
            return true;
        }
        return false;
    }

    case 0x8002603Cu: { // PSVECNormalize(const Vec* src [r3], Vec* dst [r4])
        const u8* ps = resolve_guest_ptr(cpu, cpu->gpr[3], 12u);
        u8* pd = resolve_guest_ptr(cpu, cpu->gpr[4], 12u);
        if (ps && pd) {
            const float x = load_be_f32(ps + 0u);
            const float y = load_be_f32(ps + 4u);
            const float z = load_be_f32(ps + 8u);
            const float mag2 = x * x + y * y + z * z;
            if (mag2 > 0.0f) {
                const float inv = 1.0f / std::sqrt(mag2);
                store_be_f32(pd + 0u, x * inv);
                store_be_f32(pd + 4u, y * inv);
                store_be_f32(pd + 8u, z * inv);
                cpu->pc = cpu->lr;
                return true;
            }
        }
        return false;
    }

    case 0x800260DCu: { // PSVECDotProduct(const Vec* a [r3], const Vec* b [r4]) -> f1
        const u8* pa = resolve_guest_ptr(cpu, cpu->gpr[3], 12u);
        const u8* pb = resolve_guest_ptr(cpu, cpu->gpr[4], 12u);
        if (pa && pb) {
            const float a0 = load_be_f32(pa + 0u), a1 = load_be_f32(pa + 4u), a2 = load_be_f32(pa + 8u);
            const float b0 = load_be_f32(pb + 0u), b1 = load_be_f32(pb + 4u), b2 = load_be_f32(pb + 8u);
            const float d = a0 * b0 + a1 * b1 + a2 * b2;
            cpu->fpr[1] = static_cast<f64>(d);
            cpu->ps1[1] = static_cast<f64>(a2 * b2);
            cpu->pc = cpu->lr;
            return true;
        }
        return false;
    }

    case 0x80026020u: { // PSVECScale(const Vec* src [r3], Vec* dst [r4], f32 scale [f1])
        const u8* ps = resolve_guest_ptr(cpu, cpu->gpr[3], 12u);
        u8* pd = resolve_guest_ptr(cpu, cpu->gpr[4], 12u);
        if (ps && pd) {
            const float s = static_cast<float>(cpu->fpr[1]);
            const float x = load_be_f32(ps + 0u) * s;
            const float y = load_be_f32(ps + 4u) * s;
            const float z = load_be_f32(ps + 8u) * s;
            store_be_f32(pd + 0u, x);
            store_be_f32(pd + 4u, y);
            store_be_f32(pd + 8u, z);
            cpu->pc = cpu->lr;
            return true;
        }
        return false;
    }

    case 0x8002505Cu: { // PSMTXCopy(const Mtx src [r3], Mtx dst [r4])
        const u8* ps = resolve_guest_ptr(cpu, cpu->gpr[3], 48u);
        u8* pd = resolve_guest_ptr(cpu, cpu->gpr[4], 48u);
        if (ps && pd) {
            std::memmove(pd, ps, 48u);
            cpu->pc = cpu->lr;
            return true;
        }
        return false;
    }

    case 0x80025090u: { // PSMTXConcat(const Mtx a [r3], const Mtx b [r4], Mtx ab [r5])
        const u8* pa = resolve_guest_ptr(cpu, cpu->gpr[3], 48u);
        const u8* pb = resolve_guest_ptr(cpu, cpu->gpr[4], 48u);
        u8* pd = resolve_guest_ptr(cpu, cpu->gpr[5], 48u);
        if (pa && pb && pd) {
            float a[12], b[12], o[12];
            for (int i = 0; i < 12; ++i) {
                a[i] = load_be_f32(pa + i * 4);
                b[i] = load_be_f32(pb + i * 4);
            }
            for (int r = 0; r < 3; ++r) {
                const float a0 = a[r * 4 + 0], a1 = a[r * 4 + 1], a2 = a[r * 4 + 2], a3 = a[r * 4 + 3];
                o[r * 4 + 0] = a0 * b[0] + a1 * b[4] + a2 * b[8];
                o[r * 4 + 1] = a0 * b[1] + a1 * b[5] + a2 * b[9];
                o[r * 4 + 2] = a0 * b[2] + a1 * b[6] + a2 * b[10];
                o[r * 4 + 3] = a0 * b[3] + a1 * b[7] + a2 * b[11] + a3;
            }
            for (int i = 0; i < 12; ++i) {
                store_be_f32(pd + i * 4, o[i]);
            }
            cpu->pc = cpu->lr;
            return true;
        }
        return false;
    }

    default:
        break;
    }

    if (address == 0x8004F318u) {
        restore_canonical_audio_rodata(cpu);
        static int f318_cnt = 0;
        ++f318_cnt;
        if (rctx->verbose_logging) {
            std::printf("[TRACE-F318] #%d called from LR=0x%08X SP=0x%08X r3=0x%08X r4=0x%08X\n",
                        f318_cnt, cpu->lr, cpu->gpr[1], cpu->gpr[3], cpu->gpr[4]);
            std::printf("  fmt_spd='%s' (0x%08X) fmt_spt='%s' (0x%08X) fmt_slash='%s' (0x%08X) shared='%s' (0x%08X)\n",
                        read_guest_cstring(cpu, 0x8006319Cu).c_str(), 0x8006319Cu,
                        read_guest_cstring(cpu, 0x800631B8u).c_str(), 0x800631B8u,
                        read_guest_cstring(cpu, 0x8006318Cu).c_str(), 0x8006318Cu,
                        read_guest_cstring(cpu, 0x80063194u).c_str(), 0x80063194u);
        }
        return false;
    }

    if (address == 0x8004F270u) {
        restore_canonical_audio_rodata(cpu);
        if (rctx->verbose_logging) {
            std::string pstr = read_guest_cstring(cpu, cpu->gpr[3]);
            std::printf("[TRACE-F270] called from LR=0x%08X SP=0x%08X r3=0x%08X str='%s' r4=%u\n",
                        cpu->lr, cpu->gpr[1], cpu->gpr[3], pstr.c_str(), cpu->gpr[4]);
        }
        return false;
    }

    if (address == 0x8001258Cu) {
        // sprintf(char* dst [r3], const char* fmt [r4], ...)
        if (cpu->lr == 0x8004F3BCu || cpu->lr == 0x8004F414u || cpu->lr == 0x8004F2C4u) {
            restore_canonical_audio_rodata(cpu);
        }
        if (rctx->verbose_logging) {
            static int spr_cnt = 0;
            ++spr_cnt;
            std::string fmt = read_guest_cstring(cpu, cpu->gpr[4]);
            if (cpu->lr == 0x8004F3BCu || cpu->lr == 0x8004F414u || cpu->lr == 0x8004F2C4u || spr_cnt <= 10) {
                std::printf("[TRACE-SPRINTF] #%d dst=0x%08X fmt='%s' r5=0x%08X r6=0x%08X LR=0x%08X SP=0x%08X\n",
                            spr_cnt, cpu->gpr[3], fmt.c_str(), cpu->gpr[5], cpu->gpr[6], cpu->lr, cpu->gpr[1]);
            }
        }
        return false;
    }

    // 1. Ultra-fast native memory operations (memset / __fill_mem / memcpy)
    if (address == 0x800050B4u) {
        // memset(void* dst [r3], int val [r4], size_t n [r5])
        u32 dst = cpu->gpr[3];
        u8 val = static_cast<u8>(cpu->gpr[4] & 0xFFu);
        u32 count = cpu->gpr[5];
        u32 dst_norm = dst & 0x7FFFFFFFu;
        if (dst_norm < 0x00003000u) {
            bool is_valid_os_write = (dst_norm >= 0x100u && count <= 256u && cpu->lr < 0x80050000u);
            if (!is_valid_os_write) {
                std::printf("[GUARD-OS-PROTECT] Bloqueada sobreescritura ilegal memset sobre OS low memory! (dst=0x%08X, val=%u, count=%u, LR=0x%08X)\n",
                            dst, val, count, cpu->lr);
                std::fflush(stdout);
                cpu->gpr[3] = dst;
                cpu->pc = cpu->lr;
                return true;
            }
        }
        if (dst <= 0x80063200u && (dst + count) >= 0x80063180u) {
            std::printf("[WATCH-MEMSET-DATA] dst=0x%08X count=%u val=0x%02X PC=0x%08X LR=0x%08X SP=0x%08X\n",
                        dst, count, val, cpu->pc, cpu->lr, cpu->gpr[1]);
            std::fflush(stdout);
        }
        if (u8* ptr = resolve_guest_ptr(cpu, dst, count)) {
            std::memset(ptr, val, count);
            if (dst <= 0x80063280u && (dst + count) >= 0x80063180u) {
                restore_canonical_audio_rodata(cpu);
            }
            cpu->pc = cpu->lr;
            return true;
        }
    } else if (address == 0x800050E4u) {
        // __fill_mem(void* dst [r3], int val [r4], size_t n [r5])
        u32 dst = cpu->gpr[3];
        u8 val = static_cast<u8>(cpu->gpr[4] & 0xFFu);
        u32 count = cpu->gpr[5];
        u32 dst_norm = dst & 0x7FFFFFFFu;
        if (dst_norm < 0x00003000u) {
            bool is_valid_os_write = (dst_norm >= 0x100u && count <= 256u && cpu->lr < 0x80050000u);
            if (!is_valid_os_write) {
                std::printf("[GUARD-OS-PROTECT] Bloqueada sobreescritura ilegal __fill_mem sobre OS low memory! (dst=0x%08X, val=%u, count=%u, LR=0x%08X)\n",
                            dst, val, count, cpu->lr);
                std::fflush(stdout);
                cpu->gpr[3] = dst;
                cpu->pc = cpu->lr;
                return true;
            }
        }
        if (dst <= 0x80063280u && (dst + count) >= 0x80063180u) {
            std::printf("[WATCH-FILLMEM-DATA] dst=0x%08X count=%u val=0x%02X PC=0x%08X LR=0x%08X SP=0x%08X\n",
                        dst, count, val, cpu->pc, cpu->lr, cpu->gpr[1]);
            std::fflush(stdout);
        }
        if (u8* ptr = resolve_guest_ptr(cpu, dst, count)) {
            std::memset(ptr, val, count);
            if (dst <= 0x80063280u && (dst + count) >= 0x80063180u) {
                restore_canonical_audio_rodata(cpu);
            }
            cpu->pc = cpu->lr;
            return true;
        }
    } else if (address == 0x8000519Cu) {
        // memcpy(void* dst [r3], const void* src [r4], size_t n [r5])
        u32 dst = cpu->gpr[3];
        u32 src = cpu->gpr[4];
        u32 count = cpu->gpr[5];
        u32 dst_norm = dst & 0x7FFFFFFFu;
        if (dst <= 0x80063280u && (dst + count) >= 0x80063180u) {
            std::printf("[WATCH-MEMCPY-DATA] dst=0x%08X src=0x%08X count=%u PC=0x%08X LR=0x%08X SP=0x%08X\n",
                        dst, src, count, cpu->pc, cpu->lr, cpu->gpr[1]);
            std::fflush(stdout);
        }
        if (dst_norm < 0x00003000u) {
            bool is_valid_os_write = false;
            if (dst_norm == 0x60u && count <= 64u) {
                is_valid_os_write = true; // OSInit BI2
            } else if (dst_norm >= 0x100u && count <= 256u && cpu->lr < 0x80050000u) {
                is_valid_os_write = true; // Exception vectors
            }
            if (!is_valid_os_write) {
                std::printf("[GUARD-OS-PROTECT] Bloqueada sobreescritura ilegal memcpy sobre OS low memory! (dst=0x%08X, src=0x%08X, count=%u, LR=0x%08X)\n",
                            dst, src, count, cpu->lr);
                std::printf("                  Registers: r26=0x%08X r27=0x%08X r28=0x%08X r29=0x%08X r30=0x%08X r31=0x%08X\n",
                            cpu->gpr[26], cpu->gpr[27], cpu->gpr[28], cpu->gpr[29], cpu->gpr[30], cpu->gpr[31]);
                std::fflush(stdout);
                cpu->gpr[3] = dst;
                cpu->pc = cpu->lr;
                return true;
            }
        }
        if (rctx->verbose_logging &&
            ((dst >= 0x7F498000u && dst < 0x7F500110u) ||
             (dst >= 0x80EE7170u && dst < 0x80F4F280u))) {
            std::printf("[TRAP-MEMCPY] dst=0x%08X src=0x%08X count=%u (0x%X) LR=0x%08X PC=0x%08X\n",
                        dst, src, count, count, cpu->lr, cpu->pc);
        }
        u8* dst_ptr = resolve_guest_ptr(cpu, dst, count);
        u8* src_ptr = resolve_guest_ptr(cpu, src, count);
        if (dst_ptr && src_ptr) {
            std::memmove(dst_ptr, src_ptr, count);
            if (dst <= 0x80063280u && (dst + count) >= 0x80063180u) {
                restore_canonical_audio_rodata(cpu);
            }
            cpu->pc = cpu->lr;
            return true;
        }
    }

    if (address == 0x8003FA24u) {
        std::printf("[GFX] GXInit (0x8003FA24) iniciado | fifo=0x%08X size=0x00010000\n", cpu->gpr[3]);
    } else if (address == 0x8004B18Cu) {
        rctx->in_gx_init = true;
        std::printf("[GFX] GXInit completado exitosamente (%llu comandos GX procesados)\n",
                    static_cast<unsigned long long>(rctx->gx_cp ? rctx->gx_cp->GetCommandCount() : 0));
    } else if (address == 0x80023F70u) {
        if (cpu->gpr[4] == 0x8000D800u && cpu->lr == 0x8000D9E0u &&
            cpu->gpr[3] != 0x801EC3B8u && cpu->gpr[8] >= 18u) {
            std::printf("[THREAD-PRIO] Promoviendo hilo trabajador 0x%08X (prio %u -> 14) para evitar inanicion!\n",
                        cpu->gpr[3], cpu->gpr[8]);
            cpu->gpr[8] = 14u;
        }
        if (rctx->verbose_logging) {
            std::printf("[THREAD] OSCreateThread(func=0x%08X, stack=0x%08X, prio=%u, LR=0x%08X)\n",
                        cpu->gpr[4], cpu->gpr[6], cpu->gpr[8], cpu->lr);
        }
        if (cpu->lr == 0x80007154u) {
            cpu->gpr[3] = 1u;
            cpu->pc = cpu->lr;
            return true;
        }
    } else if (address == 0x800243F8u) {
        if (rctx->verbose_logging) {
            std::printf("[THREAD] OSResumeThread(thread=0x%08X, LR=0x%08X)\n",
                        cpu->gpr[3], cpu->lr);
        }
        if (cpu->lr == 0x80007160u) {
            cpu->gpr[3] = 1u;
            cpu->pc = cpu->lr;
            return true;
        }
    } else if (address == 0x800247F0u) {
        if (rctx->verbose_logging) {
            std::printf("[THREAD] OSSleepThread(queue=0x%08X, LR=0x%08X SP=0x%08X)\n",
                        cpu->gpr[3], cpu->lr, cpu->gpr[1]);
        }
    } else if (address == 0x800248DCu) {
        if (rctx->verbose_logging && cpu->gpr[3] == 0x7F4A3DBCu) {
            u32 sp = cpu->gpr[1];
            std::printf("[THREAD-WAKE-MOVIE] queue=0x7F4A3DBC backtrace (LR0=0x%08X):\n", cpu->lr);
            for (int f = 0; f < 8 && sp >= 0x80000000u && sp < 0x81800000u; ++f) {
                u32 next_sp = mem_read32(cpu, sp);
                u32 ret_lr = (next_sp >= 0x80000000u && next_sp < 0x81800000u) ? mem_read32(cpu, next_sp + 4u) : 0;
                std::printf("  #%d sp=0x%08X next_sp=0x%08X lr=0x%08X\n", f, sp, next_sp, ret_lr);
                sp = next_sp;
            }
        }
        if (rctx->verbose_logging) {
            std::printf("[THREAD] OSWakeupThread(queue=0x%08X, LR=0x%08X SP=0x%08X)\n",
                        cpu->gpr[3], cpu->lr, cpu->gpr[1]);
        }
    } else if (address == 0x80023578u) {
        if (rctx->verbose_logging) {
            std::printf("[SEMA] OSSignalSemaphore(sem=0x%08X, LR=0x%08X SP=0x%08X)\n",
                        cpu->gpr[3], cpu->lr, cpu->gpr[1]);
        }
    } else if (address == 0x8004DBACu) {
        if (rctx->verbose_logging) {
            std::printf("[STATUS] 0x8004DBAC called (g_status=0x%08X, LR=0x%08X)\n",
                        mem_read32(cpu, 0x8020E544u), cpu->lr);
        }
    } else if (address >= 0x7F00A000u && address <= 0x7F00A380u) {
        if (rctx->verbose_logging) {
            std::printf("[CB-TRACE] call 0x%08X (LR=0x%08X SP=0x%08X r3=0x%08X r4=0x%08X)\n",
                        address, cpu->lr, cpu->gpr[1], cpu->gpr[3], cpu->gpr[4]);
        }
    } else if (address == 0x7F3B191Cu) {
        if (rctx->verbose_logging) {
            std::printf("[CAM-SETUP 0x7F3B191C] LR=0x%08X r3=0x%08X r4=0x%08X\n", cpu->lr, cpu->gpr[3], cpu->gpr[4]);
        }
    } else if (address == 0x80025B84u) {
        // Diagnostic: MTXTranspose (0x80025B84): r3=src, r4=dst
        static int s_mtx_cnt = 0;
        if (rctx->verbose_logging || ++s_mtx_cnt <= 5) {
            u32 src = cpu->gpr[3];
            u32 dst = cpu->gpr[4];
            float sm[16];
            for (int i = 0; i < 16; ++i) {
                u32 raw = mem_read32(cpu, src + i * 4u);
                std::memcpy(&sm[i], &raw, sizeof(float));
            }
            std::printf("[MTXTranspose 0x80025B84] src=0x%08X dst=0x%08X LR=0x%08X hid2=0x%08X gqr0=0x%08X\n",
                        src, dst, cpu->lr, cpu->hid2, cpu->gqr[0]);
            std::printf("  Src Row0: [%.4f, %.4f, %.4f, %.4f]\n", sm[0], sm[1], sm[2], sm[3]);
            std::printf("  Src Row1: [%.4f, %.4f, %.4f, %.4f]\n", sm[4], sm[5], sm[6], sm[7]);
            std::printf("  Src Row2: [%.4f, %.4f, %.4f, %.4f]\n", sm[8], sm[9], sm[10], sm[11]);
            std::printf("  Src Row3: [%.4f, %.4f, %.4f, %.4f]\n", sm[12], sm[13], sm[14], sm[15]);
            if (src >= 320) {
                u32 cam_base = src - 320;
                std::printf("--- Camera Struct Dump @ 0x%08X (offsets 0..320) ---\n", cam_base);
                for (u32 off = 0; off < 320; off += 16) {
                    u32 w0 = mem_read32(cpu, cam_base + off);
                    u32 w1 = mem_read32(cpu, cam_base + off + 4);
                    u32 w2 = mem_read32(cpu, cam_base + off + 8);
                    u32 w3 = mem_read32(cpu, cam_base + off + 12);
                    float f0, f1, f2, f3;
                    std::memcpy(&f0, &w0, 4); std::memcpy(&f1, &w1, 4);
                    std::memcpy(&f2, &w2, 4); std::memcpy(&f3, &w3, 4);
                    std::printf("  +0x%03X: [%10.4f, %10.4f, %10.4f, %10.4f] | (0x%08X 0x%08X 0x%08X 0x%08X)\n",
                                off, f0, f1, f2, f3, w0, w1, w2, w3);
                }
            }
        }
    } else if (address == 0x800468B8u) {
        // Diagnostic hook: GXSetProjection(const float mtx[4][4] [r3], GXProjectionType type [r4])
        u32 mtx_ptr = cpu->gpr[3];
        u32 ptype = cpu->gpr[4];
        if (ptype == 0) {
            u32 raw0 = mem_read32(cpu, mtx_ptr);
            u32 raw5 = mem_read32(cpu, mtx_ptr + 20u);
            float m0 = 0.0f, m5 = 0.0f;
            std::memcpy(&m0, &raw0, sizeof(float));
            std::memcpy(&m5, &raw5, sizeof(float));
            if (std::fabs(m0) < 1e-4f || std::fabs(m5) < 1e-4f) {
                m0 = 2.0000f;
                m5 = 2.6667f;
                u32 r0 = 0, r5 = 0;
                std::memcpy(&r0, &m0, sizeof(float));
                std::memcpy(&r5, &m5, sizeof(float));
                mem_write32(cpu, mtx_ptr, r0);
                mem_write32(cpu, mtx_ptr + 20u, r5);
                static int patch_count = 0;
                if (++patch_count <= 20) {
                    std::printf("[GX-PROJ-REPAIR] Collapsed projection detected! Patched Row0[0]=%.4f, Row1[1]=%.4f (mtx=0x%08X)\n", m0, m5, mtx_ptr);
                }
            }
        }
        if (rctx->verbose_logging) {
            float m[16];
            for (int i = 0; i < 16; ++i) {
                u32 raw = mem_read32(cpu, mtx_ptr + i * 4u);
                std::memcpy(&m[i], &raw, sizeof(float));
            }
            std::printf("[GX-PROJ] GXSetProjection mtx=0x%08X type=%u LR=0x%08X\n", mtx_ptr, ptype, cpu->lr);
            std::printf("  Row0: [%.4f, %.4f, %.4f, %.4f]\n", m[0], m[1], m[2], m[3]);
            std::printf("  Row1: [%.4f, %.4f, %.4f, %.4f]\n", m[4], m[5], m[6], m[7]);
            std::printf("  Row2: [%.4f, %.4f, %.4f, %.4f]\n", m[8], m[9], m[10], m[11]);
            std::printf("  Row3: [%.4f, %.4f, %.4f, %.4f]\n", m[12], m[13], m[14], m[15]);
        }
    } else if (address == 0x80046A30u) {
        // Diagnostic hook: GXLoadPosMtxImm(const float mtx[3][4] [r3], u32 id [r4])
        u32 mtx_ptr = cpu->gpr[3];
        u32 mid = cpu->gpr[4];
        static int s_gxmtx_cnt = 0;
        if (mid == 0 || mid == 3 || mid == 6 || mid == 9 || mid == 60) {
            if (rctx->verbose_logging || ++s_gxmtx_cnt <= 10) {
                float m[12];
                for (int i = 0; i < 12; ++i) {
                    u32 raw = mem_read32(cpu, mtx_ptr + i * 4u);
                    std::memcpy(&m[i], &raw, sizeof(float));
                }
                std::printf("[GX-MTX] GXLoadPosMtxImm id=%u mtx=0x%08X LR=0x%08X\n", mid, mtx_ptr, cpu->lr);
                std::printf("  R0: [%.4f, %.4f, %.4f, %.4f]\n", m[0], m[1], m[2], m[3]);
                std::printf("  R1: [%.4f, %.4f, %.4f, %.4f]\n", m[4], m[5], m[6], m[7]);
                std::printf("  R2: [%.4f, %.4f, %.4f, %.4f]\n", m[8], m[9], m[10], m[11]);
            }
        }
    } else if (address == 0x80046C74u || address == 0x80046D04u) {
        if (address == 0x80046D04u) {
            if (!std::isfinite(cpu->fpr[3]) || !std::isfinite(cpu->fpr[4]) ||
                cpu->fpr[3] > 4096.0 || cpu->fpr[4] > 4096.0 ||
                cpu->fpr[3] < 0.5 || cpu->fpr[4] < 0.5) {
                static int s_vphook_repair_cnt = 0;
                if (++s_vphook_repair_cnt <= 20) {
                    std::printf("[GX-VIEWPORT-HOOK-REPAIR] frame=%u LR=0x%08X: f3(wd)=%.2f f4(ht)=%.2f -> clamped to 512x448\n",
                                rctx->frame_count, cpu->lr, cpu->fpr[3], cpu->fpr[4]);
                }
                cpu->fpr[1] = 0.0;
                cpu->fpr[2] = 0.0;
                cpu->fpr[3] = 512.0;
                cpu->fpr[4] = 448.0;
            }
        }
        if (rctx->verbose_logging) {
            std::printf("[GX-VIEWPORT %s] frame=%u LR=0x%08X SP=0x%08X\n  f1(left)=%.2f f2(top)=%.2f f3(wd)=%.2f f4(ht)=%.2f f5(nz)=%.2f f6(fz)=%.2f\n",
                        address == 0x80046C74u ? "SetViewport" : "SetViewportJitter",
                        rctx->frame_count, cpu->lr, cpu->gpr[1],
                        cpu->fpr[1], cpu->fpr[2], cpu->fpr[3], cpu->fpr[4], cpu->fpr[5], cpu->fpr[6]);
        }
    } else if (address == 0x80046420u) {
        // GXSetColorUpdate(u8 enable [r3])
        static int sc_cnt = 0;
        if (++sc_cnt <= 10) {
            std::printf("[GX-COLOR-UPDATE] enable=%u LR=0x%08X SP=0x%08X\n",
                        cpu->gpr[3], cpu->lr, cpu->gpr[1]);
        }
    } else if (address == 0x80043744u) {
        // GXCopyDisp(void* dest [r3], GXBool clear [r4]): record target XFB address and let it write to WGPIPE
        rctx->vi_xfb_address = cpu->gpr[3];
    } else if (address == 0x8004B8A8u) {
        // Post-GXCopyDisp GP FIFO synchronization: the GX processor in RecompCore already consumed WGPIPE synchronously
        if (rctx->gx_cp) {
            for (int i = 0; i < 8; ++i) {
                rctx->gx_cp->Write(0, 4);
            }
        }
        cpu->pc = cpu->lr;
        return true;
    } else if (address == 0x8004C2F0u) {
        // MGS graphics engine VBlank wait -> present OpenGL frame
#if defined(_WIN32)
        present_frame(cpu, rctx);
#endif
        if (mem_read16(cpu, 0x801EC6F0u + 712u) == 1u ||
            (rctx->reached_mgso_loop && mem_read16(cpu, 0x7F4A3A90u + 712u) == 1u)) {
            cpu->pc = 0x80023F34u; // OSYieldThread() if MovieThread or ArchiveThread is READY
            return true;
        }
        cpu->pc = cpu->lr;
        return true;
    } else if (address == 0x8004C388u) {
        cpu->pc = cpu->lr;
        return true;
    }

    // 2. Execution milestones and OSReport console
    if (address == 0x80005240u && !rctx->reached_start) {
        rctx->reached_start = true;
        std::printf("[BOOT] __start (0x80005240) alcanzado\n");
    } else if (address == 0x80006958u && !rctx->reached_main) {
        rctx->reached_main = true;
        std::printf("[BOOT] main() en main.dol (0x80006958) alcanzado | SP=0x%08X\n", cpu->gpr[1]);
    } else if (address == 0x8001E8F8u) {
        // OSReport
        std::string fmt = read_guest_cstring(cpu, cpu->gpr[3]);
        std::string msg = (fmt.find("%s") != std::string::npos)
                              ? read_guest_cstring(cpu, cpu->gpr[4])
                              : fmt;
        while (!msg.empty() && (msg.back() == '\n' || msg.back() == '\r')) msg.pop_back();
        if (!msg.empty()) {
            std::printf("[OSReport] %s\n", msg.c_str());
        }
        cpu->pc = cpu->lr;
        return true;
    } else if (address == 0x8001E978u || address == 0x8001E980u) {
        std::string file_str = read_guest_cstring(cpu, cpu->gpr[3]);
        u32 line = cpu->gpr[4];
        std::string msg_str = read_guest_cstring(cpu, cpu->gpr[5]);
        std::printf("\n========================================\n");
        std::printf("[OSPANIC TRIGGERED] %s:%u - %s (LR=0x%08X SP=0x%08X)\n",
                    file_str.c_str(), line, msg_str.c_str(), cpu->lr, cpu->gpr[1]);
        std::printf("========================================\n");
        std::fflush(stdout);
        if (file_str.find("am.c") != std::string::npos || msg_str.find("AM:") != std::string::npos) {
            std::printf("[OSPANIC BYPASS] Suppressed fatal audio panic from am.c to prevent engine freeze!\n");
            std::fflush(stdout);
            cpu->pc = cpu->lr;
            return true;
        }
    } else if (address == 0x8001BFF0u || address == 0x8001BFF4u) {
        static bool s_panic_dumped = false;
        u32 sp = cpu->gpr[1];
        u32 file_ptr = mem_read32(cpu, sp + 8);
        u32 line_val = mem_read32(cpu, sp + 12);
        u32 msg_ptr = mem_read32(cpu, sp + 16);
        std::string file_str = read_guest_cstring(cpu, file_ptr);
        std::string msg_str = read_guest_cstring(cpu, msg_ptr);
        if (!s_panic_dumped) {
            s_panic_dumped = true;
            std::printf("\n========================================\n");
            std::printf("[HALT/PANIC HIT at 0x%08X] LR=0x%08X SP=0x%08X\n", address, cpu->lr, sp);
            std::printf("  File: %s\n", file_str.c_str());
            std::printf("  Line: %u\n", line_val);
            std::printf("  Msg:  %s\n", msg_str.c_str());
            u32 cur_sp = sp;
            for (int f = 0; f < 12 && cur_sp != 0; ++f) {
                u32 next_sp = mem_read32(cpu, cur_sp);
                u32 ret_lr = mem_read32(cpu, cur_sp + 4);
                std::printf("  #%d sp=0x%08X next_sp=0x%08X lr=0x%08X\n", f, cur_sp, next_sp, ret_lr);
                cur_sp = next_sp;
            }
            std::printf("========================================\n\n");
            std::fflush(stdout);
        }
        if (file_str.find("am.c") != std::string::npos || msg_str.find("AM:") != std::string::npos) {
            std::printf("[OSHALLT BYPASS] Bypassed OSHalt infinite spin for am.c panic.\n");
            std::fflush(stdout);
            cpu->pc = cpu->lr;
            return true;
        }
    } else if (address == 0x8001D778u || address == 0x8001D934u) {
        // __OSInitAudioSystem / __OSStopAudioSystem
        cpu->pc = cpu->lr;
        return true;
    }


    if (HookResult hr = handle_dvd_card_hooks(cpu, rctx, address); hr != HookResult::Continue) {
        return hr == HookResult::ReturnTrue;
    }
    if (HookResult hr = handle_codec_and_mgso_hooks(cpu, rctx, address); hr != HookResult::Continue) {
        return hr == HookResult::ReturnTrue;
    }
    if (HookResult hr = handle_audio_vorbis_hooks(cpu, rctx, address); hr != HookResult::Continue) {
        return hr == HookResult::ReturnTrue;
    }
    static bool trace_after_d478 = false;
    static int trace_d478_count = 0;
    if (address == 0x8000D478u) {
        trace_after_d478 = true;
    }
    if (trace_after_d478 && trace_d478_count < 80) {
        ++trace_d478_count;
        std::printf("[TRACE-D478 %02d] 0x%08X (LR=0x%08X SP=0x%08X r3=0x%08X r4=0x%08X cur=0x%08X)\n",
                    trace_d478_count, address, cpu->lr, cpu->gpr[1], cpu->gpr[3], cpu->gpr[4],
                    mem_read32(cpu, 0x800000E4u));
    }

    if (rctx->reached_mgso_thread) {
        static int mgso_trace_count = 0;
        if (address >= 0x7F000000u && address < 0x7F460000u && mgso_trace_count < 40) {
            ++mgso_trace_count;
            std::printf("[MGSO-TRACE %d] call 0x%08X (LR=0x%08X SP=0x%08X)\n",
                        mgso_trace_count, address, cpu->lr, cpu->gpr[1]);
        }
    }
    if (address == 0x80023F34u) {
        // OSYieldThread()
        static int yield_count = 0;
        if (++yield_count <= 5) {
            u32 cur_thread = mem_read32(cpu, 0x800000E4u);
            u32 run_bits = mem_read32(cpu, 0x8027E0C0u);

            u32 m_state = mem_read16(cpu, 0x801EC3B8u + 712u);
            u32 m_susp = mem_read32(cpu, 0x801EC3B8u + 716u);
            u32 m_queue = mem_read32(cpu, 0x801EC3B8u + 732u);
            u32 m_pc = mem_read32(cpu, 0x801EC3B8u + 404u); // srr0
            u32 m_lr = mem_read32(cpu, 0x801EC3B8u + 132u); // lr
            u32 m_sp = mem_read32(cpu, 0x801EC3B8u + 4u);   // gpr[1]

            u32 a_state = mem_read16(cpu, 0x7F4A3A90u + 712u);
            u32 a_susp = mem_read32(cpu, 0x7F4A3A90u + 716u);
            u32 a_queue = mem_read32(cpu, 0x7F4A3A90u + 732u);
            u32 a_pc = mem_read32(cpu, 0x7F4A3A90u + 404u); // srr0
            u32 a_lr = mem_read32(cpu, 0x7F4A3A90u + 132u); // lr
            u32 a_sp = mem_read32(cpu, 0x7F4A3A90u + 4u);   // gpr[1]

            std::printf("[THREAD-DUMP %d] cur=0x%08X runBits=0x%08X\n"
                        "  MainThread   (0x801EC3B8): state=%u susp=%d queue=0x%08X PC=0x%08X LR=0x%08X SP=0x%08X\n"
                        "  ArchiveThread(0x7F4A3A90): state=%u susp=%d queue=0x%08X PC=0x%08X LR=0x%08X SP=0x%08X\n",
                        yield_count, cur_thread, run_bits,
                        m_state, (s32)m_susp, m_queue, m_pc, m_lr, m_sp,
                        a_state, (s32)a_susp, a_queue, a_pc, a_lr, a_sp);

            auto print_stack = [&](const char* name, u32 sp) {
                std::printf("  Callstack for %s (SP=0x%08X):\n", name, sp);
                u32 s = sp;
                for (int d = 0; d < 8 && s >= 0x7F000000u && s < 0x81800000u; ++d) {
                    u32 next_s = mem_read32(cpu, s);
                    u32 lr = mem_read32(cpu, s + 4);
                    std::printf("    [%d] SP=0x%08X LR=0x%08X\n", d, s, lr);
                    if (next_s <= s || next_s > s + 0x10000) break;
                    s = next_s;
                }
            };
            print_stack("MainThread", m_sp);
            print_stack("ArchiveThread", a_sp);
        }
    }

    // Cache control range functions (DCFlushRange, DCStoreRange, DCInvalidateRange, ICInvalidateRange)
    // Immediate no-op on coherent x86_64 architecture to avoid millions of dcbf/icbi iterations
    if (address == 0x8001DA20u && (cpu->lr == 0x8004C928u || cpu->lr == 0x8004C9B4u)) {
        const u32 dst_tex = (cpu->lr == 0x8004C928u) ? cpu->gpr[30] : cpu->gpr[28];
        const u32 rmode_ptr = mem_read32(cpu, cpu->gpr[31] + 8u);
        const u32 w = (rmode_ptr != 0u) ? mem_read16(cpu, rmode_ptr + 4u) : 512u;
        const u32 h = (rmode_ptr != 0u) ? mem_read16(cpu, rmode_ptr + 6u) : 448u;
        if (rctx->render_device) {
            rctx->render_device->CaptureDisplayToEfbTexture(dst_tex, w, h);
        }
        cpu->pc = (cpu->lr == 0x8004C928u) ? 0x8004C948u : 0x8004CA00u;
        return true;
    }
    if (address == 0x8001DA20u ||  // DCInvalidateRange
        address == 0x8001DA4Cu ||  // DCFlushRange
        address == 0x8001DA7Cu ||  // DCStoreRange
        address == 0x8001DAACu ||  // DCFlushRangeNoSync
        address == 0x8001DAD8u ||  // DCStoreRangeNoSync
        address == 0x8001DB04u) {  // ICInvalidateRange
        cpu->pc = cpu->lr;
        return true;
    }

    // 5. Video Interface (VI) and GX synchronization
    if (address == 0x8002C800u) {
        // VISetNextFrameBuffer(void* fb [r3])
        rctx->vi_xfb_address = cpu->gpr[3];
    } else if (address == 0x8002C86Cu) {
        // VISetBlack(BOOL black [r3])
        bool new_black = (cpu->gpr[3] != 0u);
        if (rctx->verbose_logging && new_black != rctx->vi_black) {
            std::printf("[VI-BLACK] f=%u black=%d LR=0x%08X\n",
                        rctx->frame_count, new_black ? 1 : 0, cpu->lr);
        }
        rctx->vi_black = new_black;
    } else if (address == 0x8002B64Cu || address == 0x8002C8F0u) {
        // VIWaitForRetrace()
        u32 retrace_addr = cpu->gpr[13] - 31764u;
        u32 count = mem_read32(cpu, retrace_addr) + 1u;
        mem_write32(cpu, retrace_addr, count);
        if (cpu->lr == 0x7F198050u) {
            static int s_loop_count = 0;
            s_loop_count++;
            if (cpu->gpr[31] >= 10u) {
                // Unblock the async audio/streaming thread wait (0x8027DD98),
                // free the Vorbis pool (tag 2) + scratch arena, and clear pending audio request slots.
                cleanup_stale_vorbis_decoder(cpu, rctx);
                mem_write32(cpu, 0x8027DD98u, 0u);
                for (u32 i = 0; i < 8u; ++i) {
                    const u32 slot_ea = 0x8021A4B0u + i * 268u;
                    const u32 st = mem_read32(cpu, slot_ea + 220u);
                    const u32 fl = mem_read32(cpu, slot_ea + 224u);
                    if (st != 0u && (fl & 0x10u) != 0u) {
                        mem_write32(cpu, slot_ea + 220u, 0u);
                        mem_write32(cpu, slot_ea + 224u, fl & ~0x10u);
                    }
                }
            }
            if (rctx->auto_skip && rctx->area01a_loaded && !rctx->codec_active) {
                std::printf("[AUTO-SKIP] Transicion a in-game en 'area01a' alcanzada (LR=0x7F198050).\n");
            }
            if (s_loop_count <= 25 || s_loop_count % 50 == 0) {
                u32 cnt_4ec8 = 0;
                u32 ea = 0x8021A4B0u;
                for (int i = 0; i < 8; ++i) {
                    u32 st = mem_read32(cpu, ea + 220u);
                    if (st != 0) cnt_4ec8++;
                    ea += 268u;
                }
                u32 val_69e4 = mem_read32(cpu, 0x8027DD98u);
                std::printf("[STAGE-TRANSITION] wait_frame=%d r31=%u cnt_4ec8=%u val_69e4=%u LR=0x%08X\n",
                            s_loop_count, cpu->gpr[31], cnt_4ec8, val_69e4, cpu->lr);
            }
        }
#if defined(_WIN32)
        present_frame(cpu, rctx);
#endif
        if (mem_read16(cpu, 0x801EC6F0u + 712u) == 1u ||
            (rctx->reached_mgso_loop && mem_read16(cpu, 0x7F4A3A90u + 712u) == 1u)) {
            cpu->pc = 0x80023F34u; // OSYieldThread() if MovieThread or ArchiveThread is READY
            return true;
        }
        cpu->pc = cpu->lr;
        return true;
    } else if (address == 0x80042974u || address == 0x800429C0u) {
        // GXWaitDrawDone (0x80042974) / GXDrawDone (0x800429C0)
        if (rctx->gx_cp) {
            for (int i = 0; i < 8; ++i) {
                rctx->gx_cp->Write(0, 4);
            }
        }
        mem_write8(cpu, cpu->gpr[13] - 31120u, 1u);
        cpu->pc = cpu->lr;
        return true;
    } else if (address == 0x80046538u) {
        // GXBeginDisplayList(void* list [r3], u32 size [r4])
        u32 list_addr = cpu->gpr[3];
        u32 list_size = cpu->gpr[4];
        u32 orig_lr = cpu->lr;
        u32 orig_sp = cpu->gpr[1];
        u32 gx_data = mem_read32(cpu, cpu->gpr[2] - 31328u);
        if (gx_data != 0u) {
            if (mem_read32(cpu, gx_data + 1452u) != 0u && rctx->module_call) {
                cpu->lr = 0xFFFFFFF0u;
                cpu->pc = 0x80042D8Cu;
                while (cpu->pc != 0xFFFFFFF0u) {
                    if (!rctx->module_call(cpu, cpu->pc)) break;
                }
                cpu->gpr[1] = orig_sp;
                cpu->lr = orig_lr;
            }
            if (mem_read8(cpu, gx_data + 1449u) != 0u) {
                u8* src = resolve_guest_ptr(cpu, gx_data, 1456u);
                u8* dst = resolve_guest_ptr(cpu, 0x8020B594u, 1456u);
                if (src && dst) std::memcpy(dst, src, 1456u);
            }
            mem_write8(cpu, gx_data + 1448u, 1u);
        }
        rctx->dl_active = true;
        rctx->dl_base_addr = list_addr;
        rctx->dl_write_addr = list_addr;
        rctx->dl_max_size = list_size;
        cpu->pc = orig_lr;
        return true;
    } else if (address == 0x80046600u) {
        // GXEndDisplayList() -> u32 bytes_written [r3]
        u32 orig_lr = cpu->lr;
        u32 orig_sp = cpu->gpr[1];
        u32 gx_data = mem_read32(cpu, cpu->gpr[2] - 31328u);
        if (gx_data != 0u && mem_read32(cpu, gx_data + 1452u) != 0u && rctx->module_call) {
            cpu->lr = 0xFFFFFFF0u;
            cpu->pc = 0x80042D8Cu;
            while (cpu->pc != 0xFFFFFFF0u) {
                if (!rctx->module_call(cpu, cpu->pc)) break;
            }
            cpu->gpr[1] = orig_sp;
            cpu->lr = orig_lr;
        }
        u32 raw_count = (rctx->dl_active && rctx->dl_write_addr >= rctx->dl_base_addr)
                            ? (rctx->dl_write_addr - rctx->dl_base_addr)
                            : 0u;
        u32 aligned_count = (raw_count + 31u) & ~31u;
        while (rctx->dl_active && (rctx->dl_write_addr - rctx->dl_base_addr) < aligned_count) {
            mem_write8(cpu, rctx->dl_write_addr++, 0u);
        }
        rctx->dl_active = false;
        if (gx_data != 0u) {
            if (mem_read8(cpu, gx_data + 1449u) != 0u) {
                u32 saved_bp_mask = mem_read32(cpu, gx_data + 8u);
                u8* src = resolve_guest_ptr(cpu, 0x8020B594u, 1456u);
                u8* dst = resolve_guest_ptr(cpu, gx_data, 1456u);
                if (src && dst) std::memcpy(dst, src, 1456u);
                mem_write32(cpu, gx_data + 8u, saved_bp_mask);
            }
            mem_write8(cpu, gx_data + 1448u, 0u);
        }
        cpu->gpr[3] = aligned_count;
        cpu->pc = orig_lr;
        return true;
    }

    // If we are inside the MGS main frame loop (0x7F3C7CC8), present frame at the end of each tick
    if (address == 0x7F3C7CC8u) {
        static u64 s_last_draws = 0;
        static int s_stall_ticks = 0;
        u64 cur_draws = rctx->render_device ? rctx->render_device->GetDrawCount() : 0ULL;
        if (cur_draws > 600000ULL && cur_draws == s_last_draws) {
            s_stall_ticks++;
            if (s_stall_ticks <= 5 || s_stall_ticks % 100 == 0) {
                std::printf("[ACTOR-DUMP #%d] frame=%u draws=%llu\n", s_stall_ticks, rctx->frame_count, cur_draws);
                u32 bucket_base = 0x7F4F6A68u;
                for (int b = 0; b < 12; ++b) {
                    u32 actor = mem_read32(cpu, bucket_base + b * 68u);
                    int count = 0;
                    while (actor != 0 && count < 10) {
                        u32 next = mem_read32(cpu, actor);
                        u32 fn_update = mem_read32(cpu, actor + 4u);
                        u32 flags = mem_read32(cpu, actor + 8u);
                        std::printf("  bucket[%d]: act=0x%08X update=0x%08X flags=0x%08X\n", b, actor, fn_update, flags);
                        actor = next;
                        count++;
                    }
                }
            }
        }
        s_last_draws = cur_draws;
    }

    return false;
}
