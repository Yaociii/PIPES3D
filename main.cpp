#include "raylib.h"
#include "core/pipe.h"
#include "core/bfs_solver.h"
#include "core/restart_manager.h"
#include "render/renderer.h"          // P2: RenderBoard
#include "interact/camera_control.h"  // P3: CameraInit/Update/GetRaylib
#include "interact/input_handler.h"   // P3: InputProcessClick/Rotation/Reset
//#include "level/level_data.h"         // P4: 已迁移到JSON，BuildLevel函数已删除
#include "level/level_manager.h"      // P4: LoadLevelByIndex, AttachLevelToRuntime, Save/LoadProgress
//#include "ui/main_menu.h"             // P5: UIDrawMainMenu
//#include "ui/level_select.h"          // P5: UIDrawLevelSelect
//#include "ui/hud.h"                   // P5: UIDrawHUD
//#include "ui/popup.h"                 // P5: UIDrawPausePopup, UIDrawCompletePopup
