#include "ShelfConfig.h"

#include "UrlUtils.h"

namespace ShelfConfig {
namespace {

void stripTrailingSlashes(std::string& url) {
  while (!url.empty() && (url.back() == '/' || url.back() == ' ')) {
    url.pop_back();
  }
}

}  // namespace

std::string normalizeBaseUrl(std::string url) {
  // Trim leading spaces without dragging in locale-aware isspace.
  while (!url.empty() && url.front() == ' ') {
    url.erase(url.begin());
  }
  stripTrailingSlashes(url);
  if (url.empty()) return url;

  url = UrlUtils::ensureProtocol(url);
  stripTrailingSlashes(url);

  const std::string suffix = kOpdsPath;
  if (url.size() >= suffix.size() && url.compare(url.size() - suffix.size(), suffix.size(), suffix) == 0) {
    url.erase(url.size() - suffix.size());
    stripTrailingSlashes(url);
  }
  return url;
}

std::string opdsCatalogUrl(const std::string& baseUrl) {
  const std::string base = normalizeBaseUrl(baseUrl);
  if (base.empty()) return {};
  return base + kOpdsPath;
}

}  // namespace ShelfConfig
