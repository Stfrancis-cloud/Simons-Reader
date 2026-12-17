#pragma once

#include "activities/Activity.h"
#include "components/UiAppHost.h"
#include "sync/ReadingSessionLog.h"

class ReadingStatsActivity final : public Activity, protected UiAppHost {
 public:
  ReadingStatsActivity(GfxRenderer& renderer,
                       MappedInputManager& mappedInput);

  void onEnter() override;
  void loop() override;
  void render(RenderLock&& lock) override;

 private:
  static void screenCallback(UiScreen& screen, void* user);
  void buildScreen(UiScreen& screen);
    readingSessionLog::ReadingStats stats_{};

};