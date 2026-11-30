#pragma once

#include <string>

#include "activities/UiListActivity.h"

/**
 * First-party Settings → Shelf screen.
 * Collects Shelf base URL + OPDS Basic credentials and writes them into the
 * existing OPDS server list (named "Shelf") and KOReader Sync store (KoSync).
 */
class ShelfSettingsActivity final : public UiListActivity {
 public:
  explicit ShelfSettingsActivity(GfxRenderer& renderer, MappedInputManager& mappedInput);

  static constexpr int MENU_ITEMS = 4;

  void render(RenderLock&&) override;

 private:
  int listCount() const override;
  void buildScreen(UiScreen& screen) override;
  void activateIndex(int index) override;
  const char* headerTitle() const override;

  void applyConfig();
  std::string currentBaseUrl() const;
  std::string currentUsername() const;
  std::string currentPassword() const;

  // Editable draft kept in memory until Apply (mirrors keyboard-entry flow).
  std::string draftBaseUrl_;
  std::string draftUsername_;
  std::string draftPassword_;
  bool draftPasswordSet_ = false;

  std::string rowValues_[MENU_ITEMS];
  freeink::ui::ListItem rowItems_[MENU_ITEMS]{};
};
