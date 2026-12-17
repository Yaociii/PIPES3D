#include "random_level_generator.h"
#include "../core/bfs_solver.h"
#include <vector>
#include <random>
#include <algorithm>
#include <bitset>
#include <cmath>

namespace {

int popcnt(uint8_t x) {
    return static_cast<int>(std::bitset<8>(x).count());
}

enum Dir {
    RIGHT = 0, LEFT = 1,
    UP = 2,    DOWN = 3,
    FRONT = 4, BACK = 5
};

const int OPPOSITE[6] = { LEFT, RIGHT, DOWN, UP, BACK, FRONT };

// (dcol, drow, dlayer)
const int DIR_DELTA[6][3] = {
    {  1,  0,  0 },   // RIGHT
    { -1,  0,  0 },   // LEFT
    {  0,  0,  1 },   // UP
    {  0,  0, -1 },   // DOWN
    {  0,  1,  0 },   // FRONT
    {  0, -1,  0 },   // BACK
};

enum GenPipeType {
    PT_EMPTY, PT_STRAIGHT, PT_L_BEND, PT_T_JUNC, PT_CROSS, PT_TERMINAL
};

int countOppositePairs(uint8_t mask) {
    int pairs = 0;
    for (int d = 0; d < 3; d++) {
        if (((mask >> (2 * d)) & 1) && ((mask >> (2 * d + 1)) & 1)) pairs++;
    }
    return pairs;
}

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
    return isValidPipeSet(static_cast<uint8_t>(mask | (1u << dir)));
}

class MultiColorUF {
public:
    std::vector<int> parent;
    std::vector<int> size;
    std::vector<int> color; // -1 = unclaimed, 0..K-1 = network id

    void init(int n) {
        parent.resize(n);
        size.assign(n, 1);
        color.assign(n, -1);
        for (int i = 0; i < n; i++) parent[i] = i;
    }

    int find(int x) {
        while (parent[x] != x) {
            parent[x] = parent[parent[x]];
            x = parent[x];
        }
        return x;
    }

    int getColor(int x) {
        return color[find(x)];
    }

    int getSize(int x) {
        return size[find(x)];
    }

    bool canUnite(int x, int y) {
        int rx = find(x), ry = find(y);
        if (rx == ry) return false;
        if (color[rx] >= 0 && color[ry] >= 0 && color[rx] != color[ry]) {
            return false;
        }
        return true;
    }

    bool unite(int x, int y) {
        int rx = find(x), ry = find(y);
        if (rx == ry) return false;
        if (color[rx] >= 0 && color[ry] >= 0 && color[rx] != color[ry]) {
            return false;
        }
        int mergedColor = (color[rx] >= 0) ? color[rx] : color[ry];
        if (size[rx] < size[ry]) std::swap(rx, ry);
        parent[ry] = rx;
        size[rx] += size[ry];
        color[rx] = mergedColor;
        return true;
    }
};

class ForestGenerator {
public:
    int W = 3, H = 3, D = 1;
    int numSources = 1;
    std::vector<uint8_t> edges;
    std::vector<int> cellNetwork;
    std::mt19937 rng;

    int idx(int l, int r, int c) const { return l * H * W + r * W + c; }

    void decode(int id, int& l, int& r, int& c) const {
        l = id / (H * W);
        r = (id % (H * W)) / W;
        c = id % W;
    }

    bool inBounds(int l, int r, int c) const {
        return l >= 0 && l < D && r >= 0 && r < H && c >= 0 && c < W;
    }

    int degree(int id) const {
        return popcnt(edges[id]);
    }

    int degree(int l, int r, int c) const {
        return popcnt(edges[idx(l, r, c)]);
    }

    GenPipeType getPipeType(int l, int r, int c) const {
        int cnt = degree(l, r, c);
        if (cnt == 0) return PT_EMPTY;
        if (cnt == 1) return PT_TERMINAL;
        if (cnt == 2) return countOppositePairs(edges[idx(l, r, c)]) >= 1
            ? PT_STRAIGHT : PT_L_BEND;
        if (cnt == 3) return PT_T_JUNC;
        if (cnt == 4) return PT_CROSS;
        return PT_EMPTY;
    }

    // 挑选彼此间距尽量大的 numSources 个种子点，确保多源在 3D 空间均匀交织
    std::vector<int> pickSeeds() {
        int total = W * H * D;
        std::vector<int> seeds;
        seeds.push_back(static_cast<int>(rng() % total));

        while ((int)seeds.size() < numSources) {
            int bestId = -1;
            int bestMinDist = -1;
            for (int id = 0; id < total; ++id) {
                int l, r, c;
                decode(id, l, r, c);
                int minD = 999999;
                for (int s : seeds) {
                    int sl, sr, sc;
                    decode(s, sl, sr, sc);
                    int dist = std::abs(l - sl) * 2 + std::abs(r - sr) + std::abs(c - sc);
                    if (dist < minD) minD = dist;
                }
                if (minD > bestMinDist || (minD == bestMinDist && (rng() % 3 == 0))) {
                    bestMinDist = minD;
                    bestId = id;
                }
            }
            if (bestId < 0) break;
            seeds.push_back(bestId);
        }
        return seeds;
    }

    // 多色随机 Kruskal / 平衡生长：构造 numSources 棵顶点完全不相交的合法管道生成树
    bool generate(int w, int h, int d, int nSources, unsigned seed) {
        W = w; H = h; D = d;
        numSources = std::max(1, std::min(3, nSources));
        int total = W * H * D;
        edges.assign(total, 0);
        cellNetwork.assign(total, -1);
        rng.seed(seed);

        struct Edge { int a, da, b, db; };
        std::vector<Edge> allEdges;
        allEdges.reserve(total * 3);

        for (int l = 0; l < D; l++) {
            for (int r = 0; r < H; r++) {
                for (int c = 0; c < W; c++) {
                    int dirs[3] = { RIGHT, UP, FRONT };
                    for (int di = 0; di < 3; di++) {
                        int dir = dirs[di];
                        int nl = l + DIR_DELTA[dir][2];
                        int nr = r + DIR_DELTA[dir][1];
                        int nc = c + DIR_DELTA[dir][0];
                        if (!inBounds(nl, nr, nc)) continue;
                        allEdges.push_back({
                            idx(l, r, c), dir,
                            idx(nl, nr, nc), OPPOSITE[dir]
                        });
                    }
                }
            }
        }

        MultiColorUF uf;
        uf.init(total);

        if (numSources == 1) {
            uf.color[0] = 0;
            std::shuffle(allEdges.begin(), allEdges.end(), rng);
            int edgesAdded = 0;
            for (const auto& e : allEdges) {
                if (!canAddDir(edges[e.a], e.da)) continue;
                if (!canAddDir(edges[e.b], e.db)) continue;
                if (!uf.unite(e.a, e.b)) continue;
                edges[e.a] |= static_cast<uint8_t>(1u << e.da);
                edges[e.b] |= static_cast<uint8_t>(1u << e.db);
                edgesAdded++;
                if (edgesAdded >= total - 1) break;
            }
            if (edgesAdded != total - 1) return false;
            for (int i = 0; i < total; ++i) {
                if (edges[i] == 0) return false;
                cellNetwork[i] = 0;
            }
            return true;
        }

        // 多源模式：先固定 K 个染色根，轮流用随机 Prim-like 步进让各色树交替缠绕生长，
        // 避免某一种颜色吃掉 90% 空间
        std::vector<int> seeds = pickSeeds();
        for (int k = 0; k < numSources; ++k) {
            uf.color[seeds[k]] = k;
        }

        // 构造邻接表用于快速前沿拓展
        std::vector<std::vector<std::pair<int, int>>> adj(total);
        for (const auto& e : allEdges) {
            adj[e.a].push_back({ e.b, e.da });
            adj[e.b].push_back({ e.a, e.db });
        }

        std::vector<std::vector<int>> treeNodes(numSources);
        for (int k = 0; k < numSources; ++k) {
            treeNodes[k].push_back(seeds[k]);
        }

        bool progress = true;
        int targetPerTree = (total + numSources - 1) / numSources;
        (void)targetPerTree;

        while (progress) {
            progress = false;
            // 先随机打乱同规模时的先后顺序，再按节点数做严格弱序 stable_sort（避免随机比较器 UB）
            std::vector<int> order(numSources);
            for (int k = 0; k < numSources; ++k) order[k] = k;
            std::shuffle(order.begin(), order.end(), rng);
            std::stable_sort(order.begin(), order.end(), [&](int a, int b) {
                return treeNodes[a].size() < treeNodes[b].size();
            });

            for (int k : order) {
                // 收集当前树 k 的所有合法向外拓展候选边（指向尚未归属的格子）
                struct Cand { int u, dir, v; };
                std::vector<Cand> cands;
                for (int u : treeNodes[k]) {
                    for (auto [v, dir] : adj[u]) {
                        if (uf.getColor(v) != -1) continue;
                        if (!canAddDir(edges[u], dir)) continue;
                        if (!canAddDir(edges[v], OPPOSITE[dir])) continue;
                        cands.push_back({ u, dir, v });
                    }
                }
                if (cands.empty()) continue;

                // 优先选一些有“立体穿插感”的边（适度鼓励换层或拐弯）
                const Cand& chosen = cands[rng() % cands.size()];
                uf.unite(chosen.u, chosen.v);
                edges[chosen.u] |= static_cast<uint8_t>(1u << chosen.dir);
                edges[chosen.v] |= static_cast<uint8_t>(1u << OPPOSITE[chosen.dir]);
                treeNodes[k].push_back(chosen.v);
                progress = true;
            }
        }

        // 检查每棵树的规模是否均衡且充足
        int minTreeSize = std::max(5, total / (numSources * 2));
        for (int k = 0; k < numSources; ++k) {
            if ((int)treeNodes[k].size() < minTreeSize) return false;
            int deg2Count = 0;
            int leafCount = 0;
            for (int u : treeNodes[k]) {
                int dg = degree(u);
                if (dg >= 2) deg2Count++;
                if (dg == 1) leafCount++;
            }
            if (deg2Count < 1 || leafCount < 2) return false;
        }

        for (int i = 0; i < total; ++i) {
            if (edges[i] == 0) {
                cellNetwork[i] = -1;
            } else {
                cellNetwork[i] = uf.getColor(i);
            }
        }
        return true;
    }

    bool generateWithRetry(int w, int h, int d, int nSources, unsigned seed, int maxRetry = 300) {
        for (int i = 0; i < maxRetry; i++) {
            if (generate(w, h, d, nSources, seed + i * 7919u)) return true;
        }
        return false;
    }

    int pruneLeaves(float emptyRatio) {
        int total = W * H * D;
        int curNonEmpty = 0;
        for (int i = 0; i < total; ++i) if (edges[i] > 0) curNonEmpty++;

        int nTarget = static_cast<int>(std::round(emptyRatio * total));
        int alreadyEmpty = total - curNonEmpty;
        int toRemove = std::max(0, nTarget - alreadyEmpty);

        int minPerNet = std::max(5, (total / std::max(1, numSources)) / 3);
        int removed = 0;

        while (removed < toRemove) {
            // 统计每个网络当前剩余格数和度数>=2的格数
            std::vector<int> netNodes(numSources, 0);
            std::vector<int> netLeaves(numSources, 0);
            for (int i = 0; i < total; ++i) {
                if (edges[i] == 0 || cellNetwork[i] < 0) continue;
                netNodes[cellNetwork[i]]++;
                if (popcnt(edges[i]) == 1) netLeaves[cellNetwork[i]]++;
            }

            std::vector<int> candidates;
            for (int i = 0; i < total; ++i) {
                if (edges[i] == 0 || popcnt(edges[i]) != 1) continue;
                int net = cellNetwork[i];
                if (net < 0) continue;
                if (netNodes[net] <= minPerNet) continue;
                candidates.push_back(i);
            }
            if (candidates.empty()) break;

            int target = candidates[rng() % candidates.size()];
            uint8_t mask = edges[target];
            int dFound = -1;
            for (int d = 0; d < 6; ++d) {
                if (mask & (1u << d)) { dFound = d; break; }
            }
            if (dFound < 0) break;

            int tl, tr, tc;
            decode(target, tl, tr, tc);
            int pi = idx(tl + DIR_DELTA[dFound][2], tr + DIR_DELTA[dFound][1], tc + DIR_DELTA[dFound][0]);

            // 预试删除，确保删完后该网络仍至少有 1 个度>=2节点和 2 个叶子
            uint8_t oldParent = edges[pi];
            int oldNet = cellNetwork[target];
            edges[target] = 0;
            cellNetwork[target] = -1;
            edges[pi] &= static_cast<uint8_t>(~(1u << OPPOSITE[dFound]));

            int deg2 = 0, leaves = 0;
            for (int i = 0; i < total; ++i) {
                if (cellNetwork[i] == oldNet && edges[i] > 0) {
                    int dg = popcnt(edges[i]);
                    if (dg >= 2) deg2++;
                    if (dg == 1) leaves++;
                }
            }
            if (deg2 < 1 || leaves < 2) {
                // 回滚
                edges[target] = mask;
                cellNetwork[target] = oldNet;
                edges[pi] = oldParent;
                break;
            }
            removed++;
        }
        return removed;
    }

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

    LevelData buildLevelData(const std::string& name) {
        LevelData data;
        data.name = name;
        data.width = W;
        data.height = H;
        data.depth = D;
        data.sourceCount = numSources;

        int total = W * H * D;

        // 1. 为每个网络选一个水源（优先选度数 >= 2，最好在网络中部的节点）
        for (int net = 0; net < numSources; ++net) {
            std::vector<int> cands;
            for (int i = 0; i < total; ++i) {
                if (cellNetwork[i] == net && popcnt(edges[i]) >= 2) {
                    cands.push_back(i);
                }
            }
            if (cands.empty()) return LevelData{};
            int srcId = cands[rng() % cands.size()];
            int l, r, c;
            decode(srcId, l, r, c);
            data.sources.push_back({ { l, r, c }, net });
        }
        data.source = data.sources[0].pos;

        // 2. 收集所有终端及其所属网络
        for (int l = 0; l < D; ++l) {
            for (int r = 0; r < H; ++r) {
                for (int c = 0; c < W; ++c) {
                    int id = idx(l, r, c);
                    if (edges[id] > 0 && popcnt(edges[id]) == 1) {
                        bool isSrc = false;
                        for (const auto& s : data.sources) {
                            if (s.pos.layer == l && s.pos.row == r && s.pos.col == c) {
                                isSrc = true;
                                break;
                            }
                        }
                        if (!isSrc) {
                            data.terminals.push_back({ l, r, c });
                            data.terminalNetworks.push_back(cellNetwork[id]);
                        }
                    }
                }
            }
        }

        // 3. 填充管道并保存标准解 + 充分随机打乱
        data.cells.resize(D);
        for (int l = 0; l < D; ++l) {
            data.cells[l].resize(H);
            for (int r = 0; r < H; ++r) {
                data.cells[l][r].resize(W);
                for (int c = 0; c < W; ++c) {
                    int id = idx(l, r, c);
                    Pipe& p = data.cells[l][r][c];
                    p.type = toPipesgameType(getPipeType(l, r, c));
                    p.solutionMask = edges[id];
                    p.solutionNetwork = cellNetwork[id];

                    if (p.type == PipeType::EMPTY) continue;

                    // 先把管道对齐到标准解（作为打乱基准），然后随机旋转 1~3 步让初始朝向自然多样
                    std::vector<int> solvedOps = FindShortestRotationOps(p.type, {}, p.solutionMask);
                    p.rotationHistory = solvedOps;

                    // 约 75% 的管道被打乱到非标准解方向
                    if ((rng() % 100) < 75) {
                        for (int attempt = 0; attempt < 6; ++attempt) {
                            std::vector<int> candidate = solvedOps;
                            int steps = 1 + static_cast<int>(rng() % 3);
                            for (int s = 0; s < steps; ++s) {
                                candidate.push_back(static_cast<int>(rng() % 4));
                            }
                            Pipe probe;
                            probe.type = p.type;
                            probe.rotationHistory = candidate;
                            uint8_t newMask = probe.getInterfaceMask();
                            if (newMask != p.solutionMask) {
                                // 精简为从出厂态到 newMask 的最短操作序列，JSON 更干净
                                p.rotationHistory = FindShortestRotationOps(p.type, {}, newMask);
                                break;
                            }
                        }
                    }
                }
            }
        }

        // 4. 确保初始状态绝不是“开局即通关”
        if (SolveBFS(data, nullptr)) {
            // 强制打乱水源节点
            GridPos sp = data.sources[0].pos;
            Pipe& spPipe = data.cells[sp.layer][sp.row][sp.col];
            for (int op = 0; op < 4; ++op) {
                spPipe.rotationHistory.push_back(op);
                if (!SolveBFS(data, nullptr)) break;
            }
        }

        return data;
    }
};

} // namespace

LevelData GenerateCustomLevel(
    int width,
    int height,
    int depth,
    float emptyRatio,
    int numSources,
    uint32_t seed,
    const std::string& name)
{
    ForestGenerator gen;
    if (!gen.generateWithRetry(width, height, depth, numSources, seed)) {
        // 如果极端尺寸/多源组合失败，退回单源重试
        if (!gen.generateWithRetry(width, height, depth, 1, seed + 1337u)) {
            return LevelData{};
        }
    }
    gen.pruneLeaves(emptyRatio);
    return gen.buildLevelData(name);
}

LevelData GenerateRandomLevel(uint32_t seed) {
    std::mt19937 rng(seed);

    // 随机 1~3 个互不相交水源！（偏向 2 源和 3 源以提升趣味性）
    const int srcOptions[] = { 1, 2, 2, 3 };
    int numSources = srcOptions[rng() % 4];

    int W = 4, H = 4, D = 2;
    float k = 0.18f;

    if (numSources == 1) {
        const int wOpts[] = { 4, 5, 6, 7 };
        const int hOpts[] = { 4, 5, 6 };
        const int dOpts[] = { 2, 3 };
        W = wOpts[rng() % 4];
        H = hOpts[rng() % 3];
        D = dOpts[rng() % 2];
        if (W == 7 && H == 6 && D == 3) D = 2; // 控制视觉舒适度
        k = 0.20f;
    } else if (numSources == 2) {
        const int wOpts[] = { 4, 5, 6 };
        const int hOpts[] = { 4, 5, 6 };
        const int dOpts[] = { 2, 3 };
        W = wOpts[rng() % 3];
        H = hOpts[rng() % 3];
        D = dOpts[rng() % 2];
        k = 0.16f;
    } else {
        const int wOpts[] = { 5, 6 };
        const int hOpts[] = { 5, 6 };
        const int dOpts[] = { 2, 3 };
        W = wOpts[rng() % 2];
        H = hOpts[rng() % 2];
        D = dOpts[rng() % 2];
        k = 0.14f;
    }

    unsigned genSeed = rng();
    return GenerateCustomLevel(W, H, D, k, numSources, genSeed, "Endless Workshop");
}
