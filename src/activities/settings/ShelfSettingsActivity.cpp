#include "ShelfSettingsActivity.h"

#include <GfxRenderer.h>
#include <I18n.h>

#include <memory>
#include <string>

#include "KOReaderCredentialStore.h"
#include "MappedInputManager.h"
#include "OpdsServerStore.h"
#include "activities/util/KeyboardEntryActivity.h"
#include "components/UITheme.h"
#include "util/ShelfConfig.h"

namespace fui = freeink::ui;

namespace {
constexpr int IDX_SERVER_URL = 0;
constexpr int IDX_USERNAME = 1;
constexpr int IDX_PASSWORD = 2;
constexpr int IDX_APPLY = 3;

constexpr StrId menuNames[ShelfSettingsActivity::MENU_ITEMS] = {StrId::STR_SHELF_SERVER_URL, StrId::STR_USERNAME,
                                                                StrId::STR_PASSWORD, StrId::STR_SHELF_APPLY};

const OpdsServer* findShelfOpdsServer() {
  const auto& servers = OPDS_STORE.getServers();
  for (const auto& server : servers) {
    if (server.name == ShelfConfig::kOpdsServerName) return &server;
  }
  return nullptr;
}
}  // namespace

ShelfSettingsActivity::ShelfSettingsActivity(GfxRenderer& renderer, MappedInputManager& mappedInput)
    : UiListActivity("ShelfSettings", renderer, mappedInput) {
  draftBaseUrl_ = currentBaseUrl();
  draftUsername_ = currentUsername();
  draftPassword_ = currentPassword();
  draftPasswordSet_ = !draftPassword_.empty();

  for (int i = 0; i < MENU_ITEMS; i++) {
    rowItems_[i].label = I18N.get(menuNames[i]);
    rowItems_[i].actionValue = static_cast<int16_t>(i);
  }
}

int ShelfSettingsActivity::listCount() const { return MENU_ITEMS; }

const char* ShelfSettingsActivity::headerTitle() const { return tr(STR_SHELF); }

std::string ShelfSettingsActivity::currentBaseUrl() const {
  if (!KOREADER_STORE.getServerUrl().empty()) {
    return ShelfConfig::normalizeBaseUrl(KOREADER_STORE.getServerUrl());
  }
  if (const OpdsServer* server = findShelfOpdsServer()) {
    return ShelfConfig::normalizeBaseUrl(server->url);
  }
  return {};
}

std::string ShelfSettingsActivity::currentUsername() const {
  if (!KOREADER_STORE.getUsername().empty()) return KOREADER_STORE.getUsername();
  if (const OpdsServer* server = findShelfOpdsServer()) return server->username;
  return {};
}

std::string ShelfSettingsActivity::currentPassword() const {
  if (!KOREADER_STORE.getPassword().empty()) return KOREADER_STORE.getPassword();
  if (const OpdsServer* server = findShelfOpdsServer()) return server->password;
  return {};
}

void ShelfSettingsActivity::applyConfig() {
  const std::string base = ShelfConfig::normalizeBaseUrl(draftBaseUrl_);
  if (base.empty()) {
    GUI.drawPopup(renderer, tr(STR_SHELF_NEED_URL));
    delay(1200);
    requestUpdate();
    return;
  }

  OpdsServer shelf;
  shelf.name = ShelfConfig::kOpdsServerName;
  shelf.url = ShelfConfig::opdsCatalogUrl(base);
  shelf.username = draftUsername_;
  shelf.password = draftPassword_;

  size_t existing = static_cast<size_t>(-1);
  const auto& servers = OPDS_STORE.getServers();
  for (size_t i = 0; i < servers.size(); i++) {
    if (servers[i].name == ShelfConfig::kOpdsServerName) {
      existing = i;
      break;
    }
  }

  bool opdsOk = false;
  if (existing != static_cast<size_t>(-1)) {
    opdsOk = OPDS_STORE.updateServer(existing, shelf);
  } else {
    opdsOk = OPDS_STORE.addServer(shelf);
  }
  if (!opdsOk) {
    GUI.drawPopup(renderer, tr(STR_ERROR_GENERAL_FAILURE));
    delay(1200);
    requestUpdate();
    return;
  }

  KOREADER_STORE.setCredentials(draftUsername_, draftPassword_);
  KOREADER_STORE.setServerUrl(base);
  KOREADER_STORE.setServerType(KOReaderServerType::KOSYNC);
  // Shelf Layer A is KOSync only; CrossPoint Sync clippings need a different server.
  KOREADER_STORE.setSyncClippings(false);
  KOREADER_STORE.saveToFile();

  draftBaseUrl_ = base;
  GUI.drawPopup(renderer, tr(STR_SHELF_APPLIED));
  delay(1000);
  requestUpdate();
}

void ShelfSettingsActivity::activateIndex(const int index) {
  app.clearTapFlash();
  if (index == IDX_SERVER_URL) {
    const std::string prefill = draftBaseUrl_.empty() ? "https://" : draftBaseUrl_;
    startActivityForResult(std::make_unique<KeyboardEntryActivity>(renderer, mappedInput, tr(STR_SHELF_SERVER_URL),
                                                                   prefill, 128, InputType::Url),
                           [this](const ActivityResult& result) {
                             if (result.isCancelled) return;
                             const auto& kb = std::get<KeyboardResult>(result.data);
                             const std::string text = (kb.text == "https://" || kb.text == "http://") ? "" : kb.text;
                             draftBaseUrl_ = ShelfConfig::normalizeBaseUrl(text);
                           });
  } else if (index == IDX_USERNAME) {
    startActivityForResult(std::make_unique<KeyboardEntryActivity>(renderer, mappedInput, tr(STR_USERNAME),
                                                                   draftUsername_, 64, InputType::Text),
                           [this](const ActivityResult& result) {
                             if (result.isCancelled) return;
                             draftUsername_ = std::get<KeyboardResult>(result.data).text;
                           });
  } else if (index == IDX_PASSWORD) {
    startActivityForResult(std::make_unique<KeyboardEntryActivity>(renderer, mappedInput, tr(STR_PASSWORD),
                                                                   draftPassword_, 64, InputType::Password),
                           [this](const ActivityResult& result) {
                             if (result.isCancelled) return;
                             draftPassword_ = std::get<KeyboardResult>(result.data).text;
                             draftPasswordSet_ = true;
                           });
  } else if (index == IDX_APPLY) {
    applyConfig();
  }
}

void ShelfSettingsActivity::buildScreen(UiScreen& screen) {
  const auto& metrics = UITheme::getInstance().getMetrics();
  screen.setContentMarginFromScreen(fui::Insets{static_cast<int16_t>(metrics.topPadding + metrics.headerHeight), 0,
                                                static_cast<int16_t>(metrics.buttonHintsHeight), 0});
  screen.spacer(static_cast<int16_t>(metrics.verticalSpacing));

  for (int i = 0; i < MENU_ITEMS; i++) {
    if (i == IDX_SERVER_URL) {
      rowValues_[i] = draftBaseUrl_.empty() ? tr(STR_NOT_SET) : draftBaseUrl_;
    } else if (i == IDX_USERNAME) {
      rowValues_[i] = draftUsername_.empty() ? tr(STR_NOT_SET) : draftUsername_;
    } else if (i == IDX_PASSWORD) {
      rowValues_[i] = draftPasswordSet_ && !draftPassword_.empty() ? "******" : tr(STR_NOT_SET);
    } else {
      rowValues_[i].clear();
    }
    rowItems_[i].value = rowValues_[i].empty() ? nullptr : rowValues_[i].c_str();
  }

  fui::ListProps props;
  props.items = rowItems_;
  props.count = static_cast<uint16_t>(MENU_ITEMS);
  props.action = ACTION_ROW;
  props.inputMask = fui::InputTouch;
  props.valueInset = 8;
  props.labelText = screen.theme().smallText;
  props.labelText.maxLines = 2;
  syncListViewport(screen, props);
  screen.list(props);
}

void ShelfSettingsActivity::render(RenderLock&& lock) { UiListActivity::render(std::move(lock)); }
