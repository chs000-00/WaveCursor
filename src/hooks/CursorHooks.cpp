#include "../CursorManager.hpp"
#include <Geode/modify/CCEGLView.hpp>
#include <Geode/modify/PlatformToolbox.hpp>

using namespace geode::prelude;

// #ifdef GEODE_IS_WINDOWS

class $modify(CCEGLView) {
    void showCursor(bool state) {
        CursorManager::get()->m_isRealCursorShown = state;
        CCEGLView::showCursor(false);
    }
    #ifdef GEODE_IS_WINDOWS
    void toggleLockCursor(bool t) {
        if (t) {
            this->showCursor(false);
        }
        CCEGLView::toggleLockCursor(t);
    }
    #endif
};

// #elif GEODE_IS_MACOS

// class $modify(PlatformToolbox) {
//     static void showCursor() {
//         CursorManager::get()->m_isRealCursorShown = true;
//         PlatformToolbox::showCursor();
//     }

//     static void hideCursor() {
//         CursorManager::get()->m_isRealCursorShown = false;
//         PlatformToolbox::hideCursor();
//     }
// };

// #endif