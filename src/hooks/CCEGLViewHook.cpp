#include "../CursorManager.hpp"
#include <Geode/modify/CCEGLView.hpp>

using namespace geode::prelude;


#define RENDER(n) n ->setVisible(true); n -> visit(); n -> setVisible(false)
#define RENDER_TRAIL(n) if (auto n = cursor->get##n ()) { if (cursor->m_visible##n && cursor->m_visibleCursorSprite ) {RENDER(n);}}


class $modify(cocos2d::CCEGLView) {             
	static void onModify(auto& self) {
		if (!self.setHookPriorityPre("cocos2d::CCEGLView::swapBuffers", Priority::Late)) {
			log::warn("Failed to set hook priority for swapBuffers");
		}
	}

	void swapBuffers() {
        auto cursor = CursorManager::get()->getCursor();
        if (cursor) {
            RENDER_TRAIL(HardTrail);
            RENDER_TRAIL(PlainTrail);
            RENDER_TRAIL(GhostTrail);

            if (cursor->m_visibleCursorSprite) {
                RENDER(cursor);
            }
        }
		CCEGLView::swapBuffers();
	}
};