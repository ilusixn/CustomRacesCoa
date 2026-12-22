#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstring>

// Seats wardrobe pieces that are modelled in place on one stock body (Item\ObjectComponents\*\collections_*_<code>_<sex>.m2) on any skeleton.
namespace CollectionFit {
struct Joint { float x, y, z; };
// Joints of the stock HD bodies for links 55-63: right foot, shin, thigh, forearm; left foot, shin, thigh, forearm; chest.
struct Donor { const char* code; int sex; Joint joints[9]; };
inline constexpr Donor kDonors[] = {
    {"Hu", 0, {{-0.093f, -0.215f, 0.112f}, {0.003f, -0.165f, 0.602f}, {0.031f, -0.121f, 1.040f}, {-0.128f, -0.374f, 1.291f}, {-0.093f, 0.216f, 0.112f}, {0.003f, 0.166f, 0.602f}, {0.031f, 0.122f, 1.040f}, {-0.128f, 0.374f, 1.291f}, {0.016f, -0.000f, 1.429f}}},
    {"Hu", 1, {{-0.057f, -0.087f, 0.089f}, {-0.002f, -0.087f, 0.589f}, {0.030f, -0.087f, 1.091f}, {-0.059f, -0.372f, 1.365f}, {-0.057f, 0.087f, 0.089f}, {-0.002f, 0.087f, 0.589f}, {0.030f, 0.087f, 1.091f}, {-0.059f, 0.372f, 1.365f}, {-0.029f, -0.001f, 1.388f}}},
    {"Or", 0, {{-0.031f, -0.334f, 0.221f}, {0.044f, -0.267f, 0.716f}, {0.018f, -0.051f, 1.386f}, {-0.118f, -0.481f, 1.491f}, {-0.031f, 0.334f, 0.221f}, {0.044f, 0.267f, 0.716f}, {0.018f, 0.051f, 1.386f}, {-0.118f, 0.481f, 1.491f}, {-0.023f, 0.000f, 1.631f}}},
    {"Or", 1, {{-0.044f, -0.237f, 0.130f}, {0.034f, -0.178f, 0.663f}, {0.037f, -0.051f, 1.208f}, {0.002f, -0.294f, 1.379f}, {-0.044f, 0.237f, 0.130f}, {0.034f, 0.178f, 0.663f}, {0.037f, 0.051f, 1.208f}, {0.002f, 0.294f, 1.379f}, {0.064f, 0.000f, 1.421f}}},
    {"Dw", 0, {{-0.087f, -0.209f, 0.109f}, {-0.063f, -0.175f, 0.413f}, {-0.053f, -0.139f, 0.724f}, {-0.123f, -0.337f, 0.951f}, {-0.087f, 0.209f, 0.109f}, {-0.063f, 0.175f, 0.413f}, {-0.053f, 0.139f, 0.724f}, {-0.123f, 0.337f, 0.951f}, {-0.057f, 0.000f, 1.080f}}},
    {"Dw", 1, {{-0.130f, -0.179f, 0.113f}, {-0.078f, -0.157f, 0.396f}, {-0.083f, -0.029f, 0.769f}, {-0.142f, -0.386f, 0.972f}, {-0.130f, 0.179f, 0.113f}, {-0.078f, 0.157f, 0.396f}, {-0.083f, 0.029f, 0.769f}, {-0.142f, 0.386f, 0.972f}, {-0.147f, 0.000f, 0.977f}}},
    {"Ni", 0, {{-0.120f, -0.238f, 0.191f}, {0.009f, -0.184f, 0.778f}, {0.031f, -0.132f, 1.359f}, {-0.114f, -0.382f, 1.636f}, {-0.120f, 0.238f, 0.191f}, {0.009f, 0.184f, 0.778f}, {0.031f, 0.132f, 1.359f}, {-0.114f, 0.382f, 1.636f}, {-0.085f, 0.000f, 1.834f}}},
    {"Ni", 1, {{-0.129f, -0.197f, 0.108f}, {-0.035f, -0.149f, 0.703f}, {-0.018f, -0.023f, 1.432f}, {-0.105f, -0.461f, 1.713f}, {-0.129f, 0.199f, 0.108f}, {-0.035f, 0.150f, 0.703f}, {-0.018f, 0.025f, 1.432f}, {-0.105f, 0.461f, 1.713f}, {-0.021f, 0.000f, 1.611f}}},
    {"Sc", 0, {{-0.170f, -0.109f, 0.106f}, {-0.083f, -0.121f, 0.625f}, {-0.125f, -0.029f, 1.194f}, {-0.017f, -0.537f, 1.470f}, {-0.170f, 0.109f, 0.106f}, {-0.083f, 0.121f, 0.625f}, {-0.125f, 0.029f, 1.194f}, {-0.017f, 0.537f, 1.470f}, {-0.154f, 0.000f, 1.538f}}},
    {"Sc", 1, {{-0.023f, -0.057f, 0.106f}, {0.005f, -0.068f, 0.596f}, {0.009f, -0.081f, 1.108f}, {-0.034f, -0.385f, 1.376f}, {-0.023f, 0.057f, 0.106f}, {0.005f, 0.068f, 0.596f}, {0.009f, 0.081f, 1.108f}, {-0.034f, 0.385f, 1.376f}, {0.019f, -0.000f, 1.410f}}},
    {"Ta", 0, {{-0.039f, -0.248f, 0.300f}, {-0.067f, -0.236f, 0.479f}, {0.003f, -0.201f, 1.002f}, {-0.040f, -0.689f, 1.428f}, {-0.039f, 0.248f, 0.300f}, {-0.067f, 0.236f, 0.479f}, {0.003f, 0.201f, 1.002f}, {-0.040f, 0.689f, 1.428f}, {-0.084f, 0.000f, 1.467f}}},
    {"Ta", 1, {{-0.054f, -0.250f, 0.306f}, {-0.132f, -0.236f, 0.514f}, {0.000f, -0.194f, 1.161f}, {-0.110f, -0.531f, 1.522f}, {-0.054f, 0.250f, 0.306f}, {-0.132f, 0.236f, 0.514f}, {0.000f, 0.194f, 1.161f}, {-0.110f, 0.531f, 1.522f}, {-0.084f, 0.000f, 1.471f}}},
    {"Gn", 0, {{-0.063f, -0.139f, 0.082f}, {-0.025f, -0.126f, 0.201f}, {-0.029f, -0.042f, 0.409f}, {-0.104f, -0.254f, 0.505f}, {-0.063f, 0.140f, 0.082f}, {-0.025f, 0.126f, 0.201f}, {-0.029f, 0.044f, 0.409f}, {-0.104f, 0.254f, 0.505f}, {-0.051f, 0.000f, 0.516f}}},
    {"Gn", 1, {{-0.113f, -0.138f, 0.066f}, {-0.080f, -0.121f, 0.183f}, {-0.096f, -0.029f, 0.351f}, {-0.143f, -0.192f, 0.469f}, {-0.113f, 0.138f, 0.066f}, {-0.080f, 0.121f, 0.183f}, {-0.096f, 0.029f, 0.351f}, {-0.143f, 0.192f, 0.469f}, {-0.114f, -0.001f, 0.465f}}},
    {"Tr", 0, {{-0.117f, -0.213f, 0.166f}, {-0.032f, -0.180f, 0.792f}, {-0.019f, -0.132f, 1.600f}, {-0.097f, -0.708f, 1.994f}, {-0.117f, 0.217f, 0.166f}, {-0.032f, 0.180f, 0.792f}, {-0.019f, 0.132f, 1.600f}, {-0.097f, 0.708f, 1.994f}, {-0.110f, 0.000f, 2.105f}}},
    {"Tr", 1, {{-0.123f, -0.174f, 0.100f}, {-0.025f, -0.140f, 0.727f}, {-0.071f, -0.106f, 1.360f}, {-0.106f, -0.445f, 1.695f}, {-0.123f, 0.174f, 0.100f}, {-0.025f, 0.140f, 0.727f}, {-0.071f, 0.106f, 1.360f}, {-0.106f, 0.445f, 1.695f}, {-0.027f, 0.000f, 1.740f}}},
    {"Be", 0, {{-0.109f, -0.208f, 0.136f}, {-0.033f, -0.159f, 0.660f}, {0.026f, -0.112f, 1.155f}, {-0.098f, -0.405f, 1.473f}, {-0.109f, 0.208f, 0.136f}, {-0.033f, 0.159f, 0.660f}, {0.026f, 0.112f, 1.155f}, {-0.098f, 0.405f, 1.473f}, {-0.072f, 0.000f, 1.559f}}},
    {"Be", 1, {{-0.101f, -0.082f, 0.081f}, {-0.041f, -0.082f, 0.601f}, {-0.041f, -0.082f, 1.117f}, {-0.098f, -0.303f, 1.352f}, {-0.101f, 0.082f, 0.081f}, {-0.041f, 0.082f, 0.601f}, {-0.041f, 0.082f, 1.117f}, {-0.098f, 0.303f, 1.352f}, {-0.025f, 0.000f, 1.396f}}},
    {"Dr", 0, {{0.023f, -0.311f, 0.230f}, {-0.115f, -0.260f, 0.599f}, {0.021f, -0.167f, 1.287f}, {-0.001f, -0.625f, 1.731f}, {0.023f, 0.311f, 0.230f}, {-0.115f, 0.260f, 0.599f}, {0.021f, 0.167f, 1.287f}, {-0.001f, 0.625f, 1.731f}, {0.017f, 0.000f, 1.741f}}},
    {"Dr", 1, {{0.057f, -0.218f, 0.063f}, {-0.065f, -0.182f, 0.482f}, {0.050f, -0.100f, 1.336f}, {-0.019f, -0.455f, 1.759f}, {0.057f, 0.219f, 0.063f}, {-0.065f, 0.182f, 0.482f}, {0.050f, 0.100f, 1.336f}, {-0.019f, 0.455f, 1.759f}, {0.069f, -0.001f, 1.733f}}},
};

enum class Seat { Own, Frame, Drop };   // the model's own socket holds it / use the frame below / this body has no place for it
struct Frame { uint32_t bone = 0; float x = 0.f, y = 0.f, z = 0.f, scale = 1.f; };
constexpr int kNone = -1;

inline bool Piece(uint32_t link, const char* file) { return link >= 55 && link <= 63 && file && std::strstr(file, "collections"); }

// The ten classic bodies hold every piece on their own sockets; without the HD patch their link numbers even mean other limbs.
inline bool StockBody(const char* file) {
    static const char* const names[] = {"human", "orc", "dwarf", "nightelf", "scourge", "tauren", "gnome", "troll", "bloodelf", "draenei"};
    if (!file || std::strncmp(file, "character\\", 10) != 0) return false;
    for (const char* name : names) {
        const size_t n = std::strlen(name);
        const char* base = std::strrchr(file, '\\') + 1;
        if (std::strncmp(file + 10, name, n) == 0 && file[10 + n] == '\\' && std::strncmp(base, name, n) == 0) return true;
    }
    return false;
}

inline const Donor* DonorOf(const char* file) {
    const char* dot = file ? std::strrchr(file, '.') : nullptr;
    if (!dot || dot - file < 6 || dot[-2] != '_' || dot[-5] != '_') return nullptr;
    const auto low = [](char c) { return c >= 'A' && c <= 'Z' ? char(c + 32) : c; };
    for (const Donor& d : kDonors)
        if (low(dot[-4]) == low(d.code[0]) && low(dot[-3]) == low(d.code[1]) && low(dot[-1]) == (d.sex ? 'f' : 'm')) return &d;
    return nullptr;
}

template <class Data> int Bone(const Data& d, uint32_t link) {   // the bone an attachment id hangs on
    const uint32_t at = link < d.m_attachmentIndicesById.m_count ? d.m_attachmentIndicesById[link] : 0xffff;
    return at < d.m_attachments.m_count && d.m_attachments[at].m_bone < d.m_bones.m_count ? int(d.m_attachments[at].m_bone) : kNone;
}

template <class Data> int Up(const Data& d, int bone) {
    const uint32_t up = d.m_bones[bone].m_parentIndex;
    return up < d.m_bones.m_count ? int(up) : kNone;
}

template <class Data> int KeyBone(const Data& d, uint32_t key) {
    const uint32_t bone = key < d.m_boneIndicesById.m_count ? d.m_boneIndicesById[key] : 0xffff;
    return bone < d.m_bones.m_count ? int(bone) : kNone;
}

template <class Data> float Apart(const Data& d, int a, int b) {
    const auto& p = d.m_bones[a].m_pivot;
    const auto& q = d.m_bones[b].m_pivot;
    return std::max({std::fabs(p.x - q.x), std::fabs(p.y - q.y), std::fabs(p.z - q.z)});
}

// The skinned joint a link (55-63) belongs to, found from the feet, hands and collar bones; matches the authored sockets of all 20 stock bodies.
template <class Data> int JointBone(const Data& d, uint32_t link) {
    if (link == 63) {
        const int collar = KeyBone(d, 3) != kNone ? KeyBone(d, 3) : KeyBone(d, 2);
        return collar == kNone ? kNone : Up(d, collar);
    }
    if (link == 58 || link == 62) {
        const int arm = KeyBone(d, link == 58 ? 1 : 0);
        int bone = Bone(d, link == 58 ? 1 : 2);
        if (arm == kNone) return kNone;
        while (bone != kNone && Up(d, bone) != arm) bone = Up(d, bone);
        return bone;
    }
    int feet[2] = {Bone(d, 48), Bone(d, 47)};
    if (feet[0] == kNone || feet[1] == kNone) return kNone;
    for (int& foot : feet) {
        const int up = Up(d, foot);
        if (up != kNone && std::fabs(d.m_bones[foot].m_pivot.z - d.m_bones[up].m_pivot.z) < .03f && Apart(d, foot, up) < .12f) foot = up;
    }
    if (d.m_bones[feet[0]].m_pivot.y > d.m_bones[feet[1]].m_pivot.y) std::swap(feet[0], feet[1]);
    const int foot = feet[link > 58], other = feet[link < 58];
    const auto above = [&](int bone) { for (int b = other; b != kNone; b = Up(d, b)) if (b == bone) return true; return false; };
    int shin = kNone, thigh = kNone;
    for (int b = foot; b != kNone && !above(b); b = Up(d, b)) {
        if (shin == kNone && Apart(d, b, foot) >= .05f) shin = b;
        thigh = b;
    }
    if (thigh == kNone) return kNone;
    const uint32_t part = (link - 55) % 4;
    return part == 0 ? foot : shin == kNone ? kNone : part == 1 ? shin : thigh;
}

template <class Data> Seat Fit(const Data& d, uint32_t link, const char* file, Frame& out) {
    int own = Bone(d, link);
    if (own != kNone) {   // a socket with an offset only counts below the hip (Gnome feet); the Void Elf's sits at the head
        const auto& p = d.m_attachments[d.m_attachmentIndicesById[link]].m_position;
        const uint32_t helm = 11 < d.m_attachmentIndicesById.m_count ? d.m_attachmentIndicesById[11] : 0xffff;
        const float height = helm < d.m_attachments.m_count ? std::clamp(d.m_attachments[helm].m_position.z, 1.52f, 3.04f) : 1.9f;
        const bool limb = link != 58 && link != 62 && link != 63;
        if (std::fabs(p.x) + std::fabs(p.y) + std::fabs(p.z) >= .01f && !(limb && p.z < .6f * height)) own = kNone;
    }
    const int joint = JointBone(d, link);
    const Donor* donor = DonorOf(file);
    if (joint == kNone) return own != kNone ? Seat::Own : Seat::Drop;
    out = Frame{uint32_t(own != kNone ? own : joint)};
    if (!donor) return own != kNone ? Seat::Own : Seat::Frame;   // made for the race itself
    float sum = 0.f;
    int count = 0;
    for (const uint32_t at : {57u, 63u}) {
        const int bone = JointBone(d, at);
        if (bone == kNone || d.m_bones[bone].m_pivot.z <= 0.f) continue;
        sum += d.m_bones[bone].m_pivot.z / donor->joints[at - 55].z;
        count++;
    }
    if (!count) return own != kNone ? Seat::Own : Seat::Drop;
    out.scale = sum / float(count);
    const auto& to = d.m_bones[joint].m_pivot;
    const Joint& from = donor->joints[link - 55];
    out.x = to.x - out.scale * from.x;
    out.y = to.y - out.scale * from.y;
    out.z = to.z - out.scale * from.z;
    const float off = std::sqrt(out.x * out.x + out.y * out.y + out.z * out.z) / out.scale;
    if (std::fabs(out.scale - 1.f) < .02f && off < .03f) {   // the same body: keep the authored placement
        out.x = out.y = out.z = 0.f;
        out.scale = 1.f;
        return own != kNone ? Seat::Own : Seat::Frame;
    }
    return off > .5f ? Seat::Drop : Seat::Frame;   // a limb in another place altogether (Mantid feet, Centaur legs)
}
}
