#include "random_level_generator.h"
#include <vector>
#include <random>
#include <algorithm>
#include <bitset>
#include <cmath>

namespace {

// —— 位运算工具 ——
int popcnt(uint8_t x) {
    return (int)std::bitset<8>(x).count();
}

int ctz_portable(uint8_t x) {
    if (x == 0) return 0;
    int n = 0;
    while (!(x & 1)) { x >>= 1; n++; }
    return n;
}

// —— 方向定义 ——
enum Dir {
    RIGHT = 0, LEFT = 1,
    UP = 2,    DOWN = 3,
    FRONT = 4, BACK = 5
};

const int OPPOSITE[6] = { LEFT, RIGHT, DOWN, UP, BACK, FRONT };

// 方向偏移量：(dcol, drow, dlayer)，对应 GridPos 的 (col, row, layer)
const int DIR_DELTA[6][3] = {
    { 1,  0,  0},   // RIGHT  → +x (col)
    {-1,  0,  0},   // LEFT   → -x (col)
    { 0,  0,  1},   // UP     → +y (layer)
    { 0,  0, -1},   // DOWN   → -y (layer)
    { 0,  1,  0},   // FRONT  → +z (row)
    { 0, -1,  0},   // BACK   → -z (row)
};

// —— 管道类型枚举 ——
enum GenPipeType {
    PT_EMPTY, PT_STRAIGHT, PT_L_BEND, PT_T_JUNC, PT_CROSS, PT_TERMINAL
};

// —— 管道合法性检查 ——

// 统计掩码中有几组对边
int countOppositePairs(uint8_t mask) {
    int pairs = 0;
    for (int d = 0; d < 3; d++) {
        if ((mask >> (2*d)) & 1 && (mask >> (2*d+1)) & 1) pairs++;
    }
    return pairs;
}

// 判断一组接口方向是否对应合法管道类型
bool isValidPipeSet(uint8_t mask) {
    int cnt = popcnt(mask);
    if (cnt > 4) return false;
    if (cnt <= 2) return true;
    int pairs = countOppositePairs(mask);
    if (cnt == 3) return pairs >= 1;
    if (cnt == 4) return pairs >= 2;
    return true;
}

bool canAddDir(uint8_t mask, int dir) {
    return isValidPipeSet(mask | (uint8_t)(1 << dir));
}

// —— 并查集：Kruskal 环检测 ——
class UnionFind {
public:
    std::vector<int> parent;
    std::vector<int> rank_;

    void init(int n) {
        parent.resize(n);
        rank_.assign(n, 0);
        for (int i = 0; i < n; i++) parent[i] = i;
    }

    int find(int x) {
        while (parent[x] != x) {
            parent[x] = parent[parent[x]];
            x = parent[x];
        }
        return x;
    }

    bool unite(int x, int y) {
        int rx = find(x), ry = find(y);
        if (rx == ry) return false;
        if (rank_[rx] < rank_[ry]) std::swap(rx, ry);
        parent[ry] = rx;
        if (rank_[rx] == rank_[ry]) rank_[rx]++;
        return true;
    }
};

// ============================================================
//  TreeGenerator：核心生成器（Kruskal + 剪枝 + 旋转）
// ============================================================
class TreeGenerator {
public:
    int W, H, D;
    std::vector<uint8_t> edges;      // 每个格子的接口掩码
    std::vector<int>    rotations;   // 每个格子的旋转操作 0~3（0=出厂状态）
    std::mt19937        rng;

    int idx(int l, int r, int c) const { return l*H*W + r*W + c; }

    bool inBounds(int l, int r, int c) const {
        return l>=0 && l<D && r>=0 && r<H && c>=0 && c<W;
    }

    int degree(int l, int r, int c) const {
        return popcnt(edges[idx(l,r,c)]);
    }

    GenPipeType getPipeType(int l, int r, int c) const {
        int cnt = degree(l, r, c);
        if (cnt == 0) return PT_EMPTY;
        if (cnt == 1) return PT_TERMINAL;
        if (cnt == 2) return countOppositePairs(edges[idx(l,r,c)]) >= 1
                           ? PT_STRAIGHT : PT_L_BEND;
        if (cnt == 3) return PT_T_JUNC;
        if (cnt == 4) return PT_CROSS;
        return PT_EMPTY;
    }

    // —— Kruskal 生成树 ——
    bool generate(int w, int h, int d, unsigned seed) {
        W = w; H = h; D = d;
        int total = W * H * D;
        edges.assign(total, 0);
        rng.seed(seed);

        struct Edge { int a, da, b, db; };
        std::vector<Edge> allEdges;

        for (int l = 0; l < D; l++) {
            for (int r = 0; r < H; r++) {
                for (int c = 0; c < W; c++) {
                    // 只收三个正向方向，避免重复
                    int dirs[3] = { RIGHT, UP, FRONT };
                    for (int di = 0; di < 3; di++) {
                        int dir = dirs[di];
                        int nl = l + DIR_DELTA[dir][2];
                        int nr = r + DIR_DELTA[dir][1];
                        int nc = c + DIR_DELTA[dir][0];
                        if (!inBounds(nl, nr, nc)) continue;
                        allEdges.push_back({
                            idx(l,r,c), dir,
                            idx(nl,nr,nc), OPPOSITE[dir]
                        });
                    }
                }
            }
        }

        std::shuffle(allEdges.begin(), allEdges.end(), rng);

        UnionFind uf;
        uf.init(total);
        int edgesAdded = 0;

        for (const auto& e : allEdges) {
            if (!canAddDir(edges[e.a], e.da)) continue;
            if (!canAddDir(edges[e.b], e.db)) continue;
            if (uf.find(e.a) == uf.find(e.b)) continue;

            uf.unite(e.a, e.b);
            edges[e.a] |= (1 << e.da);
            edges[e.b] |= (1 << e.db);
            edgesAdded++;

            if (edgesAdded >= total - 1) break;
        }

        for (int i = 0; i < total; i++)
            if (edges[i] == 0) return false;
        return edgesAdded == total - 1;
    }

    bool generateWithRetry(int w, int h, int d, unsigned seed, int maxRetry = 200) {
        for (int i = 0; i < maxRetry; i++)
            if (generate(w, h, d, seed + i)) return true;
        return false;
    }

    // —— EMPTY 剪枝 ——
    int pruneLeaves(float emptyRatio) {
        int total = W * H * D;
        int nTarget = (int)std::round(emptyRatio * total);

        int minKeep = std::max(5, (int)(total * 0.3));
        int maxRemovable = total - minKeep;
        if (nTarget > maxRemovable) nTarget = maxRemovable;

        int removed = 0;
        while (removed < nTarget) {
            std::vector<int> leaves;
            for (int i = 0; i < total; i++)
                if (edges[i] > 0 && popcnt(edges[i]) == 1)
                    leaves.push_back(i);

            if ((int)leaves.size() <= 1) break;

            int target = leaves[rng() % leaves.size()];
            uint8_t mask = edges[target];
            for (int d = 0; d < 6; d++) {
                if (mask & (1 << d)) {
                    int tl = target / (H * W);
                    int tr = (target % (H * W)) / W;
                    int tc = target % W;
                    int pl = tl + DIR_DELTA[d][2];
                    int pr = tr + DIR_DELTA[d][1];
                    int pc = tc + DIR_DELTA[d][0];
                    int pi = idx(pl, pr, pc);

                    edges[target] = 0;
                    edges[pi] &= ~(1 << OPPOSITE[d]);
                    removed++;
                    break;
                }
            }
        }
        return removed;
    }

    // —— 打乱旋转：约 1/3 非空格子获得随机旋转 ——
    void shuffleRotations() {
        int total = W * H * D;
        rotations.assign(total, 0);

        std::vector<int> nonEmpty;
        for (int i = 0; i < total; i++)
            if (edges[i] > 0) nonEmpty.push_back(i);

        std::shuffle(nonEmpty.begin(), nonEmpty.end(), rng);
        int shuffleCount = (int)((nonEmpty.size() + 2) / 3);

        for (int i = 0; i < shuffleCount; i++) {
            rotations[nonEmpty[i]] = (int)(rng() % 4);
        }
    }

    // —— 转换为 LevelData（代替原来的 outputJSON） ——
    // 将内部 GenPipeType 映射为 pipe.h 的 PipeType
    static PipeType toPipesgameType(GenPipeType pt) {
        switch (pt) {
            case PT_STRAIGHT: return PipeType::STRAIGHT;
            case PT_L_BEND:   return PipeType::L_BEND;
            case PT_T_JUNC:   return PipeType::T_JUNC;
            case PT_CROSS:    return PipeType::CROSS;
            case PT_TERMINAL: return PipeType::TERMINAL;
            default:          return PipeType::EMPTY;
        }
    }

    LevelData toLevelData(
        const GridPos& source,
        const std::vector<GridPos>& terminals) const
    {
        LevelData data;
        data.name   = "Random Level";
        data.width  = W;
        data.height = H;
        data.depth  = D;
        data.source = source;
        data.terminals = terminals;

        data.cells.resize(D);
        for (int l = 0; l < D; l++) {
            data.cells[l].resize(H);
            for (int r = 0; r < H; r++) {
                data.cells[l][r].resize(W);
                for (int c = 0; c < W; c++) {
                    Pipe& p = data.cells[l][r][c];
                    p.type = toPipesgameType(getPipeType(l, r, c));

                    int rot = rotations[idx(l, r, c)];
                    if (rot != 0) {
                        // 0 表示出厂状态，不推入历史；
                        // 非 0（1,2,3）表示该方向旋转一次
                        p.rotationHistory.push_back(rot);
                    }
                    // rot==0 时 rotationHistory 保持空 = 出厂状态
                }
            }
        }
        return data;
    }
};

}  // anonymous namespace

// ============================================================
//  公开接口：第12关随机关卡生成
// ============================================================
LevelData GenerateRandomLevel(uint32_t seed) {
    // —— 第12关参数：k 固定 0.2，W×H 随机 {3,4,5,6}，D 随机 {2,3,4} ——
    const int wOptions[] = {3, 4, 5, 6};
    const int hOptions[] = {3, 4, 5, 6};
    const int dOptions[] = {2, 3, 4};
    const float k = 0.2f;

    std::mt19937 rng(seed);

    int W = wOptions[rng() % 4];
    int H = hOptions[rng() % 4];
    int D = dOptions[rng() % 3];

    // 用 rng 的下一个值作为生成器种子
    unsigned genSeed = rng();

    TreeGenerator gen;

    // 1. Kruskal 生成树
    if (!gen.generateWithRetry(W, H, D, genSeed)) {
        return LevelData{};  // 极端失败，返回空 LevelData
    }

    // 2. EMPTY 剪枝
    gen.pruneLeaves(k);

    // 3. 自动选择水源：从度数 ≥2 的格子中随机选
    int total = W * H * D;
    std::vector<int> srcCandidates;
    for (int i = 0; i < total; i++)
        if (popcnt(gen.edges[i]) >= 2)
            srcCandidates.push_back(i);

    if (srcCandidates.empty()) {
        return LevelData{};
    }

    int srcIdx = srcCandidates[rng() % srcCandidates.size()];
    GridPos source;
    source.layer = srcIdx / (H * W);
    source.row   = (srcIdx % (H * W)) / W;
    source.col   = srcIdx % W;

    // 4. 自动标定终端：所有度数 = 1 且不是水源的格子
    std::vector<GridPos> terminals;
    for (int l = 0; l < D; l++) {
        for (int r = 0; r < H; r++) {
            for (int c = 0; c < W; c++) {
                if (gen.degree(l, r, c) == 1 &&
                    !(l == source.layer && r == source.row && c == source.col)) {
                    terminals.push_back({l, r, c});
                }
            }
        }
    }

    // 5. 打乱旋转
    gen.shuffleRotations();

    // 6. 输出 LevelData
    return gen.toLevelData(source, terminals);
}
