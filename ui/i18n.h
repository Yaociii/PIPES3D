#pragma once
#include <string>
#include <vector>

enum class Language : int {
    ZH = 0,
    EN = 1,
    JA = 2
};

enum class TextId : int {
    // Title & Main Menu
    GAME_TITLE,
    GAME_SUBTITLE,
    BTN_START,
    BTN_RULE,
    BTN_SETTINGS,
    BTN_QUIT,
    BTN_RETURN,
    MENU_TIP,
    LANG_ZH,
    LANG_EN,
    LANG_JA,

    // Level Select
    SELECT_TITLE,
    CHAPTER_TUTORIAL,
    CHAPTER_STEREO,
    CHAPTER_GIANT,
    CHAPTER_DUAL,
    CHAPTER_TRIPLE,
    CHAPTER_ENDLESS,
    LEVEL_FMT,
    LEVEL_ENDLESS,
    LEVEL_LOCKED,
    LEVEL_CLEARED,
    TAG_TUTORIAL,
    TAG_DUAL,
    TAG_TRIPLE,
    TAG_GIANT,
    TAG_ENDLESS,
    LOCK_HINT_1,
    LOCK_HINT_2,
    LOCK_HINT_3,
    LOCK_HINT_4,
    LOCK_UNLOCKED,

    // HUD
    HUD_LEVEL_FMT,
    HUD_ENDLESS_LABEL,
    HUD_TIME_FMT,
    HUD_STEP_FMT,
    HUD_HINT_BTN,
    HUD_HINT_APPLY,
    HUD_PAUSE,
    HUD_RESTART,
    HUD_FULLSCREEN,
    HUD_MODE_ROTATE,
    HUD_MODE_SELECT,
    HUD_LAYER_TITLE,
    HUD_LAYER_ALL,
    HUD_CONFLICT_WARN,
    HUD_HINT_STAGE1,
    HUD_HINT_NONE,
    HUD_CONGRATS,
    HUD_SOURCES_FMT,
    HUD_TERMS_FMT,

    // Settings
    SETTINGS_TITLE,
    SETTINGS_MUSIC,
    SETTINGS_SFX,
    SETTINGS_FULLSCREEN,
    SETTINGS_LANGUAGE,

    // Popups
    PAUSE_TITLE,
    BTN_RESUME,
    BTN_RESTART,
    BTN_RULE_BOOK,
    BTN_BACK_MENU,
    BTN_BACK_SELECT,
    COMPLETE_TITLE,
    COMPLETE_TIME_FMT,
    COMPLETE_MOVES_FMT,
    COMPLETE_HINTS_FMT,
    BTN_NEXT_LEVEL,
    BTN_REPLAY,
    BTN_NEW_RANDOM,

    // Rule Handbook
    RULE_TITLE,
    RULE_SEC_GOAL,
    RULE_GOAL_1,
    RULE_GOAL_2,
    RULE_GOAL_3,
    RULE_LEGEND_SRC,
    RULE_LEGEND_TERM,
    RULE_LEGEND_WATER,
    RULE_LEGEND_CONFLICT,
    RULE_SEC_CTRL,
    RULE_CTRL_MOUSE_CAM,
    RULE_CTRL_MOUSE_PICK,
    RULE_CTRL_ROTATE,
    RULE_CTRL_CAPS,
    RULE_CTRL_LAYER,
    RULE_CTRL_HINT,
    RULE_CTRL_MISC,

    // Interactive Tutorial
    TUT_BADGE,
    TUT_HIDE,
    TUT_SHOW,
    TUT_SKIP,
    TUT_DONE_MSG,

    TUT_L1_TITLE,
    TUT_L1_S1,
    TUT_L1_S2,
    TUT_L1_S3,
    TUT_L1_S4,

    TUT_L2_TITLE,
    TUT_L2_S1,
    TUT_L2_S2,
    TUT_L2_S3,

    TUT_L5_TITLE,
    TUT_L5_S1,
    TUT_L5_S2,
    TUT_L5_S3,

    TUT_L7_TITLE,
    TUT_L7_S1,
    TUT_L7_S2,
    TUT_L7_S3,

    TUT_L19_TITLE,
    TUT_L19_S1,
    TUT_L19_S2,
    TUT_L19_S3,

    TUT_L26_TITLE,
    TUT_L26_S1,
    TUT_L26_S2,

    COUNT
};

void SetLanguage(Language lang);
Language GetLanguage();
const char* Tr(TextId id);
std::string CollectAllLocalizedGlyphText();
