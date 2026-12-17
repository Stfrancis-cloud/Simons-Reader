#include "ReadingStatsActivity.h"
#include "MappedInputManager.h"
#include <GfxRenderer.h>
#include <HalDisplay.h>

ReadingStatsActivity::ReadingStatsActivity(
    GfxRenderer& renderer,
    MappedInputManager& mappedInput)
    : Activity("ReadingStats", renderer, mappedInput),
      UiAppHost(renderer) {}

      void ReadingStatsActivity::onEnter() {
  Activity::onEnter();
  resetUi();
  app.setScreen(&ReadingStatsActivity::screenCallback, this);
  requestUpdate();
}

void ReadingStatsActivity::loop() {
  if (mappedInput.wasReleased(MappedInputManager::Button::Back)) {
    finish();
  }
}

void ReadingStatsActivity::screenCallback(UiScreen& screen, void* user) {
  static_cast<ReadingStatsActivity*>(user)->buildScreen(screen);
}

void ReadingStatsActivity::render(RenderLock&&) {
  renderUi();
  renderer.displayBuffer(HalDisplay::FAST_REFRESH);
}

void ReadingStatsActivity::buildScreen(UiScreen& screen) {
  screen.spacer(screen.theme().spaceMd);
}