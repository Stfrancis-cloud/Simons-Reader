#include "ReadingStatsActivity.h"
#include "MappedInputManager.h"
#include "sync/ReadingSessionLog.h"
#include <GfxRenderer.h>
#include <HalDisplay.h>
#include <cstdio>

ReadingStatsActivity::ReadingStatsActivity(
    GfxRenderer& renderer,
    MappedInputManager& mappedInput)
    : Activity("ReadingStats", renderer, mappedInput),
      UiAppHost(renderer) {}

      void ReadingStatsActivity::onEnter() {
  Activity::onEnter();
    stats_ = readingSessionLog::calculateStats();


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
  renderer.clearScreen();
  renderUi();
  renderer.displayBuffer(HalDisplay::FAST_REFRESH);
}

void ReadingStatsActivity::buildScreen(UiScreen& screen) {
  const auto& style = screen.theme().bodyText;
  const auto& headingStyle = screen.theme().titleText;
  screen.spacer(screen.theme().spaceMd);

screen.target().text(
    screen.takeTop(screen.target().lineHeight(headingStyle.font)),
    "Reading Statistics",
    headingStyle);

screen.spacer(screen.theme().spaceMd * 3);
  char todayText[40];
 
  snprintf(todayText, sizeof(todayText), "Today: %llu h %llu min",
           static_cast<unsigned long long>(stats_.todaySeconds / 3600),
           static_cast<unsigned long long>((stats_.todaySeconds % 3600) / 60));

  screen.target().text(
    screen.takeTop(screen.target().lineHeight(headingStyle.font)),
todayText,
    headingStyle);
    screen.spacer(screen.theme().spaceMd * 3);
char weekText[40];
  snprintf(weekText, sizeof(weekText), "This Week: %llu h %llu min",
           static_cast<unsigned long long>(stats_.weekSeconds / 3600),
           static_cast<unsigned long long>((stats_.weekSeconds % 3600) / 60));
  screen.target().text(
      screen.takeTop(screen.target().lineHeight(style.font)),
      weekText,
      style);
      screen.spacer(screen.theme().spaceMd * 2);

char totalText[40];
  snprintf(totalText, sizeof(totalText), "All Time: %llu h %llu min",
           static_cast<unsigned long long>(stats_.totalSeconds / 3600),
           static_cast<unsigned long long>((stats_.totalSeconds % 3600) / 60));
  screen.target().text(
      screen.takeTop(screen.target().lineHeight(style.font)),
      totalText,
      style);
      screen.spacer(screen.theme().spaceMd * 3);
  char sessionsText[40];
  snprintf(sessionsText, sizeof(sessionsText), "Reading Sessions: %lu",
           static_cast<unsigned long>(stats_.sessionCount));

  screen.target().text(
      screen.takeTop(screen.target().lineHeight(style.font)),
      sessionsText,
      style);
} 