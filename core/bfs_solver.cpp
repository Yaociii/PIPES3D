#include "bfs_solver.h"
#include <queue>
#include <vector>

namespace {

struct MoveDirection {
    int dLayer, dRow, dCol;
    Direction dir;
};

constexpr MoveDirection kDirs[6] = {
    {  1,  0,  0, Direction::UP    },
    { -1,  0,  0, Direction::DOWN  },
    {  0,  1,  0, Direction::FRONT },
    {  0, -1,  0, Direction::BACK  },
    {  0,  0,  1, Direction::RIGHT },
    {  0,  0, -1, Direction::LEFT  }
};

} // namespace

bool SolveBFS(LevelData& level, GameRuntime* rt) {
    // 1. 重置连通与冲突状态
    for (int l = 0; l < level.depth; ++l) {
        for (int r = 0; r < level.height; ++r) {
            for (int c = 0; c < level.width; ++c) {
                Pipe& p = level.cells[l][r][c];
                p.isConnected = false;
                p.connectedNetwork = -1;
                p.hasConflict = false;
            }
        }
    }

    // 兼容只有旧 source 字段的情况
    std::vector<SourceNode> sources = level.sources;
    if (sources.empty()) {
        sources.push_back({ level.source, 0 });
    }

    // 记录每个格子被哪些网络访问过（位掩码，支持最多 8 源）
    std::vector<std::vector<std::vector<uint8_t>>> netMask(
        level.depth,
        std::vector<std::vector<uint8_t>>(
            level.height,
            std::vector<uint8_t>(level.width, 0)
        )
    );

    bool anyConflict = false;

    // 对每个水源分别运行一次 BFS，以便准确发现异色交汇冲突
    for (const auto& src : sources) {
        if (src.pos.layer < 0 || src.pos.layer >= level.depth ||
            src.pos.row < 0   || src.pos.row >= level.height ||
            src.pos.col < 0   || src.pos.col >= level.width) {
            continue;
        }
        uint8_t bit = static_cast<uint8_t>(1u << (src.network & 7));
        if (netMask[src.pos.layer][src.pos.row][src.pos.col] & bit) continue;

        std::queue<GridPos> q;
        netMask[src.pos.layer][src.pos.row][src.pos.col] |= bit;
        q.push(src.pos);

        while (!q.empty()) {
            GridPos cur = q.front();
            q.pop();

            uint8_t curMask = level.cells[cur.layer][cur.row][cur.col].getInterfaceMask();

            for (const auto& d : kDirs) {
                int nl = cur.layer + d.dLayer;
                int nr = cur.row + d.dRow;
                int nc = cur.col + d.dCol;
                if (nl < 0 || nl >= level.depth || nr < 0 || nr >= level.height || nc < 0 || nc >= level.width) {
                    continue;
                }
                const Pipe& np = level.cells[nl][nr][nc];
                if (!isPipe(np.type)) continue;
                if (netMask[nl][nr][nc] & bit) continue;

                uint8_t nextMask = np.getInterfaceMask();
                Direction opp = oppositeDir(d.dir);
                bool curHas = ((curMask >> (int)d.dir) & 1) != 0;
                bool nextHas = ((nextMask >> (int)opp) & 1) != 0;
                if (curHas && nextHas) {
                    netMask[nl][nr][nc] |= bit;
                    q.push({ nl, nr, nc });
                }
            }
        }
    }

    // 写回 Pipe 状态并检查多源冲突
    for (int l = 0; l < level.depth; ++l) {
        for (int r = 0; r < level.height; ++r) {
            for (int c = 0; c < level.width; ++c) {
                uint8_t m = netMask[l][r][c];
                Pipe& p = level.cells[l][r][c];
                if (m == 0) continue;

                p.isConnected = true;
                int firstNet = -1;
                int countNets = 0;
                for (int b = 0; b < 8; ++b) {
                    if (m & (1u << b)) {
                        if (firstNet < 0) firstNet = b;
                        ++countNets;
                    }
                }
                p.connectedNetwork = firstNet;
                if (countNets > 1) {
                    p.hasConflict = true;
                    anyConflict = true;
                }
            }
        }
    }

    // 统计全部终端是否连入各自对应的正确颜色水源
    int litCount = 0;
    int totalTerms = static_cast<int>(level.terminals.size());
    for (size_t i = 0; i < level.terminals.size(); ++i) {
        const GridPos& t = level.terminals[i];
        int requiredNet = (i < level.terminalNetworks.size()) ? level.terminalNetworks[i] : 0;
        const Pipe& tp = level.cells[t.layer][t.row][t.col];
        if (tp.isConnected && !tp.hasConflict && tp.connectedNetwork == requiredNet) {
            ++litCount;
        }
    }

    if (rt) {
        rt->hasConflict = anyConflict;
        rt->connectedTerminals = litCount;
        rt->totalTerminals = totalTerms;
    }

    return !anyConflict && (litCount == totalTerms) && (totalTerms > 0);
}

bool FindFrontierHint(const LevelData& level, GridPos& outPos, uint8_t& outTargetMask) {
    // 优先级 1：冲突管道且与标准解不一致（优先化解异色短路）
    for (int l = 0; l < level.depth; ++l) {
        for (int r = 0; r < level.height; ++r) {
            for (int c = 0; c < level.width; ++c) {
                const Pipe& p = level.cells[l][r][c];
                if (isPipe(p.type) && p.solutionMask != 0 && p.hasConflict &&
                    p.getInterfaceMask() != p.solutionMask) {
                    outPos = { l, r, c };
                    outTargetMask = p.solutionMask;
                    return true;
                }
            }
        }
    }

    // 优先级 2：水源本身尚未对齐标准解
    for (const auto& s : level.sources) {
        const Pipe& sp = level.cells[s.pos.layer][s.pos.row][s.pos.col];
        if (isPipe(sp.type) && sp.solutionMask != 0 && sp.getInterfaceMask() != sp.solutionMask) {
            outPos = s.pos;
            outTargetMask = sp.solutionMask;
            return true;
        }
    }

    // 优先级 3：已通水管道本身还没转到标准解方向（位于通水前沿）
    for (int l = 0; l < level.depth; ++l) {
        for (int r = 0; r < level.height; ++r) {
            for (int c = 0; c < level.width; ++c) {
                const Pipe& p = level.cells[l][r][c];
                if (isPipe(p.type) && p.solutionMask != 0 && p.isConnected &&
                    p.getInterfaceMask() != p.solutionMask) {
                    outPos = { l, r, c };
                    outTargetMask = p.solutionMask;
                    return true;
                }
            }
        }
    }

    // 优先级 4：与已通水管道在标准解中相邻、但当前未对齐的未通水管道（真正的水流前缘！）
    for (int l = 0; l < level.depth; ++l) {
        for (int r = 0; r < level.height; ++r) {
            for (int c = 0; c < level.width; ++c) {
                const Pipe& p = level.cells[l][r][c];
                if (!isPipe(p.type) || p.solutionMask == 0 || p.getInterfaceMask() == p.solutionMask) {
                    continue;
                }
                for (const auto& d : kDirs) {
                    if (((p.solutionMask >> (int)d.dir) & 1) == 0) continue;
                    int nl = l + d.dLayer;
                    int nr = r + d.dRow;
                    int nc = c + d.dCol;
                    if (nl < 0 || nl >= level.depth || nr < 0 || nr >= level.height || nc < 0 || nc >= level.width) {
                        continue;
                    }
                    const Pipe& np = level.cells[nl][nr][nc];
                    if (np.isConnected && !np.hasConflict) {
                        outPos = { l, r, c };
                        outTargetMask = p.solutionMask;
                        return true;
                    }
                }
            }
        }
    }

    // 优先级 5：任意尚未对齐标准解的非空管道
    for (int l = 0; l < level.depth; ++l) {
        for (int r = 0; r < level.height; ++r) {
            for (int c = 0; c < level.width; ++c) {
                const Pipe& p = level.cells[l][r][c];
                if (isPipe(p.type) && p.solutionMask != 0 && p.getInterfaceMask() != p.solutionMask) {
                    outPos = { l, r, c };
                    outTargetMask = p.solutionMask;
                    return true;
                }
            }
        }
    }

    return false;
}

bool ApplyHintRotation(LevelData& level, const GridPos& pos, uint8_t targetMask) {
    if (pos.layer < 0 || pos.layer >= level.depth ||
        pos.row < 0   || pos.row >= level.height ||
        pos.col < 0   || pos.col >= level.width) {
        return false;
    }
    Pipe& p = level.cells[pos.layer][pos.row][pos.col];
    std::vector<int> ops = FindShortestRotationOps(p.type, p.rotationHistory, targetMask);
    if (ops.empty()) return false;
    for (int op : ops) {
        p.pushRotationAnimated(op);
    }
    return true;
}
