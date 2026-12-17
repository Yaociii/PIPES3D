#include "i18n.h"
#include <array>

namespace {

Language g_currentLanguage = Language::ZH;

struct LocalizedEntry {
    const char* zh;
    const char* en;
    const char* ja;
};

constexpr std::array<LocalizedEntry, static_cast<size_t>(TextId::COUNT)> kTable = {{
    // Title & Main Menu
    { "PIPES 3D", "PIPES 3D", "PIPES 3D" },
    { "立体体素管道解谜", "3D Voxel Pipe Puzzle", "3Dボクセル配管パズル" },
    { "开始游戏", "START GAME", "ゲーム開始" },
    { "规则图鉴", "HANDBOOK", "ルール図鑑" },
    { "游戏设置", "SETTINGS", "設定" },
    { "退出游戏", "EXIT", "終了" },
    { "返回", "RETURN", "戻る" },
    { "连接所有水源与终端 · 按 F11 切换全屏", "Connect all sources to terminals · F11 Fullscreen", "全水源を端末へ接続 · F11 全画面" },
    { "中文", "中文", "中文" },
    { "EN", "EN", "EN" },
    { "日本語", "日本語", "日本語" },

    // Level Select
    { "选择关卡", "SELECT LEVEL", "ステージ選択" },
    { "第一章 · 启蒙教学", "CH.1 · BASICS", "第1章 · チュートリアル" },
    { "第二章 · 立体初探", "CH.2 · 3D LAYERS", "第2章 · 立体レイヤー" },
    { "第三章 · 宏阔工坊", "CH.3 · GIANT GRIDS", "第3章 · 大規模パズル" },
    { "第四章 · 双源交织", "CH.4 · DUAL FLOW", "第4章 · 二重水源" },
    { "第五章 · 三源终章", "CH.5 · TRIPLE WEAVE", "第5章 · 三重水源" },
    { "终章 · 无尽工坊", "EXTRA · ENDLESS", "番外 · エンドレス" },
    { "第 %02d 关", "LV %02d", "LV %02d" },
    { "无尽随机", "ENDLESS", "ランダム" },
    { "未解锁", "LOCKED", "ロック中" },
    { "已通关", "CLEAR", "クリア" },
    { "教学", "GUIDE", "案内" },
    { "双源", "2-SRC", "2水源" },
    { "三源", "3-SRC", "3水源" },
    { "超大", "GIANT", "大型" },
    { "无尽", "INF", "無限" },
    { "好像松动了…", "It budged...", "少し緩んだ…" },
    { "继续敲！", "Keep tapping!", "もっと叩こう！" },
    { "出现裂纹了！", "It's cracking!", "ヒビが入った！" },
    { "快碎了！！", "Almost broken!!", "もうすぐ壊れる！！" },
    { "已撬开！", "UNLOCKED!", "解錠！" },

    // HUD
    { "第 %02d 关", "LV %02d", "LV %02d" },
    { "无尽工坊", "ENDLESS", "エンドレス" },
    { "时间 %.1fs", "TIME %.1fs", "時間 %.1fs" },
    { "步数 %d", "MOVES %d", "手数 %d" },
    { "提示 [H]", "HINT [H]", "ヒント [H]" },
    { "对齐 [H]", "APPLY [H]", "自動回転 [H]" },
    { "暂停 [P]", "PAUSE [P]", "一時停止 [P]" },
    { "重置 [R]", "RESET [R]", "やり直し [R]" },
    { "全屏 [F11]", "FULL [F11]", "全画面 [F11]" },
    { "旋转模式 · WASD / 方向键 / 小键盘转管", "ROTATE MODE · WASD / Arrows / Numpad", "回転モード · WASD / 矢印 / テンキー" },
    { "精选模式 (CapsLock) · WASD+QE 选管 | 方向键转管", "SELECT MODE (CapsLock) · WASD+QE Pick | Arrows Rotate", "選択モード (CapsLock) · WASD+QE移動 | 矢印回転" },
    { "层级透视", "LAYERS", "層表示" },
    { "全部", "ALL", "全層" },
    { "管网冲突！不同颜色的水源不能相连！", "CONFLICT! Different water networks cannot touch!", "衝突発生！異なる色の水源は接続できません！" },
    { "已高亮建议管道与虚影，再按 H 自动旋转到位", "Target pipe highlighted! Press H again to auto-rotate", "推奨パイプを表示中！もう一度 H で自動回転" },
    { "当前已全部对齐，检查是否有冲突或漏连终端！", "Frontier aligned! Check for conflicts or terminals!", "先端は揃っています！衝突や未接続を確認！" },
    { "恭喜通关！", "STAGE CLEAR!", "ステージクリア！" },
    { "%d 水源", "%d SRC", "%d 水源" },
    { "终端 %d/%d", "TERM %d/%d", "端末 %d/%d" },

    // Settings
    { "游戏设置", "SETTINGS", "設定" },
    { "背景音乐音量", "Music Volume", "BGM 音量" },
    { "操作音效音量", "SFX Volume", "効果音 音量" },
    { "全屏显示", "Fullscreen Mode", "フルスクリーン表示" },
    { "界面语言", "Language", "表示言語" },

    // Popups
    { "游戏暂停", "PAUSED", "一時停止" },
    { "继续游戏", "RESUME", "再開" },
    { "重新开始", "RESTART", "やり直す" },
    { "规则图鉴", "HANDBOOK", "ルール図鑑" },
    { "返回主菜单", "MAIN MENU", "タイトルへ" },
    { "返回选关", "LEVEL SELECT", "ステージ選択" },
    { "关卡完成！", "LEVEL COMPLETE!", "クリア！" },
    { "通关用时：%.2f 秒", "Time Used: %.2f s", "クリア時間：%.2f 秒" },
    { "操作步数：%d 步", "Total Moves: %d", "操作手数：%d 手" },
    { "使用提示：%d 次", "Hints Used: %d", "ヒント使用：%d 回" },
    { "下一关", "NEXT LEVEL", "次のステージ" },
    { "重玩本关", "REPLAY", "もう一度" },
    { "再来一局", "NEW RANDOM", "新しい盤面" },

    // Rule Handbook
    { "规则与操作图鉴", "HANDBOOK & CONTROLS", "ルールと操作ガイド" },
    { "一、游戏目标与多源规则", "1. GOAL & MULTI-SOURCE RULES", "1. 目的と複数水源ルール" },
    { "旋转管道，将每个水源与所有同色终端连通即可通关。", "Rotate pipes so every source reaches all matching terminals.", "パイプを回し、各水源を同色の全端末へ繋ぐとクリアです。" },
    { "允许存在多余管道与多解，只需保证所有终端被正确点亮。", "Extra pipes & alternate paths are allowed as long as all terminals light up.", "余分なパイプや別解があっても、全端末が点灯すればクリアです。" },
    { "双源 / 三源关卡中，不同颜色的水网严禁相连，接触会触发冲突警报！", "In 2/3-source levels, different colored networks must NEVER touch!", "2・3水源ステージでは異なる色の配管同士が接触すると衝突警告になります！" },
    { "水源核心（蓝 / 橙 / 紫）", "Water Source (Blue / Amber / Violet)", "水源コア（青 / 橙 / 紫）" },
    { "目标终端（连入同色水即点亮）", "Terminal (Lights up when fed)", "目標端末（同色の水で点灯）" },
    { "通水管道（脉动发光流动）", "Connected Pipe (Glowing flow)", "通水パイプ（発光脈動）" },
    { "冲突警报（异色水网短接）", "Conflict (Mixed sources!)", "衝突警告（異色水源が接触）" },
    { "二、操作方式（单手鼠标 + 单手旋转）", "2. CONTROLS (MOUSE + KEYBOARD)", "2. 操作方法（マウス＋キーボード）" },
    { "视角控制：右键拖拽旋转视角 | 滚轮缩放 | 中键拖拽平移", "Camera: Right-Drag Orbit | Wheel Zoom | Mid-Drag Pan", "視点：右ドラッグ回転｜ホイール拡縮｜中ドラッグ移動" },
    { "鼠标选管：左键选中（自动跳过空格）；同处再点可穿透选后方管道", "Mouse Pick: Left-Click selects (skips empty); re-click passes through", "選択：左クリックで選択（空マス無視）、再クリックで奥を貫通選択" },
    { "管道旋转：WASD / 方向键 / 小键盘 4685（左右绕 Y 轴，上下绕 X 轴）", "Rotate: WASD / Arrows / Numpad 4685 (Y-axis & X-axis)", "回転：WASD / 矢印 / テンキー4685（左右Y軸・上下X軸）" },
    { "精选模式：单击 CapsLock 切换，用 WASD+QE 或小键盘精确移动选框", "Precision Select: Tap CapsLock -> WASD+QE moves 3D cursor", "精密選択：CapsLock切替→WASD+QEで3Dカーソル移動（矢印は回転維持）" },
    { "层级透视：多层关点右侧 L1~L4 或按 0~4，半透明隐藏上层方便点选", "Layer Slice: Click L1~L4 or press 0~4 to fade upper layers", "層表示：右パネルL1~L4または0~4キーで上層を透過してクリック可能" },
    { "卡关提示：按 H 或点提示按钮，首次标出虚影，再按自动旋转到位", "Smart Hint: Press H once for ghost preview, again to auto-rotate", "ヒント：Hキー1回目で正解ゴースト表示、2回目で自動回転" },
    { "快捷功能：P 暂停 | R 重置本关 | F11 全屏切换", "Shortcuts: P Pause | R Restart | F11 Fullscreen", "その他：P 一時停止｜R やり直し｜F11 全画面" },

    // Interactive Tutorial
    { "教学引导", "GUIDE", "ガイド" },
    { "收起", "HIDE", "閉じる" },
    { "引导", "GUIDE", "ガイド" },
    { "跳过", "SKIP", "スキップ" },
    { "本关教学已完成！连接全部终端吧！", "Guide complete! Connect all terminals!", "ガイド完了！全端末を繋ぎましょう！" },

    { "第 1 关 · 初识管道", "LV 01 · BASICS", "LV 01 · 基本操作" },
    { "左键点击任意管道将其选中", "Left-click any pipe to select it", "パイプを左クリックして選択" },
    { "按 WASD 或方向键旋转选中管道", "Press WASD or Arrows to rotate", "WASD または矢印キーで回転" },
    { "按住鼠标右键拖动旋转 3D 视角", "Hold Right-Click and drag to orbit", "右ドラッグで3D視点を回転" },
    { "将红色/蓝色水源连向两个发光终端", "Connect the source to both terminals", "水源を2つの端末すべてへ接続" },

    { "第 2 关 · 视角与多终端", "LV 02 · CAMERA & BRANCHES", "LV 02 · 視点と分岐" },
    { "滚动鼠标滚轮缩放棋盘大小", "Scroll mouse wheel to zoom in/out", "ホイールで盤面を拡大・縮小" },
    { "按住中键拖动可平移观察中心", "Hold Middle-Click to pan camera", "中ドラッグで視点を平行移動" },
    { "利用十字与三通管点亮全部终端", "Use T/Cross pipes to feed all terminals", "分岐パイプで全端末を点灯" },

    { "第 5 关 · 多层立体空间", "LV 05 · MULTI-LAYER 3D", "LV 05 · 多層立体パズル" },
    { "管道可上下竖直对接连通不同楼层", "Pipes connect vertically across layers", "上下方向の口で別層と接続できます" },
    { "点击右侧层级按钮或按 1/2 透视单层", "Click Layer L1/L2 or press 1/2 to slice", "右パネルや1/2キーで特定層を透過表示" },
    { "按 0 或点「全部」恢复完整立体视图", "Press 0 or click ALL to show all layers", "0キーか「全層」で全体表示へ戻す" },

    { "第 7 关 · 内部管道精选", "LV 07 · INTERIOR CUBES", "LV 07 · 内部パイプの選択" },
    { "同位置重复左键可穿透选中后方管道", "Re-click same spot to pick pipes behind", "同じ位置を再クリックで奥を貫通選択" },
    { "单击 CapsLock 开启键盘精选模式", "Tap CapsLock for Precision Select mode", "CapsLockで精密選択モードに切替" },
    { "用 WASD+QE 移动 3D 光标（再按退出）", "Move 3D cursor with WASD+QE (tap to exit)", "WASD+QEで3D移動（再押しで解除）" },

    { "第 19 关 · 双源交织！", "LV 19 · DUAL NETWORKS!", "LV 19 · 二重水源！" },
    { "蓝源连蓝终端，橙源连橙终端", "Blue feeds Blue, Amber feeds Amber", "青水源は青端末、橙水源は橙端末へ" },
    { "两组水网绝不能相交，否则触发警报", "Never connect different colors together", "異なる色が触れると衝突警告が発生" },
    { "卡关时可随时按 H 获取前沿提示", "Press H anytime for a frontier hint", "迷ったら H キーでヒントを表示" },

    { "第 26 关 · 三源织梦！", "LV 26 · TRIPLE WEAVE!", "LV 26 · 三重水源！" },
    { "蓝、橙、紫三组水网在立体空间交织", "Blue, Amber & Violet weave in 3D space", "青・橙・紫の3系統が立体交差します" },
    { "善用层级透视与提示，避免异色短路", "Use Layer Slice & Hints to avoid clash", "層表示とヒントを活用し衝突を回避" }
}};

} // namespace

void SetLanguage(Language lang) {
    g_currentLanguage = lang;
}

Language GetLanguage() {
    return g_currentLanguage;
}

const char* Tr(TextId id) {
    size_t idx = static_cast<size_t>(id);
    if (idx >= kTable.size()) return "";
    const auto& e = kTable[idx];
    switch (g_currentLanguage) {
        case Language::ZH: return e.zh;
        case Language::EN: return e.en;
        case Language::JA: return e.ja;
        default: return e.zh;
    }
}

std::string CollectAllLocalizedGlyphText() {
    std::string out;
    // Basic ASCII printable range
    for (int c = 32; c <= 126; ++c) {
        out.push_back(static_cast<char>(c));
    }
    // Common UI symbols & arrows
    out += "←→↑↓×·★☆✓✔⚠●○◆◇■□▲▼▸▾…—–「」『』【】（）！？：，。、・％";
    for (const auto& e : kTable) {
        out += e.zh;
        out += e.en;
        out += e.ja;
    }
    return out;
}
