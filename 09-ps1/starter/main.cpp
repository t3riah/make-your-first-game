/*
 * MIT License
 *
 * Adapted from the PSYQo cube example in pcsx-redux/nugget
 * (psyqo/examples/cube/cube.cpp), MIT licensed. The cube
 * rendering below follows that example; the game framing,
 * names, colours, comments, and spec in SPEC.md are original
 * to Make Your First Game.
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */

// Make Your First Game, PS1 starter (v0.4.0, BUILT Nov 30, 2026).
// A flat-shaded spinning cube at 320x240. The cube is the
// player placeholder (see SPEC.md). No pad input yet: the
// PSYQo pad API varies between nugget revisions, so input
// is the first thing to add once this file is seen running.
// Do not invent pad calls before reading the examples in
// that tree. The .ps-exe built here is verified by header;
// booting it in PCSX-Redux is still unproven.
//
// PS1 rules honoured here, from 09-ps1/PS1-GUIDE.md:
// - 320x240, far polygons first: faces are inserted into an
//   ordering table by average Z, so far faces are drawn first.
// - Small polygons: one cube is 6 quads, 12 triangles, far
//   under the roughly 3,000-polygon budget.
// - Flat shading only, no textures, so there is no texture
//   wobble to hide behind.

#include "psyqo/application.hh"
#include "psyqo/fixed-point.hh"
#include "psyqo/fragments.hh"
#include "psyqo/gpu.hh"
#include "psyqo/gte-kernels.hh"
#include "psyqo/gte-registers.hh"
#include "psyqo/primitives/common.hh"
#include "psyqo/primitives/quads.hh"
#include "psyqo/scene.hh"
#include "psyqo/soft-math.hh"
#include "psyqo/trigonometry.hh"
#include "psyqo/vector.hh"

using namespace psyqo::fixed_point_literals;
using namespace psyqo::trig_literals;

static constexpr unsigned NUM_CUBE_VERTICES = 8;
static constexpr unsigned NUM_CUBE_FACES = 6;
static constexpr unsigned ORDERING_TABLE_SIZE = 240;

typedef struct {
    uint8_t vertices[4];
    psyqo::Color color;
} Face;

static constexpr psyqo::Matrix33 identity = {{
    {1.0_fp, 0.0_fp, 0.0_fp},
    {0.0_fp, 1.0_fp, 0.0_fp},
    {0.0_fp, 0.0_fp, 1.0_fp},
}};

class FirstGame final : public psyqo::Application {
    void prepare() override;
    void createScene() override;

   public:
    psyqo::Trig<> m_trig;
};

class FirstGameScene final : public psyqo::Scene {
    void start(StartReason reason) override;
    void frame() override;

    psyqo::Angle m_rot = 0;

    // Two ordering tables, one per framebuffer: a table cannot
    // be reused for both, as the previous one may not have
    // finished transferring in time.
    psyqo::OrderingTable<ORDERING_TABLE_SIZE> m_ots[2];
    // Fill commands must be sorted too, or they draw over the cube.
    psyqo::Fragments::SimpleFragment<psyqo::Prim::FastFill> m_clear[2];
    eastl::array<psyqo::Fragments::SimpleFragment<psyqo::Prim::Quad>, 6> m_quads[2];

    static constexpr psyqo::Color c_bg = {.r = 63, .g = 63, .b = 63};
    static constexpr psyqo::Vec3 c_cubeVertices[NUM_CUBE_VERTICES] = {
        {.x = -0.05, .y = -0.05, .z = -0.05}, {.x = 0.05, .y = -0.05, .z = -0.05},
        {.x = -0.05, .y = 0.05, .z = -0.05}, {.x = 0.05, .y = 0.05, .z = -0.05},
        {.x = -0.05, .y = -0.05, .z = 0.05}, {.x = 0.05, .y = -0.05, .z = 0.05},
        {.x = -0.05, .y = 0.05, .z = 0.05}, {.x = 0.05, .y = 0.05, .z = 0.05}};
    static constexpr Face c_cubeFaces[NUM_CUBE_FACES] = {
        {.vertices = {0, 1, 2, 3}, .color = {0, 0, 255}},
        {.vertices = {6, 7, 4, 5}, .color = {0, 255, 0}},
        {.vertices = {4, 5, 0, 1}, .color = {0, 255, 255}},
        {.vertices = {7, 6, 3, 2}, .color = {255, 0, 0}},
        {.vertices = {6, 4, 2, 0}, .color = {255, 0, 255}},
        {.vertices = {5, 7, 1, 3}, .color = {255, 255, 0}}};
};

static FirstGame game;
static FirstGameScene gameScene;

void FirstGame::prepare() {
    psyqo::GPU::Configuration config;
    config.set(psyqo::GPU::Resolution::W320)
        .set(psyqo::GPU::VideoMode::AUTO)
        .set(psyqo::GPU::ColorMode::C15BITS)
        .set(psyqo::GPU::Interlace::PROGRESSIVE);
    gpu().initialize(config);
}

void FirstGame::createScene() { pushScene(&gameScene); }

void FirstGameScene::start(StartReason reason) {
    psyqo::GTE::clear<psyqo::GTE::Register::TRX, psyqo::GTE::Unsafe>();
    psyqo::GTE::clear<psyqo::GTE::Register::TRY, psyqo::GTE::Unsafe>();
    psyqo::GTE::clear<psyqo::GTE::Register::TRZ, psyqo::GTE::Unsafe>();

    // Screen offset in the GTE: half the X and Y resolutions.
    psyqo::GTE::write<psyqo::GTE::Register::OFX, psyqo::GTE::Unsafe>(psyqo::FixedPoint<16>(160.0).raw());
    psyqo::GTE::write<psyqo::GTE::Register::OFY, psyqo::GTE::Unsafe>(psyqo::FixedPoint<16>(120.0).raw());

    // Projection plane distance.
    psyqo::GTE::write<psyqo::GTE::Register::H, psyqo::GTE::Unsafe>(120);

    // Set the scaling for Z averaging (matches the checked-out
    // cube example; without these, avsz4's OTZ values are not
    // scaled to this ordering table's size).
    psyqo::GTE::write<psyqo::GTE::Register::ZSF3, psyqo::GTE::Unsafe>(ORDERING_TABLE_SIZE / 3);
    psyqo::GTE::write<psyqo::GTE::Register::ZSF4, psyqo::GTE::Unsafe>(ORDERING_TABLE_SIZE / 4);
}

void FirstGameScene::frame() {
    eastl::array<psyqo::Vertex, 4> projected;

    int parity = gpu().getParity();
    auto& ot = m_ots[parity];
    auto& clear = m_clear[parity];

    gpu().getNextClear(clear.primitive, c_bg);
    gpu().chain(clear);

    // Cube sits slightly further away: translate by 512 on Z.
    psyqo::GTE::write<psyqo::GTE::Register::TRZ, psyqo::GTE::Unsafe>(512);

    // Rotation for this frame: X and Y, then Z (empty here).
    auto transform = psyqo::SoftMath::generateRotationMatrix33(m_rot, psyqo::SoftMath::Axis::X, game.m_trig);
    auto rot = psyqo::SoftMath::generateRotationMatrix33(m_rot, psyqo::SoftMath::Axis::Y, game.m_trig);
    psyqo::SoftMath::multiplyMatrix33(transform, rot, &transform);
    psyqo::SoftMath::generateRotationMatrix33(&rot, 0, psyqo::SoftMath::Axis::Z, game.m_trig);
    psyqo::SoftMath::multiplyMatrix33(transform, rot, &transform);
    psyqo::GTE::writeUnsafe<psyqo::GTE::PseudoRegister::Rotation>(transform);

    int faceNum = 0;
    for (auto face : c_cubeFaces) {
        // GTE handles 3 vertices at a time: load 3, transform,
        // check facing, then load the 4th.
        psyqo::GTE::writeUnsafe<psyqo::GTE::PseudoRegister::V0>(c_cubeVertices[face.vertices[0]]);
        psyqo::GTE::writeUnsafe<psyqo::GTE::PseudoRegister::V1>(c_cubeVertices[face.vertices[1]]);
        psyqo::GTE::writeUnsafe<psyqo::GTE::PseudoRegister::V2>(c_cubeVertices[face.vertices[2]]);
        psyqo::GTE::Kernels::rtpt();
        psyqo::GTE::Kernels::nclip();

        int32_t mac0 = 0;
        psyqo::GTE::read<psyqo::GTE::Register::MAC0>(reinterpret_cast<uint32_t*>(&mac0));
        if (mac0 <= 0) continue;  // Face points away from us.

        psyqo::GTE::read<psyqo::GTE::Register::SXY0>(&projected[0].packed);
        psyqo::GTE::writeSafe<psyqo::GTE::PseudoRegister::V0>(c_cubeVertices[face.vertices[3]]);
        psyqo::GTE::Kernels::rtps();
        psyqo::GTE::Kernels::avsz4();

        int32_t zIndex = 0;
        psyqo::GTE::read<psyqo::GTE::Register::OTZ>(reinterpret_cast<uint32_t*>(&zIndex));
        if (zIndex < 0 || zIndex >= ORDERING_TABLE_SIZE) continue;

        psyqo::GTE::read<psyqo::GTE::Register::SXY0>(&projected[1].packed);
        psyqo::GTE::read<psyqo::GTE::Register::SXY1>(&projected[2].packed);
        psyqo::GTE::read<psyqo::GTE::Register::SXY2>(&projected[3].packed);

        auto& quad = m_quads[parity][faceNum];
        quad.primitive.setPointA(projected[0]);
        quad.primitive.setPointB(projected[1]);
        quad.primitive.setPointC(projected[2]);
        quad.primitive.setPointD(projected[3]);
        quad.primitive.setColor(face.color);
        quad.primitive.setOpaque();
        // Far first: the ordering table draws by Z.
        ot.insert(quad, zIndex);
        faceNum++;
    }

    gpu().chain(ot);
    m_rot += 0.005_pi;
}

int main() { return game.run(); }
